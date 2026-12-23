; ==============================================================================
; FASM Modern SDK - Pure x86-64 ZIP / OOXML Archive Extractor
; File: include/zip_ooxml.inc
; Zero-CRT, zero-DLL, zero-heap reader for .zip, .xlsx, .docx, .odt archives.
; Depends on: include/zlib_fast.inc
;
; Exports:
;   FasmZipFindEntry(pZip, zipLen, pName, nameLen, pDataOut, pCompOut, pUncompOut, pMethodOut) -> eax
;   FasmZipExtractEntry(pZip, zipLen, pName, nameLen, pDst, dstCap, pOutLen) -> eax
;
; Return codes:
;   0 = OK
;   1 = invalid ZIP archive
;   2 = output buffer too small
;   3 = truncated / corrupt entry
;   4 = checksum mismatch / unsupported method
;   5 = null pointer
;   6 = entry not found
; ==============================================================================

proc FasmZipFindEntry uses rbx rsi rdi r12 r13 r14 r15, pZip, zipLen, pName, nameLen, pDataOut, pCompOut, pUncompOut, pMethodOut
        ; Walk EOCD (0x06054B50) backwards from end of file (handles up to 64KB comment)
        test    rcx, rcx
        jz      .zf_null
        test    r8, r8
        jz      .zf_null
        cmp     rdx, 22
        jb      .zf_bad

        mov     [pZip], rcx
        mov     [zipLen], rdx
        mov     [pName], r8
        mov     [nameLen], r9

        mov     rax, rdx
        sub     rax, 22                 ; start search offset
        xor     r10, r10                ; min search offset
        cmp     rdx, 65557
        jbe     .zf_min_ok
        mov     r10, rdx
        sub     r10, 65557
.zf_min_ok:
        mov     rsi, rcx
.zf_find_eocd:
        cmp     dword [rsi + rax], 06054B50h
        je      .zf_found_eocd
        cmp     rax, r10
        je      .zf_bad
        dec     rax
        jmp     .zf_find_eocd

.zf_found_eocd:
        lea     rbx, [rsi + rax]
        movzx   r12d, word [rbx + 10]   ; total entries on disk
        mov     r13d, dword [rbx + 16]  ; central directory offset
        mov     r14, r13
        cmp     r14, rdx
        jae     .zf_bad

        xor     r15d, r15d              ; entry index
.zf_cd_loop:
        cmp     r15d, r12d
        jae     .zf_not_found
        lea     rax, [r14 + 46]
        cmp     rax, rdx
        ja      .zf_bad
        lea     rbx, [rsi + r14]
        cmp     dword [rbx], 02014B50h
        jne     .zf_bad

        movzx   ecx, word [rbx + 28]    ; file name length
        movzx   r10d, word [rbx + 30]   ; extra length
        movzx   r11d, word [rbx + 32]   ; comment length
        lea     rax, [r14 + 46]
        add     rax, rcx
        add     rax, r10
        add     rax, r11
        cmp     rax, rdx
        ja      .zf_bad

        ; Compare name length and exact bytes (case-sensitive, ZIP spec)
        cmp     rcx, [nameLen]
        jne     .zf_cd_next
        push    rsi
        push    rdi
        push    rcx
        lea     rsi, [rbx + 46]
        mov     rdi, [pName]
        repe    cmpsb
        pop     rcx
        pop     rdi
        pop     rsi
        jne     .zf_cd_next

        ; Entry matched! Read sizes/method/local-header-offset from Central Directory
        movzx   eax, word [rbx + 10]    ; compression method
        mov     r10d, dword [rbx + 20]  ; compressed size
        mov     r11d, dword [rbx + 24]  ; uncompressed size
        mov     ecx, dword [rbx + 42]   ; local header offset

        lea     r8, [rcx + 30]
        cmp     r8, rdx
        ja      .zf_bad
        lea     r9, [rsi + rcx]
        cmp     dword [r9], 04034B50h
        jne     .zf_bad
        movzx   r8d, word [r9 + 26]     ; local name length
        movzx   edi, word [r9 + 28]     ; local extra length
        add     rcx, 30
        add     rcx, r8
        add     rcx, rdi
        lea     r8, [rcx + r10]
        cmp     r8, rdx
        ja      .zf_bad

        ; Store outputs if pointers are non-null
        mov     r8, [pDataOut]
        test    r8, r8
        jz      .zf_skip_data
        lea     r9, [rsi + rcx]
        mov     [r8], r9
.zf_skip_data:
        mov     r8, [pCompOut]
        test    r8, r8
        jz      .zf_skip_comp
        mov     [r8], r10
.zf_skip_comp:
        mov     r8, [pUncompOut]
        test    r8, r8
        jz      .zf_skip_uncomp
        mov     [r8], r11
.zf_skip_uncomp:
        mov     r8, [pMethodOut]
        test    r8, r8
        jz      .zf_ok
        mov     [r8], rax
.zf_ok:
        xor     eax, eax
        ret

.zf_cd_next:
        add     r14, 46
        add     r14, rcx
        add     r14, r10
        add     r14, r11
        inc     r15d
        jmp     .zf_cd_loop

.zf_bad:
        mov     eax, 1
        ret
.zf_null:
        mov     eax, 5
        ret
.zf_not_found:
        mov     eax, 6
        ret
endp


proc FasmZipExtractEntry uses rsi rdi r12, pZip, zipLen, pName, nameLen, pDst, dstCap, pOutLen
        local   .pEntry:QWORD
        local   .compSz:QWORD
        local   .uncompSz:QWORD
        local   .method:QWORD

        test    rcx, rcx
        jz      .ze_null
        test    r8, r8
        jz      .ze_null
        cmp     qword [pDst], 0
        je      .ze_null

        lea     rax, [.pEntry]
        lea     r10, [.compSz]
        lea     r11, [.uncompSz]
        lea     r12, [.method]
        fastcall FasmZipFindEntry, rcx, rdx, r8, r9, rax, r10, r11, r12
        test    eax, eax
        jnz     .ze_ret

        mov     rax, [.method]
        test    rax, rax
        jz      .ze_stored
        cmp     rax, 8
        je      .ze_deflate
        mov     eax, 4
        ret

.ze_stored:
        mov     rcx, [.uncompSz]
        cmp     rcx, [dstCap]
        ja      .ze_buf
        mov     rsi, [.pEntry]
        mov     rdi, [pDst]
        rep     movsb
        mov     rdx, [pOutLen]
        test    rdx, rdx
        jz      .ze_ok
        mov     rax, [.uncompSz]
        mov     [rdx], rax
.ze_ok:
        xor     eax, eax
.ze_ret:
        ret

.ze_deflate:
        mov     rcx, [.pEntry]
        mov     rdx, [.compSz]
        mov     r8, [pDst]
        mov     r9, [dstCap]
        mov     rax, [pOutLen]
        fastcall FasmZlibInflateRaw, rcx, rdx, r8, r9, rax
        ret

.ze_buf:
        mov     eax, 2
        ret
.ze_null:
        mov     eax, 5
        ret
endp
