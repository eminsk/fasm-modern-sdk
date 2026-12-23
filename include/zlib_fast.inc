; ==============================================================================
; FASM Modern SDK - Pure x86-64 CRC-32, Adler-32 & DEFLATE Inflate Engine
; File: include/zlib_fast.inc
; Zero-CRT, zero-DLL, zero-heap, reentrant Microsoft x64 ABI routines.
;
; Exports:
;   FasmZlibCrc32(pData, len, seed) -> eax (IEEE 802.3 CRC-32)
;   FasmZlibAdler32(pData, len, seed) -> eax (RFC 1950 Adler-32)
;   FasmZlibInflateRaw(pSrc, srcLen, pDst, dstCap, pOutLen) -> eax
;   FasmZlibInflate(pSrc, srcLen, pDst, dstCap, pOutLen) -> eax
;   FasmZlibInflateGzip(pSrc, srcLen, pDst, dstCap, pOutLen) -> eax
;
; Return codes for Inflate routines:
;   0 = OK
;   1 = invalid / corrupt stream
;   2 = output buffer too small (dstCap exceeded)
;   3 = truncated input
;   4 = header/trailer checksum mismatch
;   5 = null pointer argument
; ==============================================================================

; Internal stack frame offsets for FasmZlibInflateRaw (all local, reentrant):
;   [rbp - 8]    pSrc
;   [rbp - 16]   srcLen
;   [rbp - 24]   srcPos
;   [rbp - 32]   pDst
;   [rbp - 40]   dstCap
;   [rbp - 48]   outPos
;   [rbp - 56]   bitBuf (uint64)
;   [rbp - 64]   bitCnt (uint64)
;   [rbp - 72]   pOutLen
;   [rbp - 80]   bfinal (uint64)
;   [rbp - 144]  litCounts (16 * dd = 64 bytes)
;   [rbp - 720]  litSyms (288 * dw = 576 bytes)
;   [rbp - 784]  distCounts (16 * dd = 64 bytes)
;   [rbp - 848]  distSyms (32 * dw = 64 bytes)
;   [rbp - 1168] lengths (320 bytes: up to 288 lit + 32 dist)
;   [rbp - 1232] offs (16 * dd = 64 bytes, scratch for Huffman builder)
;   [rbp - 1296] clCounts (16 * dd = 64 bytes)
;   [rbp - 1344] clSyms (24 * dw = 48 bytes)
;   [rbp - 1376] clLens (32 bytes)
;   [rbp - 1408] clOrder (20 bytes padded to 32)
;   Total locals: 1472 bytes + shadow space 64 bytes (16-byte aligned!)

proc FasmZlibCrc32 uses rbx rsi, pData, dataLen, seed
        ; RCX = pData, RDX = dataLen, R8D = seed (pass 0 for fresh CRC)
        mov     rsi, rcx
        mov     rcx, rdx
        mov     eax, r8d
        not     eax
        test    rsi, rsi
        jz      .crc_done
        test    rcx, rcx
        jz      .crc_done
        mov     r9d, 0EDB88320h
.crc_byte:
        movzx   edx, byte [rsi]
        xor     eax, edx
        mov     ebx, 8
.crc_bit:
        shr     eax, 1
        jnc     .crc_nobit
        xor     eax, r9d
.crc_nobit:
        dec     ebx
        jnz     .crc_bit
        inc     rsi
        dec     rcx
        jnz     .crc_byte
.crc_done:
        not     eax
        ret
endp


proc FasmZlibAdler32 uses rbx rsi, pData, dataLen, seed
        ; RCX = pData, RDX = dataLen, R8D = seed (pass 1 for fresh Adler-32)
        mov     rsi, rcx
        mov     rcx, rdx
        mov     eax, r8d
        and     eax, 0FFFFh             ; s1
        mov     ebx, r8d
        shr     ebx, 16                 ; s2
        test    rsi, rsi
        jz      .ad_done
        test    rcx, rcx
        jz      .ad_done
        mov     r9d, 65521
.ad_loop:
        movzx   r10d, byte [rsi]
        add     eax, r10d
        cmp     eax, r9d
        jb      .ad_s1_ok
        sub     eax, r9d
.ad_s1_ok:
        add     ebx, eax
        cmp     ebx, r9d
        jb      .ad_s2_ok
        sub     ebx, r9d
.ad_s2_ok:
        inc     rsi
        dec     rcx
        jnz     .ad_loop
.ad_done:
        shl     ebx, 16
        or      eax, ebx
        ret
endp


; Internal helper: build canonical Huffman table (counts[16 dd], syms[maxSym dw])
; RCX = pLens (byte array), EDX = numSyms, R8 = pCounts, R9 = pSyms, [rsp+40] = pOffs
; Returns EAX = 0 on ok, 1 on oversubscribed/invalid tree
proc _ZlibBuildHuff uses rbx rsi rdi r12 r13 r14 r15, pLens, numSyms, pCounts, pSyms, pOffs
        mov     r12, rcx                ; pLens
        mov     r13d, edx               ; numSyms
        mov     r14, r8                 ; pCounts (16 * dword)
        mov     r15, r9                 ; pSyms (numSyms * word)
        mov     rbx, [pOffs]            ; pOffs (16 * dword)

        ; Zero counts[0..15]
        mov     rdi, r14
        xor     eax, eax
        mov     ecx, 16
        rep     stosd

        ; Count code lengths
        xor     ecx, ecx
.bh_cnt:
        cmp     ecx, r13d
        jge     .bh_cnt_done
        movzx   eax, byte [r12 + rcx]
        cmp     eax, 15
        ja      .bh_bad
        inc     dword [r14 + rax * 4]
        inc     ecx
        jmp     .bh_cnt
.bh_cnt_done:
        ; Check oversubscription: left = 1; for len = 1..15: left = left*2 - counts[len]
        mov     eax, 1
        mov     ecx, 1
.bh_chk:
        cmp     ecx, 15
        jg      .bh_chk_ok
        shl     eax, 1
        sub     eax, dword [r14 + rcx * 4]
        jl      .bh_bad
        inc     ecx
        jmp     .bh_chk
.bh_chk_ok:
        ; Build offsets: offs[1] = 0, offs[len+1] = offs[len] + counts[len]
        mov     dword [rbx], 0
        mov     dword [rbx + 4], 0
        mov     ecx, 1
.bh_off:
        cmp     ecx, 15
        jge     .bh_off_done
        mov     eax, dword [rbx + rcx * 4]
        add     eax, dword [r14 + rcx * 4]
        mov     dword [rbx + rcx * 4 + 4], eax
        inc     ecx
        jmp     .bh_off
.bh_off_done:
        ; Populate syms ordered by (length, symbol)
        xor     ecx, ecx
.bh_fill:
        cmp     ecx, r13d
        jge     .bh_ok
        movzx   eax, byte [r12 + rcx]
        test    eax, eax
        jz      .bh_fill_next
        mov     edx, dword [rbx + rax * 4]
        mov     word [r15 + rdx * 2], cx
        inc     dword [rbx + rax * 4]
.bh_fill_next:
        inc     ecx
        jmp     .bh_fill
.bh_ok:
        xor     eax, eax
        ret
.bh_bad:
        mov     eax, 1
        ret
endp


; Internal helper: decode length/distance base + extra bits tables without writable globals
; Called via inline code inside FasmZlibInflateRaw (all RIP-relative read-only tables).

proc FasmZlibInflateRaw uses rbx rsi rdi r12 r13 r14 r15, pSrc, srcLen, pDst, dstCap, pOutLen
        local   .bitBuf:QWORD
        local   .bitCnt:QWORD
        local   .srcPos:QWORD
        local   .outPos:QWORD
        local   .bfinal:QWORD
        local   .hlit:DWORD
        local   .hdist:DWORD
        local   .hclen:DWORD
        local   .litCounts[16]:DWORD
        local   .litSyms[288]:WORD
        local   .distCounts[16]:DWORD
        local   .distSyms[32]:WORD
        local   .lengths[320]:BYTE
        local   .offs[16]:DWORD
        local   .clCounts[16]:DWORD
        local   .clSyms[24]:WORD
        local   .clLens[32]:BYTE

        ; Validate pointers
        test    rcx, rcx
        jz      .err_null
        test    r8, r8
        jz      .err_null

        mov     [pSrc], rcx
        mov     [srcLen], rdx
        mov     [pDst], r8
        mov     [dstCap], r9
        ; Note: pOutLen is already stored on stack by proc macro
        xor     rax, rax
        mov     [.bitBuf], rax
        mov     [.bitCnt], rax
        mov     [.srcPos], rax
        mov     [.outPos], rax
        mov     [.bfinal], rax

.block_loop:
        ; Read BFINAL (1 bit) and BTYPE (2 bits)
        mov     r15d, 1
        call    .read_bits
        jc      .err_trunc
        mov     [.bfinal], rax

        mov     r15d, 2
        call    .read_bits
        jc      .err_trunc
        cmp     eax, 0
        je      .blk_stored
        cmp     eax, 1
        je      .blk_fixed
        cmp     eax, 2
        je      .blk_dynamic
        jmp     .err_corrupt

; ------------------------------------------------------------------------------
; BTYPE = 00 (Uncompressed stored block)
; ------------------------------------------------------------------------------
.blk_stored:
        ; Align to byte boundary and return whole prefetched bytes to srcPos
        mov     rax, [.bitCnt]
        shr     rax, 3
        sub     [.srcPos], rax
        xor     rax, rax
        mov     [.bitBuf], rax
        mov     [.bitCnt], rax

        mov     rax, [.srcPos]
        add     rax, 4
        cmp     rax, [srcLen]
        ja      .err_trunc

        mov     rsi, [pSrc]
        add     rsi, [.srcPos]
        movzx   ecx, word [rsi]         ; LEN
        movzx   edx, word [rsi + 2]     ; NLEN
        add     [.srcPos], 4
        mov     eax, ecx
        not     eax
        and     eax, 0FFFFh
        cmp     eax, edx
        jne     .err_corrupt

        mov     rax, [.srcPos]
        add     rax, rcx
        cmp     rax, [srcLen]
        ja      .err_trunc

        mov     rax, [.outPos]
        add     rax, rcx
        cmp     rax, [dstCap]
        ja      .err_buf

        ; Copy LEN bytes
        mov     rsi, [pSrc]
        add     rsi, [.srcPos]
        mov     rdi, [pDst]
        add     rdi, [.outPos]
        add     [.srcPos], rcx
        add     [.outPos], rcx
        rep     movsb
        jmp     .blk_done

; ------------------------------------------------------------------------------
; BTYPE = 01 (Fixed Huffman codes, RFC 1951 section 3.2.6)
; ------------------------------------------------------------------------------
.blk_fixed:
        lea     rdi, [.lengths]
        mov     ecx, 144
        mov     al, 8
        rep     stosb
        mov     ecx, 112
        mov     al, 9
        rep     stosb
        mov     ecx, 24
        mov     al, 7
        rep     stosb
        mov     ecx, 8
        mov     al, 8
        rep     stosb

        lea     rcx, [.lengths]
        mov     edx, 288
        lea     r8, [.litCounts]
        lea     r9, [.litSyms]
        lea     rax, [.offs]
        fastcall _ZlibBuildHuff, rcx, rdx, r8, r9, rax
        test    eax, eax
        jnz     .err_corrupt

        lea     rdi, [.lengths]
        mov     ecx, 32
        mov     al, 5
        rep     stosb

        lea     rcx, [.lengths]
        mov     edx, 32
        lea     r8, [.distCounts]
        lea     r9, [.distSyms]
        lea     rax, [.offs]
        fastcall _ZlibBuildHuff, rcx, rdx, r8, r9, rax
        test    eax, eax
        jnz     .err_corrupt
        jmp     .decode_codes

; ------------------------------------------------------------------------------
; BTYPE = 10 (Dynamic Huffman codes, RFC 1951 section 3.2.7)
; ------------------------------------------------------------------------------
.blk_dynamic:
        mov     r15d, 5
        call    .read_bits
        jc      .err_trunc
        add     eax, 257
        cmp     eax, 286
        ja      .err_corrupt
        mov     [.hlit], eax

        mov     r15d, 5
        call    .read_bits
        jc      .err_trunc
        add     eax, 1
        cmp     eax, 30
        ja      .err_corrupt
        mov     [.hdist], eax

        mov     r15d, 4
        call    .read_bits
        jc      .err_trunc
        add     eax, 4
        mov     [.hclen], eax

        ; Zero clLens[0..18]
        lea     rdi, [.clLens]
        xor     eax, eax
        mov     ecx, 32
        rep     stosb

        ; Read hclen 3-bit code lengths in RFC 1951 order
        xor     r12d, r12d
        lea     r13, [.cl_order]
.dyn_cl_loop:
        cmp     r12d, [.hclen]
        jge     .dyn_cl_done
        mov     r15d, 3
        call    .read_bits
        jc      .err_trunc
        movzx   edx, byte [r13 + r12]
        lea     rdi, [.clLens]
        mov     byte [rdi + rdx], al
        inc     r12d
        jmp     .dyn_cl_loop
.dyn_cl_done:
        lea     rcx, [.clLens]
        mov     edx, 19
        lea     r8, [.clCounts]
        lea     r9, [.clSyms]
        lea     rax, [.offs]
        fastcall _ZlibBuildHuff, rcx, rdx, r8, r9, rax
        test    eax, eax
        jnz     .err_corrupt

        ; Decode (hlit + hdist) code lengths
        mov     r14d, [.hlit]
        add     r14d, [.hdist]
        xor     r12d, r12d              ; i = 0
.dyn_len_loop:
        cmp     r12d, r14d
        jge     .dyn_len_done
        lea     rsi, [.clCounts]
        lea     rbx, [.clSyms]
        call    .decode_sym
        jc      .err_corrupt
        cmp     eax, 16
        jae     .dyn_len_rle
        lea     rdi, [.lengths]
        mov     byte [rdi + r12], al
        inc     r12d
        jmp     .dyn_len_loop

.dyn_len_rle:
        cmp     eax, 16
        je      .dyn_rle_16
        cmp     eax, 17
        je      .dyn_rle_17
        ; sym == 18: repeat 0 for 11 + 7 bits
        mov     r15d, 7
        call    .read_bits
        jc      .err_trunc
        lea     ecx, [eax + 11]
        xor     edx, edx
        jmp     .dyn_rle_fill

.dyn_rle_16:
        test    r12d, r12d
        jz      .err_corrupt
        lea     rdi, [.lengths]
        movzx   r13d, byte [rdi + r12 - 1]
        mov     r15d, 2
        call    .read_bits
        jc      .err_trunc
        lea     ecx, [eax + 3]
        mov     edx, r13d
        jmp     .dyn_rle_fill

.dyn_rle_17:
        mov     r15d, 3
        call    .read_bits
        jc      .err_trunc
        lea     ecx, [eax + 3]
        xor     edx, edx

.dyn_rle_fill:
        lea     eax, [r12d + ecx]
        cmp     eax, r14d
        ja      .err_corrupt
        lea     rdi, [.lengths]
.dyn_rle_put:
        mov     byte [rdi + r12], dl
        inc     r12d
        dec     ecx
        jnz     .dyn_rle_put
        jmp     .dyn_len_loop

.dyn_len_done:
        lea     rcx, [.lengths]
        mov     edx, [.hlit]
        lea     r8, [.litCounts]
        lea     r9, [.litSyms]
        lea     rax, [.offs]
        fastcall _ZlibBuildHuff, rcx, rdx, r8, r9, rax
        test    eax, eax
        jnz     .err_corrupt

        mov     eax, [.hlit]
        lea     rcx, [.lengths]
        add     rcx, rax
        mov     edx, [.hdist]
        lea     r8, [.distCounts]
        lea     r9, [.distSyms]
        lea     rax, [.offs]
        fastcall _ZlibBuildHuff, rcx, rdx, r8, r9, rax
        test    eax, eax
        jnz     .err_corrupt

; ------------------------------------------------------------------------------
; Literal / length + distance decode loop
; ------------------------------------------------------------------------------
.decode_codes:
        lea     rsi, [.litCounts]
        lea     rbx, [.litSyms]
        call    .decode_sym
        jc      .err_corrupt
        cmp     eax, 256
        je      .blk_done
        ja      .decode_len
        ; Literal byte 0..255
        mov     rdx, [.outPos]
        cmp     rdx, [dstCap]
        jae     .err_buf
        mov     rdi, [pDst]
        mov     byte [rdi + rdx], al
        inc     rdx
        mov     [.outPos], rdx
        jmp     .decode_codes

.decode_len:
        sub     eax, 257
        cmp     eax, 29
        jae     .err_corrupt
        lea     r13, [.len_base]
        movzx   r12d, word [r13 + rax * 2]
        lea     r13, [.len_ext]
        movzx   r15d, byte [r13 + rax]
        test    r15d, r15d
        jz      .got_len
        call    .read_bits
        jc      .err_trunc
        add     r12d, eax
.got_len:
        ; Decode distance symbol
        lea     rsi, [.distCounts]
        lea     rbx, [.distSyms]
        call    .decode_sym
        jc      .err_corrupt
        cmp     eax, 30
        jae     .err_corrupt
        lea     r13, [.dist_base]
        movzx   r14d, word [r13 + rax * 2]
        lea     r13, [.dist_ext]
        movzx   r15d, byte [r13 + rax]
        test    r15d, r15d
        jz      .got_dist
        call    .read_bits
        jc      .err_trunc
        add     r14d, eax
.got_dist:
        test    r14d, r14d
        jz      .err_corrupt
        mov     rax, [.outPos]
        cmp     r14, rax
        ja      .err_corrupt
        lea     rcx, [rax + r12]
        cmp     rcx, [dstCap]
        ja      .err_buf

        ; Byte-by-byte LZ77 copy (handles overlapping dist < len correctly)
        mov     rdi, [pDst]
        add     rdi, rax
        mov     rsi, rdi
        sub     rsi, r14
        mov     ecx, r12d
        add     [.outPos], r12
.copy_lz:
        mov     dl, byte [rsi]
        mov     byte [rdi], dl
        inc     rsi
        inc     rdi
        dec     ecx
        jnz     .copy_lz
        jmp     .decode_codes

.blk_done:
        cmp     qword [.bfinal], 0
        je      .block_loop

        mov     rdx, [pOutLen]
        test    rdx, rdx
        jz      .ok_ret
        mov     rax, [.outPos]
        mov     [rdx], rax
.ok_ret:
        xor     eax, eax
        ret

.err_corrupt:
        mov     eax, 1
        ret
.err_buf:
        mov     eax, 2
        ret
.err_trunc:
        mov     eax, 3
        ret
.err_null:
        mov     eax, 5
        ret

; Internal local helper: read r15d bits (0..24) LSB-first -> eax, CF=1 if truncated
.read_bits:
        mov     rax, [.bitCnt]
        cmp     rax, r15
        jae     .rb_have
        mov     rdx, [.srcPos]
        cmp     rdx, [srcLen]
        jae     .rb_eof
        mov     r10, [pSrc]
        movzx   r11d, byte [r10 + rdx]
        mov     rcx, rax
        shl     r11, cl
        or      [.bitBuf], r11
        add     rax, 8
        mov     [.bitCnt], rax
        inc     rdx
        mov     [.srcPos], rdx
        jmp     .read_bits
.rb_have:
        mov     rcx, r15
        mov     rax, 1
        shl     rax, cl
        dec     rax
        mov     rdx, [.bitBuf]
        and     rax, rdx
        shr     rdx, cl
        mov     [.bitBuf], rdx
        sub     [.bitCnt], r15
        clc
        retn
.rb_eof:
        stc
        retn

; Internal local helper: decode canonical Huffman symbol (rsi=counts, rbx=syms) -> eax, CF=1 on err
.decode_sym:
        push    r12
        push    r13
        push    r14
        push    r15
        xor     r12d, r12d              ; code
        xor     r13d, r13d              ; first
        xor     r14d, r14d              ; index
        mov     ecx, 1                  ; length 1..15
.ds_loop:
        cmp     ecx, 15
        jg      .ds_fail
        push    rcx
        mov     r15d, 1
        call    .read_bits
        pop     rcx
        jc      .ds_fail
        or      r12d, eax
        mov     eax, dword [rsi + rcx * 4]
        mov     edx, r12d
        sub     edx, r13d
        cmp     edx, eax
        jb      .ds_found
        add     r14d, eax
        add     r13d, eax
        shl     r13d, 1
        shl     r12d, 1
        inc     ecx
        jmp     .ds_loop
.ds_found:
        add     r14d, edx
        movzx   eax, word [rbx + r14 * 2]
        pop     r15
        pop     r14
        pop     r13
        pop     r12
        clc
        retn
.ds_fail:
        pop     r15
        pop     r14
        pop     r13
        pop     r12
        stc
        retn

; Read-only RIP-relative RFC 1951 lookup tables
.cl_order:
        db 16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15
.len_base:
        dw 3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 15, 17, 19, 23, 27, 31
        dw 35, 43, 51, 59, 67, 83, 99, 115, 131, 163, 195, 227, 258
.len_ext:
        db 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2
        db 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 0
.dist_base:
        dw 1, 2, 3, 4, 5, 7, 9, 13, 17, 25, 33, 49, 65, 97, 129, 193
        dw 257, 385, 513, 769, 1025, 1537, 2049, 3073, 4097, 6145, 8193, 12289, 16385, 24577
.dist_ext:
        db 0, 0, 0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6
        db 7, 7, 8, 8, 9, 9, 10, 10, 11, 11, 12, 12, 13, 13
endp


proc FasmZlibInflate uses rbx rsi rdi r12, pSrc, srcLen, pDst, dstCap, pOutLen
        ; RFC 1950 zlib stream: CMF + FLG (+ optional 4-byte DICT) + deflate + Adler-32 BE
        local   .outLenTmp:QWORD
        test    rcx, rcx
        jz      .zi_null
        test    r8, r8
        jz      .zi_null
        cmp     rdx, 6
        jb      .zi_trunc
        mov     rsi, rcx
        movzx   eax, byte [rsi]         ; CMF
        movzx   ebx, byte [rsi + 1]     ; FLG
        ; Check CM == 8 (DEFLATE) and (CMF*256 + FLG) % 31 == 0
        mov     r10d, eax
        and     r10d, 0Fh
        cmp     r10d, 8
        jne     .zi_corrupt
        mov     r10d, eax
        shl     r10d, 8
        or      r10d, ebx
        push    rdx
        mov     eax, r10d
        xor     edx, edx
        mov     r11d, 31
        div     r11d
        test    edx, edx
        pop     rdx
        jnz     .zi_corrupt

        ; Header size = 2 (+4 if FDICT bit 5 set)
        mov     r12, 2
        test    ebx, 20h
        jz      .zi_hdr_ok
        add     r12, 4
.zi_hdr_ok:
        lea     rax, [r12 + 4]
        cmp     rdx, rax
        jb      .zi_trunc

        mov     [pSrc], rcx
        mov     [srcLen], rdx
        mov     [pDst], r8
        mov     [dstCap], r9
        mov     [.outLenTmp], 0

        add     rcx, r12
        sub     rdx, r12
        sub     rdx, 4
        lea     rax, [.outLenTmp]
        fastcall FasmZlibInflateRaw, rcx, rdx, r8, r9, rax
        test    eax, eax
        jnz     .zi_done

        ; Verify trailing big-endian Adler-32
        mov     rcx, [pDst]
        mov     rdx, [.outLenTmp]
        mov     r8d, 1
        fastcall FasmZlibAdler32, rcx, rdx, r8d
        mov     rsi, [pSrc]
        add     rsi, [srcLen]
        sub     rsi, 4
        mov     edx, dword [rsi]
        bswap   edx
        cmp     eax, edx
        jne     .zi_cksum

        mov     rdx, [pOutLen]
        test    rdx, rdx
        jz      .zi_ok
        mov     rax, [.outLenTmp]
        mov     [rdx], rax
.zi_ok:
        xor     eax, eax
.zi_done:
        ret
.zi_corrupt:
        mov     eax, 1
        ret
.zi_trunc:
        mov     eax, 3
        ret
.zi_cksum:
        mov     eax, 4
        ret
.zi_null:
        mov     eax, 5
        ret
endp


proc FasmZlibInflateGzip uses rbx rsi rdi r12, pSrc, srcLen, pDst, dstCap, pOutLen
        ; RFC 1952 gzip stream: 10-byte header + optional extra/fname/fcomment/fhcrc + deflate + CRC32 + ISIZE
        local   .outLenTmp:QWORD
        test    rcx, rcx
        jz      .gz_null
        test    r8, r8
        jz      .gz_null
        cmp     rdx, 18
        jb      .gz_trunc
        mov     rsi, rcx
        cmp     byte [rsi], 1Fh
        jne     .gz_corrupt
        cmp     byte [rsi + 1], 8Bh
        jne     .gz_corrupt
        cmp     byte [rsi + 2], 8
        jne     .gz_corrupt
        movzx   ebx, byte [rsi + 3]     ; FLG
        mov     r12, 10                 ; pos

        test    ebx, 04h                ; FEXTRA
        jz      .gz_no_extra
        lea     rax, [r12 + 2]
        cmp     rax, rdx
        ja      .gz_trunc
        movzx   eax, word [rsi + r12]
        add     r12, 2
        add     r12, rax
.gz_no_extra:
        test    ebx, 08h                ; FNAME
        jz      .gz_no_name
.gz_skip_name:
        cmp     r12, rdx
        jae     .gz_trunc
        cmp     byte [rsi + r12], 0
        lea     r12, [r12 + 1]
        jne     .gz_skip_name
.gz_no_name:
        test    ebx, 10h                ; FCOMMENT
        jz      .gz_no_cmt
.gz_skip_cmt:
        cmp     r12, rdx
        jae     .gz_trunc
        cmp     byte [rsi + r12], 0
        lea     r12, [r12 + 1]
        jne     .gz_skip_cmt
.gz_no_cmt:
        test    ebx, 02h                ; FHCRC
        jz      .gz_no_hcrc
        add     r12, 2
.gz_no_hcrc:
        lea     rax, [r12 + 8]
        cmp     rdx, rax
        jb      .gz_trunc

        mov     [pSrc], rcx
        mov     [srcLen], rdx
        mov     [pDst], r8
        mov     [dstCap], r9
        mov     [.outLenTmp], 0

        add     rcx, r12
        sub     rdx, r12
        sub     rdx, 8
        lea     rax, [.outLenTmp]
        fastcall FasmZlibInflateRaw, rcx, rdx, r8, r9, rax
        test    eax, eax
        jnz     .gz_done

        ; Verify CRC-32 and ISIZE (mod 2^32)
        mov     rcx, [pDst]
        mov     rdx, [.outLenTmp]
        xor     r8d, r8d
        fastcall FasmZlibCrc32, rcx, rdx, r8d
        mov     rsi, [pSrc]
        add     rsi, [srcLen]
        sub     rsi, 8
        cmp     eax, dword [rsi]
        jne     .gz_cksum
        mov     rax, [.outLenTmp]
        cmp     eax, dword [rsi + 4]
        jne     .gz_cksum

        mov     rdx, [pOutLen]
        test    rdx, rdx
        jz      .gz_ok
        mov     rax, [.outLenTmp]
        mov     [rdx], rax
.gz_ok:
        xor     eax, eax
.gz_done:
        ret
.gz_corrupt:
        mov     eax, 1
        ret
.gz_trunc:
        mov     eax, 3
        ret
.gz_cksum:
        mov     eax, 4
        ret
.gz_null:
        mov     eax, 5
        ret
endp
