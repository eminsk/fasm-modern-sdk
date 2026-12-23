; ==============================================================================
; FASM Modern SDK - Pure x86-64 OOXML / XML Text & Entity Extractor
; File: include/xml_fast.inc
; Zero-CRT, zero-DLL, zero-heap, reentrant Microsoft x64 ABI routines.
;
; Exports:
;   FasmXmlDecodeEntity(pSrc, remLen, pOutChar, pConsumed) -> eax (bytes written)
;   FasmDocxXmlToText(pXml, xmlLen, pOut, outCap) -> rax (UTF-8 bytes written)
;   FasmXmlGetAttr(pTag, tagLen, pAttrName, attrLen, pOut, outCap) -> rax (bytes written, -1 if missing)
; ==============================================================================

; Decodes XML entity starting at pSrc (pointing at '&').
; Supports &amp; &lt; &gt; &quot; &apos; and numeric &#DDD; / &#xHHH; (UTF-8 encoded).
proc FasmXmlDecodeEntity uses rbx rsi rdi r12, pSrc, remLen, pOutBuf, pConsumed
        mov     rsi, rcx
        mov     rbx, rdx
        mov     rdi, r8
        mov     r12, r9
        mov     [pConsumed], r9
        test    rsi, rsi
        jz      .xde_raw
        test    rbx, rbx
        jz      .xde_raw
        cmp     rbx, 4
        jb      .xde_raw

        ; Named entities
        cmp     rbx, 5
        jb      .xde_chk4
        cmp     dword [rsi + 1], 'amp;'
        je      .xde_amp
.xde_chk4:
        movzx   eax, word [rsi + 1]
        movzx   edx, byte [rsi + 3]
        shl     edx, 16
        or      eax, edx
        cmp     eax, 'lt;'
        je      .xde_lt
        cmp     eax, 'gt;'
        je      .xde_gt
        cmp     rbx, 6
        jb      .xde_num
        cmp     dword [rsi + 1], 'quot'
        jne     .xde_chk_apos
        cmp     byte [rsi + 5], ';'
        je      .xde_quot
.xde_chk_apos:
        cmp     dword [rsi + 1], 'apos'
        jne     .xde_num
        cmp     byte [rsi + 5], ';'
        je      .xde_apos

.xde_num:
        cmp     byte [rsi + 1], '#'
        jne     .xde_raw
        xor     eax, eax                ; codepoint
        mov     rcx, 2
        cmp     byte [rsi + 2], 'x'
        je      .xde_hex_init
        cmp     byte [rsi + 2], 'X'
        je      .xde_hex_init
        ; Decimal &#DDD;
.xde_dec_loop:
        cmp     rcx, rbx
        jae     .xde_raw
        movzx   edx, byte [rsi + rcx]
        cmp     dl, ';'
        je      .xde_dec_end
        sub     edx, '0'
        cmp     edx, 9
        ja      .xde_raw
        cmp     eax, 10FFFFh
        ja      .xde_raw
        imul    eax, 10
        add     eax, edx
        inc     rcx
        jmp     .xde_dec_loop
.xde_dec_end:
        cmp     rcx, 2
        je      .xde_raw
        jmp     .xde_emit_cp

.xde_hex_init:
        mov     rcx, 3
.xde_hex_loop:
        cmp     rcx, rbx
        jae     .xde_raw
        movzx   edx, byte [rsi + rcx]
        cmp     dl, ';'
        je      .xde_hex_end
        cmp     dl, '0'
        jb      .xde_raw
        cmp     dl, '9'
        jbe     .xde_h_dig
        or      dl, 20h
        cmp     dl, 'a'
        jb      .xde_raw
        cmp     dl, 'f'
        ja      .xde_raw
        sub     dl, 'a' - 10
        jmp     .xde_h_add
.xde_h_dig:
        sub     dl, '0'
.xde_h_add:
        movzx   edx, dl
        cmp     eax, 10FFFFh
        ja      .xde_raw
        shl     eax, 4
        add     eax, edx
        inc     rcx
        jmp     .xde_hex_loop
.xde_hex_end:
        cmp     rcx, 3
        je      .xde_raw

.xde_emit_cp:
        inc     rcx                     ; consume ';'
        cmp     eax, 7Fh
        ja      .xde_utf8_2
        mov     byte [rdi], al
        mov     r10, [pConsumed]
        mov     [r10], rcx
        mov     eax, 1
        ret
.xde_utf8_2:
        cmp     eax, 7FFh
        ja      .xde_utf8_3
        mov     edx, eax
        shr     edx, 6
        or      edx, 0C0h
        mov     byte [rdi], dl
        mov     edx, eax
        and     edx, 3Fh
        or      edx, 80h
        mov     byte [rdi + 1], dl
        mov     r10, [pConsumed]
        mov     [r10], rcx
        mov     eax, 2
        ret
.xde_utf8_3:
        cmp     eax, 0FFFFh
        ja      .xde_utf8_4
        mov     edx, eax
        shr     edx, 12
        or      edx, 0E0h
        mov     byte [rdi], dl
        mov     edx, eax
        shr     edx, 6
        and     edx, 3Fh
        or      edx, 80h
        mov     byte [rdi + 1], dl
        mov     edx, eax
        and     edx, 3Fh
        or      edx, 80h
        mov     byte [rdi + 2], dl
        mov     r10, [pConsumed]
        mov     [r10], rcx
        mov     eax, 3
        ret
.xde_utf8_4:
        cmp     eax, 10FFFFh
        ja      .xde_raw
        mov     edx, eax
        shr     edx, 18
        or      edx, 0F0h
        mov     byte [rdi], dl
        mov     edx, eax
        shr     edx, 12
        and     edx, 3Fh
        or      edx, 80h
        mov     byte [rdi + 1], dl
        mov     edx, eax
        shr     edx, 6
        and     edx, 3Fh
        or      edx, 80h
        mov     byte [rdi + 2], dl
        mov     edx, eax
        and     edx, 3Fh
        or      edx, 80h
        mov     byte [rdi + 3], dl
        mov     r10, [pConsumed]
        mov     [r10], rcx
        mov     eax, 4
        ret

.xde_amp:
        mov     byte [rdi], '&'
        mov     r10, [pConsumed]
        mov     qword [r10], 5
        mov     eax, 1
        ret
.xde_lt:
        mov     byte [rdi], '<'
        mov     r10, [pConsumed]
        mov     qword [r10], 4
        mov     eax, 1
        ret
.xde_gt:
        mov     byte [rdi], '>'
        mov     r10, [pConsumed]
        mov     qword [r10], 4
        mov     eax, 1
        ret
.xde_quot:
        mov     byte [rdi], '"'
        mov     r10, [pConsumed]
        mov     qword [r10], 6
        mov     eax, 1
        ret
.xde_apos:
        mov     byte [rdi], 27h
        mov     r10, [pConsumed]
        mov     qword [r10], 6
        mov     eax, 1
        ret
.xde_raw:
        mov     byte [rdi], '&'
        mov     r10, [pConsumed]
        mov     qword [r10], 1
        mov     eax, 1
        ret
endp


; Extract readable UTF-8 text from Word word/document.xml or Excel xl/sharedStrings.xml.
; Handles <w:t>, <m:t>, <t>, </w:p>, </si>, </w:tc>, <w:tab/>, <w:br/>, and all XML entities.
proc FasmDocxXmlToText uses rbx rsi rdi r12 r13 r14, pXml, xmlLen, pOut, outCap
        local   .consumed:QWORD
        mov     rsi, rcx
        lea     r12, [rcx + rdx]        ; src end
        mov     rdi, r8
        mov     r14, r8                 ; save original pOut
        mov     [pOut], r8
        xor     eax, eax
        cmp     r9, 16
        jb      .dx_done
        lea     r13, [r8 + r9 - 8]      ; dst limit (reserve space for UTF-8 + CRLF + NUL)
        xor     ebx, ebx                ; in_text flag

.dx_loop:
        cmp     rsi, r12
        jae     .dx_finish
        cmp     rdi, r13
        jae     .dx_finish
        mov     al, [rsi]
        cmp     al, '<'
        je      .dx_tag
        test    ebx, ebx
        jz      .dx_skip_ch
        cmp     al, '&'
        je      .dx_entity
        mov     [rdi], al
        inc     rdi
.dx_skip_ch:
        inc     rsi
        jmp     .dx_loop

.dx_entity:
        mov     rdx, r12
        sub     rdx, rsi
        lea     r9, [.consumed]
        fastcall FasmXmlDecodeEntity, rsi, rdx, rdi, r9
        add     rdi, rax
        add     rsi, [.consumed]
        jmp     .dx_loop

.dx_tag:
        mov     rdx, r12
        sub     rdx, rsi
        cmp     rdx, 3
        jb      .dx_skip_tag
        ; <t> or <t ...> (xlsx sharedStrings)
        cmp     byte [rsi + 1], 't'
        jne     .dx_chk_wt
        mov     cl, [rsi + 2]
        cmp     cl, '>'
        je      .dx_text_on
        cmp     cl, ' '
        je      .dx_text_on
.dx_chk_wt:
        cmp     rdx, 5
        jb      .dx_skip_tag
        mov     eax, [rsi]
        cmp     eax, '<w:t'
        je      .dx_wt_open
        cmp     eax, '<m:t'
        je      .dx_wt_open
        cmp     eax, '</w:'
        je      .dx_close_w
        cmp     eax, '</m:'
        je      .dx_close_w
        cmp     eax, '</t>'
        je      .dx_text_off
        cmp     eax, '</si'
        je      .dx_para
        cmp     eax, '<w:b'
        je      .dx_chk_br
        jmp     .dx_skip_tag

.dx_wt_open:
        mov     cl, [rsi + 4]
        cmp     cl, '>'
        je      .dx_text_on
        cmp     cl, ' '
        je      .dx_text_on
        cmp     rdx, 8
        jb      .dx_skip_tag
        cmp     dword [rsi + 3], 'tab/'
        je      .dx_tab
        cmp     dword [rsi + 3], 'tab '
        je      .dx_tab
        jmp     .dx_skip_tag

.dx_close_w:
        cmp     rdx, 6
        jb      .dx_skip_tag
        mov     cx, [rsi + 4]
        cmp     cx, 't>'
        je      .dx_text_off
        cmp     cx, 'p>'
        je      .dx_para
        cmp     rdx, 7
        jb      .dx_skip_tag
        mov     ecx, [rsi + 4]
        and     ecx, 0FFFFFFh
        cmp     ecx, 'tc>'
        je      .dx_tab
        cmp     ecx, 'tr>'
        je      .dx_para
        jmp     .dx_skip_tag

.dx_chk_br:
        cmp     rdx, 6
        jb      .dx_skip_tag
        cmp     byte [rsi + 4], 'r'
        jne     .dx_skip_tag
        mov     cl, [rsi + 5]
        cmp     cl, '/'
        je      .dx_para
        cmp     cl, ' '
        je      .dx_para
        jmp     .dx_skip_tag

.dx_text_on:
        mov     ebx, 1
        jmp     .dx_skip_tag
.dx_text_off:
        xor     ebx, ebx
        jmp     .dx_skip_tag
.dx_para:
        mov     word [rdi], 0A0Dh
        add     rdi, 2
        jmp     .dx_skip_tag
.dx_tab:
        mov     byte [rdi], 9
        inc     rdi
.dx_skip_tag:
        inc     rsi
        cmp     rsi, r12
        jae     .dx_finish
        cmp     byte [rsi], '>'
        jne     .dx_skip_tag
        inc     rsi
        jmp     .dx_loop

.dx_finish:
        mov     byte [rdi], 0
        mov     rax, rdi
        sub     rax, r14
.dx_done:
        ret
endp


; Find an attribute value inside a single XML start tag `<tag ... name="val" ...>`.
; Returns RAX = bytes copied (decoded), or -1 if attribute not found.
proc FasmXmlGetAttr uses rbx rsi rdi r12 r13 r14, pTag, tagLen, pAttrName, attrLen, pOut, outCap
        local   .consumed:QWORD
        local   .entBuf:QWORD
        mov     rsi, rcx
        lea     r12, [rcx + rdx]
        mov     r13, r8
        mov     r14, r9
        mov     rdi, [pOut]
        mov     rbx, [outCap]
        test    rbx, rbx
        jz      .xga_miss
        dec     rbx                     ; reserve NUL

.xga_scan:
        cmp     rsi, r12
        jae     .xga_miss
        mov     al, [rsi]
        cmp     al, '>'
        je      .xga_miss
        cmp     al, '"'
        je      .xga_skip_q
        cmp     al, 27h
        je      .xga_skip_q
        cmp     al, ' '
        je      .xga_ws
        cmp     al, 9
        je      .xga_ws
        cmp     al, 10
        je      .xga_ws
        cmp     al, 13
        je      .xga_ws
        inc     rsi
        jmp     .xga_scan

.xga_skip_q:
        mov     dl, al
.xga_skip_q_loop:
        inc     rsi
        cmp     rsi, r12
        jae     .xga_miss
        cmp     [rsi], dl
        jne     .xga_skip_q_loop
        inc     rsi
        jmp     .xga_scan

.xga_ws:
        inc     rsi
        cmp     rsi, r12
        jae     .xga_miss
        mov     al, [rsi]
        cmp     al, ' '
        je      .xga_ws
        cmp     al, 9
        je      .xga_ws
        cmp     al, 10
        je      .xga_ws
        cmp     al, 13
        je      .xga_ws
        cmp     al, '>'
        je      .xga_miss

        ; Check if attrName matches at rsi followed by '='
        mov     rax, r12
        sub     rax, rsi
        cmp     rax, r14
        jbe     .xga_miss
        push    rsi
        push    rdi
        mov     rdi, r13
        mov     rcx, r14
        repe    cmpsb
        pop     rdi
        mov     rax, rsi
        pop     rsi
        jne     .xga_scan
        cmp     byte [rax], '='
        jne     .xga_scan
        lea     rsi, [rax + 1]
        cmp     rsi, r12
        jae     .xga_miss
        mov     dl, [rsi]
        cmp     dl, '"'
        je      .xga_copy_init
        cmp     dl, 27h
        jne     .xga_miss

.xga_copy_init:
        mov     r14b, dl                ; quote char
        inc     rsi
        xor     r13, r13                ; output length
.xga_copy:
        cmp     rsi, r12
        jae     .xga_done
        mov     al, [rsi]
        cmp     al, r14b
        je      .xga_done
        cmp     r13, rbx
        jae     .xga_done
        cmp     al, '&'
        jne     .xga_plain
        mov     rdx, r12
        sub     rdx, rsi
        lea     r8, [.entBuf]
        lea     r9, [.consumed]
        fastcall FasmXmlDecodeEntity, rsi, rdx, r8, r9
        lea     rcx, [r13 + rax]
        cmp     rcx, rbx
        ja      .xga_done
        xor     ecx, ecx
.xga_ecp:
        cmp     ecx, eax
        jae     .xga_ecp_done
        mov     dl, byte [.entBuf + rcx]
        mov     [rdi + rcx], dl
        inc     ecx
        jmp     .xga_ecp
.xga_ecp_done:
        add     rdi, rax
        add     r13, rax
        add     rsi, [.consumed]
        jmp     .xga_copy
.xga_plain:
        mov     byte [rdi], al
        inc     rdi
        inc     r13
        inc     rsi
        jmp     .xga_copy

.xga_done:
        mov     byte [rdi], 0
        mov     rax, r13
        ret
.xga_miss:
        mov     rax, -1
        ret
endp
