; ==============================================================================
; FASM Modern SDK - Pure x86-64 OOXML Spreadsheet (.xlsx) Parser
; File: include/xlsx_ooxml.inc
; Zero-CRT, zero-DLL, zero-Win32-API, zero-heap, reentrant Microsoft x64 ABI.
; Requires: macro/proc64.inc, xml_fast.inc (FasmXmlDecodeEntity, FasmXmlGetAttr)
;
; Exports:
;   FasmXlsxColRowFromRef(pRef, refLen, pColOut, pRowOut) -> eax (0=OK, 1=err)
;   FasmXlsxParseSharedStrings(pXml, xmlLen, pTextBuf, textCap, pOffsets, maxStr) -> rax (count)
;   FasmXlsxParseWorkbookSheets(pWbXml, wbLen, pRelsXml, relsLen, pNamesBuf, pPathsBuf, maxSheets) -> rax (count)
;     pNamesBuf: maxSheets * 128 bytes (NUL-terminated UTF-8 sheet names)
;     pPathsBuf: maxSheets * 128 bytes (NUL-terminated normalized ZIP entry paths)
;   FasmXlsxParseFills(pStylesXml, xmlLen, pFills, maxFills) -> rax (count)
;     pFills: dword array: bit31=has_bk, low 24 bits=Windows BGR COLORREF
;   FasmXlsxParseFonts(pStylesXml, xmlLen, pFonts, maxFonts) -> rax (count)
;     pFonts: dword array: bit31=has_fg, bit30=bold, low 24 bits=Windows BGR COLORREF
;   FasmXlsxParseCellXfs(pStylesXml, xmlLen, pXfs, maxXfs) -> rax (count)
;     pXfs: 8-byte entries: word fillId, word fontId, word numFmtId, byte align, byte flags
;   FasmXlsxParseCols(pSheetXml, xmlLen, pWidthsPx, maxCols) -> rax (count)
;     pWidthsPx: dword array indexed by 1-based column (1..maxCols-1)
;   FasmXlsxParseMerges(pSheetXml, xmlLen, pMerges, maxMerges) -> rax (count)
;     pMerges: 8-byte entries: word r1(0-b), word r2(0-b), byte c1(1-b), byte c2(1-b), byte align, byte flags
;   FasmXlsxParseSheetCells(pSheetXml, xmlLen, pSsBuf, pSsOffs, ssCount, pCallback, pUser) -> rax (cellCount)
;     pCallback(pUser, pCellRec) where pCellRec points to:
;       +0  dd row (0-based)
;       +4  dd col (0-based)
;       +8  dd styleIdx
;       +12 dd flags (bit0=has_val, bit1=has_formula, bit2=is_string)
;       +16 dq pValUtf8
;       +24 dq pFormUtf8
; ==============================================================================

; Internal helper: scan ASCII buffer [rsi, r12) for needle [r8, r8+r9).
; Returns RAX = pointer to first match, or 0 if not found.
proc _XlsxFindSub uses rbx rsi rdi r12 r13, pHay, hayLen, pNeedle, needleLen
        mov     rsi, rcx
        mov     rbx, rdx
        mov     r12, r8
        mov     r13, r9
        test    r13, r13
        jz      .xfs_miss
        cmp     rbx, r13
        jb      .xfs_miss
        sub     rbx, r13
        inc     rbx                     ; max start positions
.xfs_outer:
        push    rsi
        mov     rdi, r12
        mov     rcx, r13
        repe    cmpsb
        pop     rsi
        je      .xfs_hit
        inc     rsi
        dec     rbx
        jnz     .xfs_outer
.xfs_miss:
        xor     eax, eax
        ret
.xfs_hit:
        mov     rax, rsi
        ret
endp


; Internal helper: parse unsigned decimal ASCII integer at [rcx, rcx+rdx) -> eax.
proc _XlsxParseUint uses rsi, pStr, strLen
        xor     eax, eax
        mov     rsi, rcx
        test    rsi, rsi
        jz      .xpu_done
        test    rdx, rdx
        jz      .xpu_done
.xpu_loop:
        movzx   ecx, byte [rsi]
        sub     ecx, '0'
        cmp     ecx, 9
        ja      .xpu_done
        imul    eax, 10
        add     eax, ecx
        inc     rsi
        dec     rdx
        jnz     .xpu_loop
.xpu_done:
        ret
endp


; Internal helper: parse 6 or 8 hex digits (RRGGBB / AARRGGBB) -> eax = Windows BGR COLORREF (00BBGGRRh).
proc _XlsxParseHexColor uses rbx rsi, pHex, hexLen
        mov     rsi, rcx
        mov     rbx, rdx
        cmp     rbx, 8
        jne     .xhc_chk6
        add     rsi, 2                  ; skip AA
        mov     rbx, 6
.xhc_chk6:
        cmp     rbx, 6
        jne     .xhc_zero
        xor     r8d, r8d                ; accumulate RRGGBB
        mov     r9d, 6
.xhc_loop:
        movzx   eax, byte [rsi]
        cmp     al, '0'
        jb      .xhc_zero
        cmp     al, '9'
        jbe     .xhc_dig
        or      al, 20h
        cmp     al, 'a'
        jb      .xhc_zero
        cmp     al, 'f'
        ja      .xhc_zero
        sub     al, 'a' - 10
        jmp     .xhc_add
.xhc_dig:
        sub     al, '0'
.xhc_add:
        movzx   eax, al
        shl     r8d, 4
        or      r8d, eax
        inc     rsi
        dec     r9d
        jnz     .xhc_loop
        ; Convert 0x00RRGGBB -> 0x00BBGGRR
        mov     eax, r8d
        shr     eax, 16                 ; R in low byte
        mov     ecx, r8d
        and     ecx, 0000FF00h          ; G in bits 8..15
        mov     edx, r8d
        and     edx, 000000FFh
        shl     edx, 16                 ; B in bits 16..23
        or      eax, ecx
        or      eax, edx
        ret
.xhc_zero:
        xor     eax, eax
        ret
endp


; Internal helper: copy [pSrc, pSrc+srcLen) decoding XML entities into [pDst, pDst+dstCap-1], NUL-terminate.
; Returns RAX = decoded byte length.
proc _XlsxCopyDecodeXml uses rbx rsi rdi r12 r13, pSrc, srcLen, pDst, dstCap
        local   .consumed:QWORD
        local   .entBuf:QWORD
        mov     rsi, rcx
        lea     r12, [rcx + rdx]
        mov     rdi, r8
        mov     r13, r8                 ; save start
        mov     rbx, r9
        test    rbx, rbx
        jz      .xcd_zero
        dec     rbx                     ; reserve NUL
.xcd_loop:
        cmp     rsi, r12
        jae     .xcd_done
        mov     rax, rdi
        sub     rax, r13
        cmp     rax, rbx
        jae     .xcd_done
        mov     al, [rsi]
        cmp     al, '&'
        je      .xcd_ent
        mov     [rdi], al
        inc     rdi
        inc     rsi
        jmp     .xcd_loop
.xcd_ent:
        mov     rdx, r12
        sub     rdx, rsi
        lea     r8, [.entBuf]
        lea     r9, [.consumed]
        fastcall FasmXmlDecodeEntity, rsi, rdx, r8, r9
        mov     rcx, rdi
        sub     rcx, r13
        add     rcx, rax
        cmp     rcx, rbx
        ja      .xcd_done
        xor     ecx, ecx
.xcd_cp:
        cmp     ecx, eax
        jae     .xcd_cp_done
        mov     dl, byte [.entBuf + rcx]
        mov     [rdi + rcx], dl
        inc     ecx
        jmp     .xcd_cp
.xcd_cp_done:
        add     rdi, rax
        add     rsi, [.consumed]
        jmp     .xcd_loop
.xcd_done:
        mov     byte [rdi], 0
        mov     rax, rdi
        sub     rax, r13
        ret
.xcd_zero:
        xor     eax, eax
        ret
endp


; Parse cell reference like "A1", "AB12", "$C$5" -> 0-based col & row.
; Returns EAX = 0 on success, 1 on invalid.
proc FasmXlsxColRowFromRef uses rbx rsi, pRef, refLen, pColOut, pRowOut
        mov     rsi, rcx
        mov     rbx, rdx
        mov     [pColOut], r8
        mov     [pRowOut], r9
        test    rsi, rsi
        jz      .cr_err
        test    rbx, rbx
        jz      .cr_err
        lea     r10, [rsi + rbx]
        cmp     byte [rsi], '$'
        jne     .cr_col_init
        inc     rsi
        cmp     rsi, r10
        jae     .cr_err
.cr_col_init:
        xor     eax, eax                ; 1-based col accumulator
        xor     ecx, ecx                ; letter count
.cr_col:
        cmp     rsi, r10
        jae     .cr_err
        movzx   edx, byte [rsi]
        mov     r11d, edx
        or      r11d, 20h
        cmp     r11d, 'a'
        jb      .cr_col_done
        cmp     r11d, 'z'
        ja      .cr_col_done
        sub     r11d, 'a' - 1
        imul    eax, 26
        add     eax, r11d
        inc     ecx
        inc     rsi
        jmp     .cr_col
.cr_col_done:
        test    ecx, ecx
        jz      .cr_err
        dec     eax                     ; 0-based col
        mov     r11, [pColOut]
        test    r11, r11
        jz      .cr_skip_c
        mov     dword [r11], eax
.cr_skip_c:
        cmp     rsi, r10
        jae     .cr_err
        cmp     byte [rsi], '$'
        jne     .cr_row_init
        inc     rsi
        cmp     rsi, r10
        jae     .cr_err
.cr_row_init:
        xor     eax, eax                ; 1-based row
        xor     ecx, ecx                ; digit count
.cr_row:
        cmp     rsi, r10
        jae     .cr_row_done
        movzx   edx, byte [rsi]
        sub     edx, '0'
        cmp     edx, 9
        ja      .cr_row_done
        imul    eax, 10
        add     eax, edx
        inc     ecx
        inc     rsi
        jmp     .cr_row
.cr_row_done:
        test    ecx, ecx
        jz      .cr_err
        test    eax, eax
        jz      .cr_err
        dec     eax                     ; 0-based row
        mov     r11, [pRowOut]
        test    r11, r11
        jz      .cr_ok
        mov     dword [r11], eax
.cr_ok:
        xor     eax, eax
        ret
.cr_err:
        mov     eax, 1
        ret
endp


; Parse xl/sharedStrings.xml into contiguous NUL-terminated UTF-8 buffer + dword offset table.
proc FasmXlsxParseSharedStrings uses rbx rsi rdi r12 r13 r14 r15, pXml, xmlLen, pTextBuf, textCap, pOffsets, maxStr
        local   .xmlEnd:QWORD
        local   .siEnd:QWORD
        local   .txtCur:QWORD
        local   .txtEnd:QWORD
        local   .count:QWORD
        local   .sOpen:DWORD
        local   .sClose:DWORD
        local   .sTEnd:DWORD
        mov     rsi, rcx
        mov     [pXml], rcx
        mov     [xmlLen], rdx
        mov     [pTextBuf], r8
        mov     [textCap], r9
        lea     rax, [rcx + rdx]
        mov     [.xmlEnd], rax
        mov     [.txtCur], r8
        lea     rax, [r8 + r9]
        mov     [.txtEnd], rax
        mov     qword [.count], 0
        test    rsi, rsi
        jz      .ss_done
        test    r9, r9
        jz      .ss_done

        mov     dword [.sOpen], '<si>'
        mov     dword [.sClose], '</si'
        mov     dword [.sTEnd], '</t>'

.ss_loop:
        mov     rax, [.count]
        cmp     rax, [maxStr]
        jae     .ss_done
        mov     rdx, [.xmlEnd]
        sub     rdx, rsi
        cmp     rdx, 4
        jb      .ss_done
        lea     r8, [.sOpen]
        fastcall _XlsxFindSub, rsi, rdx, r8, 4
        test    rax, rax
        jz      .ss_check_attr_si
        mov     rsi, rax
        add     rsi, 4
        jmp     .ss_have_si

.ss_check_attr_si:
        jmp     .ss_done

.ss_have_si:
        mov     rdx, [.xmlEnd]
        sub     rdx, rsi
        lea     r8, [.sClose]
        fastcall _XlsxFindSub, rsi, rdx, r8, 4
        test    rax, rax
        jz      .ss_done
        mov     [.siEnd], rax

        ; Record offset = txtCur - pTextBuf
        mov     rdi, [.txtCur]
        mov     rax, [.txtEnd]
        cmp     rdi, rax
        jae     .ss_done
        mov     rcx, rdi
        sub     rcx, [pTextBuf]
        mov     r10, [pOffsets]
        mov     r11, [.count]
        mov     dword [r10 + r11*4], ecx

        ; Collect all <t>...</t> or <t ...>...</t> inside [rsi, .siEnd)
        mov     rbx, rsi
.ss_t_loop:
        cmp     rbx, [.siEnd]
        jae     .ss_si_end
        cmp     byte [rbx], '<'
        jne     .ss_t_next
        mov     rax, [.siEnd]
        sub     rax, rbx
        cmp     rax, 3
        jb      .ss_si_end
        cmp     byte [rbx + 1], 't'
        jne     .ss_t_next
        mov     cl, [rbx + 2]
        cmp     cl, '>'
        je      .ss_t_gt_found
        cmp     cl, ' '
        jne     .ss_t_next
        ; Find '>' of <t ...>
        add     rbx, 2
.ss_t_seek_gt:
        cmp     rbx, [.siEnd]
        jae     .ss_si_end
        cmp     byte [rbx], '>'
        je      .ss_t_gt_found_at
        inc     rbx
        jmp     .ss_t_seek_gt
.ss_t_gt_found:
        add     rbx, 2
.ss_t_gt_found_at:
        cmp     byte [rbx - 1], '/'
        je      .ss_t_next              ; self-closing <t/>
        inc     rbx                     ; content start
        mov     r12, rbx
        mov     rdx, [.siEnd]
        sub     rdx, r12
        lea     r8, [.sTEnd]
        fastcall _XlsxFindSub, r12, rdx, r8, 4
        test    rax, rax
        jz      .ss_si_end
        mov     r13, rax                ; end of text content
        mov     rdx, r13
        sub     rdx, r12
        mov     r9, [.txtEnd]
        sub     r9, rdi
        cmp     r9, 2
        jb      .ss_si_end
        fastcall _XlsxCopyDecodeXml, r12, rdx, rdi, r9
        add     rdi, rax
        mov     rbx, r13
        add     rbx, 4
        jmp     .ss_t_loop
.ss_t_next:
        inc     rbx
        jmp     .ss_t_loop

.ss_si_end:
        mov     byte [rdi], 0
        inc     rdi
        mov     [.txtCur], rdi
        inc     qword [.count]
        mov     rsi, [.siEnd]
        add     rsi, 5
        jmp     .ss_loop

.ss_done:
        mov     rax, [.count]
        ret
endp


; Parse xl/workbook.xml + xl/_rels/workbook.xml.rels -> sheet names & normalized ZIP paths.
; pNamesBuf & pPathsBuf have fixed 128-byte stride per sheet.
proc FasmXlsxParseWorkbookSheets uses rbx rsi rdi r12 r13 r14 r15, pWbXml, wbLen, pRelsXml, relsLen, pNamesBuf, pPathsBuf, maxSheets
        local   .wbEnd:QWORD
        local   .relsEnd:QWORD
        local   .count:QWORD
        local   .tagEnd:QWORD
        local   .sSheet:QWORD
        local   .sRel:QWORD
        local   .sNameAttr:QWORD
        local   .sRidAttr:QWORD
        local   .sIdAttr:QWORD
        local   .sTargetAttr:QWORD
        local   .ridBuf:rb 48
        local   .relIdBuf:rb 48
        local   .tgtBuf:rb 128
        mov     rsi, rcx
        mov     [pWbXml], rcx
        mov     [wbLen], rdx
        mov     [pRelsXml], r8
        mov     [relsLen], r9
        lea     rax, [rcx + rdx]
        mov     [.wbEnd], rax
        lea     rax, [r8 + r9]
        mov     [.relsEnd], rax
        mov     qword [.count], 0
        test    rsi, rsi
        jz      .wb_done

        ; Small inline ASCII tags (stored on stack — zero .data section dependency!)
        mov     dword [.sSheet], '<she'
        mov     dword [.sSheet + 4], 'et '
        mov     rax, '<Relatio'
        mov     [.sRel], rax
        mov     dword [.sNameAttr], 'name'
        mov     dword [.sRidAttr], 'r:id'
        mov     word  [.sIdAttr], 'Id'
        mov     dword [.sTargetAttr], 'Targ'
        mov     word  [.sTargetAttr + 4], 'et'

.wb_loop:
        mov     rax, [.count]
        cmp     rax, [maxSheets]
        jae     .wb_done
        mov     rdx, [.wbEnd]
        sub     rdx, rsi
        cmp     rdx, 7
        jb      .wb_done
        lea     r8, [.sSheet]
        fastcall _XlsxFindSub, rsi, rdx, r8, 7
        test    rax, rax
        jz      .wb_done
        mov     rsi, rax
        ; Find tag end '>'
        mov     rbx, rsi
.wb_seek_gt:
        cmp     rbx, [.wbEnd]
        jae     .wb_done
        cmp     byte [rbx], '>'
        je      .wb_got_gt
        inc     rbx
        jmp     .wb_seek_gt
.wb_got_gt:
        inc     rbx
        mov     [.tagEnd], rbx
        mov     r12, rbx
        sub     r12, rsi                ; tagLen

        ; Compute destination name slot
        mov     rax, [.count]
        shl     rax, 7
        mov     r13, [pNamesBuf]
        add     r13, rax
        mov     r14, [pPathsBuf]
        add     r14, rax
        mov     byte [r13], 0
        mov     byte [r14], 0

        ; name="..."
        lea     r8, [.sNameAttr]
        fastcall FasmXmlGetAttr, rsi, r12, r8, 4, r13, 128
        cmp     rax, 0
        jl      .wb_next

        ; r:id="..." (fallback to id="...")
        lea     r8, [.sRidAttr]
        lea     r10, [.ridBuf]
        mov     byte [r10], 0
        fastcall FasmXmlGetAttr, rsi, r12, r8, 4, r10, 48
        cmp     rax, 0
        jle     .wb_next
        mov     r15, rax                ; ridLen

        ; Scan pRelsXml for matching <Relationship ... Id="<rid>" Target="...">
        mov     rbx, [pRelsXml]
        test    rbx, rbx
        jz      .wb_next
.wb_rel_loop:
        mov     rdx, [.relsEnd]
        sub     rdx, rbx
        cmp     rdx, 14
        jb      .wb_next
        lea     r8, [.sRel]
        fastcall _XlsxFindSub, rbx, rdx, r8, 8
        test    rax, rax
        jz      .wb_next
        mov     rbx, rax
        mov     rdi, rbx
.wb_rel_gt:
        cmp     rdi, [.relsEnd]
        jae     .wb_next
        cmp     byte [rdi], '>'
        je      .wb_rel_got_gt
        inc     rdi
        jmp     .wb_rel_gt
.wb_rel_got_gt:
        inc     rdi
        mov     rdx, rdi
        sub     rdx, rbx                ; relTagLen
        push    rdi
        lea     r8, [.sIdAttr]
        lea     r10, [.relIdBuf]
        fastcall FasmXmlGetAttr, rbx, rdx, r8, 2, r10, 48
        pop     rdi
        cmp     rax, r15
        jne     .wb_rel_adv
        ; Compare relIdBuf with ridBuf
        push    rsi
        push    rdi
        lea     rsi, [.ridBuf]
        lea     rdi, [.relIdBuf]
        mov     rcx, r15
        repe    cmpsb
        pop     rdi
        pop     rsi
        jne     .wb_rel_adv

        ; Matched! Extract Target="..."
        mov     rdx, rdi
        sub     rdx, rbx
        lea     r8, [.sTargetAttr]
        lea     r10, [.tgtBuf]
        mov     byte [r10], 0
        fastcall FasmXmlGetAttr, rbx, rdx, r8, 6, r10, 128
        cmp     rax, 0
        jle     .wb_next

        ; Normalize path: strip leading '/'/'\' and prepend 'xl/' if missing
        lea     rdi, [.tgtBuf]
.wb_strip_sl:
        mov     al, [rdi]
        cmp     al, '/'
        je      .wb_do_strip
        cmp     al, '\'
        je      .wb_do_strip
        jmp     .wb_chk_xl
.wb_do_strip:
        inc     rdi
        jmp     .wb_strip_sl
.wb_chk_xl:
        mov     rcx, r14                ; dst path buf
        mov     al, [rdi]
        or      al, 20h
        cmp     al, 'x'
        jne     .wb_prepend_xl
        mov     al, [rdi + 1]
        or      al, 20h
        cmp     al, 'l'
        jne     .wb_prepend_xl
        mov     al, [rdi + 2]
        cmp     al, '/'
        je      .wb_copy_path
        cmp     al, '\'
        je      .wb_copy_path
.wb_prepend_xl:
        mov     byte [rcx], 'x'
        mov     byte [rcx + 1], 'l'
        mov     byte [rcx + 2], '/'
        add     rcx, 3
.wb_copy_path:
        mov     rdx, rcx
        sub     rdx, r14
        cmp     rdx, 126
        jae     .wb_path_done
        mov     al, [rdi]
        test    al, al
        jz      .wb_path_done
        cmp     al, '\'
        jne     .wb_store_ch
        mov     al, '/'
.wb_store_ch:
        mov     [rcx], al
        inc     rcx
        inc     rdi
        jmp     .wb_copy_path
.wb_path_done:
        mov     byte [rcx], 0
        inc     qword [.count]
        jmp     .wb_next

.wb_rel_adv:
        mov     rbx, rdi
        jmp     .wb_rel_loop

.wb_next:
        mov     rsi, [.tagEnd]
        jmp     .wb_loop

.wb_done:
        mov     rax, [.count]
        ret
endp


; Parse <fills> from styles.xml -> dword array (bit31=has_bk, low 24=BGR COLORREF).
proc FasmXlsxParseFills uses rbx rsi rdi r12 r13 r14, pXml, xmlLen, pFills, maxFills
        local   .end:QWORD
        local   .fEnd:QWORD
        local   .count:QWORD
        local   .sFills:QWORD
        local   .sFill:QWORD
        local   .sEndFills:QWORD
        local   .sEndFill:QWORD
        local   .sFg:QWORD
        local   .sRgb:DWORD
        local   .rgbBuf:rb 24
        mov     [pXml], rcx
        mov     [xmlLen], rdx
        mov     [pFills], r8
        mov     [maxFills], r9
        mov     qword [.count], 0
        test    rcx, rcx
        jz      .pf_done
        lea     rax, [rcx + rdx]
        mov     [.end], rax

        mov     dword [.sFills], '<fil'
        mov     word  [.sFills + 4], 'ls'
        mov     dword [.sFill], '<fil'
        mov     byte  [.sFill + 4], 'l'
        mov     rax, '</fills>'
        mov     [.sEndFills], rax
        mov     dword [.sEndFill], '</fi'
        mov     dword [.sEndFill + 3], 'ill>'
        mov     rax, '<fgColor'
        mov     [.sFg], rax
        mov     dword [.sRgb], 'rgb'

        lea     r8, [.sFills]
        fastcall _XlsxFindSub, rcx, rdx, r8, 6
        test    rax, rax
        jz      .pf_done
        mov     rsi, rax
        add     rsi, 6
        mov     rdx, [.end]
        sub     rdx, rsi
        lea     r8, [.sEndFills]
        fastcall _XlsxFindSub, rsi, rdx, r8, 8
        test    rax, rax
        jz      .pf_loop
        mov     [.end], rax

.pf_loop:
        mov     rax, [.count]
        cmp     rax, [maxFills]
        jae     .pf_done
        mov     rdx, [.end]
        sub     rdx, rsi
        cmp     rdx, 5
        jb      .pf_done
        lea     r8, [.sFill]
        fastcall _XlsxFindSub, rsi, rdx, r8, 5
        test    rax, rax
        jz      .pf_done
        mov     rsi, rax
        ; Find </fill>
        mov     rdx, [.end]
        sub     rdx, rsi
        lea     r8, [.sEndFill]
        fastcall _XlsxFindSub, rsi, rdx, r8, 7
        test    rax, rax
        jz      .pf_done
        mov     [.fEnd], rax

        mov     r10, [pFills]
        mov     r11, [.count]
        mov     dword [r10 + r11*4], 0

        ; Look for <fgColor ... rgb="..."> inside [rsi, .fEnd)
        mov     rdx, rax
        sub     rdx, rsi
        lea     r8, [.sFg]
        fastcall _XlsxFindSub, rsi, rdx, r8, 8
        test    rax, rax
        jz      .pf_next
        mov     rbx, rax
        mov     rdx, [.fEnd]
        sub     rdx, rbx
        lea     r8, [.sRgb]
        lea     r10, [.rgbBuf]
        fastcall FasmXmlGetAttr, rbx, rdx, r8, 3, r10, 24
        cmp     rax, 6
        jl      .pf_next
        lea     rcx, [.rgbBuf]
        fastcall _XlsxParseHexColor, rcx, rax
        test    eax, eax
        jz      .pf_next
        or      eax, 80000000h
        mov     r10, [pFills]
        mov     r11, [.count]
        mov     dword [r10 + r11*4], eax

.pf_next:
        inc     qword [.count]
        mov     rsi, [.fEnd]
        add     rsi, 7
        jmp     .pf_loop

.pf_done:
        mov     rax, [.count]
        ret
endp


; Parse <fonts> from styles.xml -> dword array (bit31=has_fg, bit30=bold, low 24=BGR COLORREF).
proc FasmXlsxParseFonts uses rbx rsi rdi r12 r13 r14, pXml, xmlLen, pFonts, maxFonts
        local   .end:QWORD
        local   .fEnd:QWORD
        local   .count:QWORD
        local   .sFonts:QWORD
        local   .sFont:QWORD
        local   .sEndFonts:QWORD
        local   .sEndFont:QWORD
        local   .sBold1:DWORD
        local   .sBold2:DWORD
        local   .sColor:QWORD
        local   .sRgb:DWORD
        local   .rgbBuf:rb 24
        mov     [pXml], rcx
        mov     [xmlLen], rdx
        mov     [pFonts], r8
        mov     [maxFonts], r9
        mov     qword [.count], 0
        test    rcx, rcx
        jz      .fn_done
        lea     rax, [rcx + rdx]
        mov     [.end], rax

        mov     dword [.sFonts], '<fon'
        mov     word  [.sFonts + 4], 'ts'
        mov     dword [.sFont], '<fon'
        mov     byte  [.sFont + 4], 't'
        mov     rax, '</fonts>'
        mov     [.sEndFonts], rax
        mov     dword [.sEndFont], '</fo'
        mov     dword [.sEndFont + 3], 'ont>'
        mov     dword [.sBold1], '<b/>'
        mov     dword [.sBold2], '<b '
        mov     dword [.sColor], '<col'
        mov     word  [.sColor + 4], 'or'
        mov     dword [.sRgb], 'rgb'

        lea     r8, [.sFonts]
        fastcall _XlsxFindSub, rcx, rdx, r8, 6
        test    rax, rax
        jz      .fn_done
        mov     rsi, rax
        add     rsi, 6
        mov     rdx, [.end]
        sub     rdx, rsi
        lea     r8, [.sEndFonts]
        fastcall _XlsxFindSub, rsi, rdx, r8, 8
        test    rax, rax
        jz      .fn_loop
        mov     [.end], rax

.fn_loop:
        mov     rax, [.count]
        cmp     rax, [maxFonts]
        jae     .fn_done
        mov     rdx, [.end]
        sub     rdx, rsi
        cmp     rdx, 5
        jb      .fn_done
        lea     r8, [.sFont]
        fastcall _XlsxFindSub, rsi, rdx, r8, 5
        test    rax, rax
        jz      .fn_done
        mov     rsi, rax
        mov     rdx, [.end]
        sub     rdx, rsi
        lea     r8, [.sEndFont]
        fastcall _XlsxFindSub, rsi, rdx, r8, 7
        test    rax, rax
        jz      .fn_done
        mov     [.fEnd], rax

        xor     r12d, r12d              ; flags + color

        ; Bold check (<b/> or <b )
        mov     rdx, rax
        sub     rdx, rsi
        lea     r8, [.sBold1]
        fastcall _XlsxFindSub, rsi, rdx, r8, 4
        test    rax, rax
        jnz     .fn_is_bold
        mov     rdx, [.fEnd]
        sub     rdx, rsi
        lea     r8, [.sBold2]
        fastcall _XlsxFindSub, rsi, rdx, r8, 3
        test    rax, rax
        jz      .fn_chk_color
.fn_is_bold:
        or      r12d, 40000000h

.fn_chk_color:
        mov     rdx, [.fEnd]
        sub     rdx, rsi
        lea     r8, [.sColor]
        fastcall _XlsxFindSub, rsi, rdx, r8, 6
        test    rax, rax
        jz      .fn_store
        mov     rbx, rax
        mov     rdx, [.fEnd]
        sub     rdx, rbx
        lea     r8, [.sRgb]
        lea     r10, [.rgbBuf]
        fastcall FasmXmlGetAttr, rbx, rdx, r8, 3, r10, 24
        cmp     rax, 6
        jl      .fn_store
        lea     rcx, [.rgbBuf]
        fastcall _XlsxParseHexColor, rcx, rax
        test    eax, eax
        jz      .fn_store
        or      r12d, 80000000h
        or      r12d, eax

.fn_store:
        mov     r10, [pFonts]
        mov     r11, [.count]
        mov     dword [r10 + r11*4], r12d
        inc     qword [.count]
        mov     rsi, [.fEnd]
        add     rsi, 7
        jmp     .fn_loop

.fn_done:
        mov     rax, [.count]
        ret
endp


; Parse <cellXfs> from styles.xml -> 8-byte entries:
;   +0 word fillId, +2 word fontId, +4 word numFmtId, +6 byte align (0/1/2/3), +7 byte pad
proc FasmXlsxParseCellXfs uses rbx rsi rdi r12 r13 r14, pXml, xmlLen, pXfs, maxXfs
        local   .end:QWORD
        local   .xfEnd:QWORD
        local   .count:QWORD
        local   .sCellXfs:QWORD
        local   .sEndCellXfs:QWORD
        local   .sXf:DWORD
        local   .sEndXf:QWORD
        local   .sFillId:QWORD
        local   .sFontId:QWORD
        local   .sNumFmtId:QWORD
        local   .sAlign:QWORD
        local   .sHoriz:rb 16
        local   .attrBuf:rb 32
        mov     [pXml], rcx
        mov     [xmlLen], rdx
        mov     [pXfs], r8
        mov     [maxXfs], r9
        mov     qword [.count], 0
        test    rcx, rcx
        jz      .xf_done
        lea     rax, [rcx + rdx]
        mov     [.end], rax

        mov     rax, '<cellXfs'
        mov     [.sCellXfs], rax
        mov     dword [.sEndCellXfs], '</ce'
        mov     dword [.sEndCellXfs + 4], 'llXf'
        mov     dword [.sXf], '<xf '
        mov     dword [.sEndXf], '</xf'
        mov     dword [.sFillId], 'fill'
        mov     word  [.sFillId + 4], 'Id'
        mov     dword [.sFontId], 'font'
        mov     word  [.sFontId + 4], 'Id'
        mov     rax, 'numFmtId'
        mov     [.sNumFmtId], rax
        mov     rax, '<alignme'
        mov     [.sAlign], rax
        mov     rax, 'horizont'
        mov     qword [.sHoriz], rax
        mov     word  [.sHoriz + 8], 'al'

        lea     r8, [.sCellXfs]
        fastcall _XlsxFindSub, rcx, rdx, r8, 8
        test    rax, rax
        jz      .xf_done
        mov     rsi, rax
        add     rsi, 8
        mov     rdx, [.end]
        sub     rdx, rsi
        lea     r8, [.sEndCellXfs]
        fastcall _XlsxFindSub, rsi, rdx, r8, 8
        test    rax, rax
        jz      .xf_loop
        mov     [.end], rax

.xf_loop:
        mov     rax, [.count]
        cmp     rax, [maxXfs]
        jae     .xf_done
        mov     rdx, [.end]
        sub     rdx, rsi
        cmp     rdx, 4
        jb      .xf_done
        lea     r8, [.sXf]
        fastcall _XlsxFindSub, rsi, rdx, r8, 4
        test    rax, rax
        jz      .xf_done
        mov     rsi, rax

        ; Find end of this <xf .../> or <xf ...>...</xf>
        mov     rdi, rsi
.xf_seek_gt:
        cmp     rdi, [.end]
        jae     .xf_done
        cmp     byte [rdi], '>'
        je      .xf_got_gt
        inc     rdi
        jmp     .xf_seek_gt
.xf_got_gt:
        mov     r12, rdi
        sub     r12, rsi
        inc     r12                     ; open tag len
        cmp     byte [rdi - 1], '/'
        je      .xf_self
        mov     rdx, [.end]
        sub     rdx, rdi
        lea     r8, [.sEndXf]
        fastcall _XlsxFindSub, rdi, rdx, r8, 4
        test    rax, rax
        jz      .xf_self
        add     rax, 5
        mov     [.xfEnd], rax
        jmp     .xf_parse
.xf_self:
        lea     rax, [rdi + 1]
        mov     [.xfEnd], rax

.xf_parse:
        mov     r13, [pXfs]
        mov     rax, [.count]
        lea     r13, [r13 + rax*8]
        mov     qword [r13], 0

        lea     r8, [.sFillId]
        lea     r10, [.attrBuf]
        fastcall FasmXmlGetAttr, rsi, r12, r8, 6, r10, 32
        cmp     rax, 0
        jle     .xf_font
        lea     rcx, [.attrBuf]
        fastcall _XlsxParseUint, rcx, rax
        mov     word [r13], ax

.xf_font:
        lea     r8, [.sFontId]
        lea     r10, [.attrBuf]
        fastcall FasmXmlGetAttr, rsi, r12, r8, 6, r10, 32
        cmp     rax, 0
        jle     .xf_nfmt
        lea     rcx, [.attrBuf]
        fastcall _XlsxParseUint, rcx, rax
        mov     word [r13 + 2], ax

.xf_nfmt:
        lea     r8, [.sNumFmtId]
        lea     r10, [.attrBuf]
        fastcall FasmXmlGetAttr, rsi, r12, r8, 8, r10, 32
        cmp     rax, 0
        jle     .xf_align
        lea     rcx, [.attrBuf]
        fastcall _XlsxParseUint, rcx, rax
        mov     word [r13 + 4], ax

.xf_align:
        mov     rdx, [.xfEnd]
        sub     rdx, rsi
        lea     r8, [.sAlign]
        fastcall _XlsxFindSub, rsi, rdx, r8, 8
        test    rax, rax
        jz      .xf_next
        mov     rbx, rax
        mov     rdx, [.xfEnd]
        sub     rdx, rbx
        lea     r8, [.sHoriz]
        lea     r10, [.attrBuf]
        fastcall FasmXmlGetAttr, rbx, rdx, r8, 10, r10, 32
        cmp     rax, 4
        jl      .xf_next
        mov     edx, dword [.attrBuf]
        cmp     edx, 'left'
        je      .xf_al_left
        cmp     edx, 'cent'
        je      .xf_al_center
        cmp     edx, 'righ'
        je      .xf_al_right
        jmp     .xf_next
.xf_al_left:
        mov     byte [r13 + 6], 1
        jmp     .xf_next
.xf_al_center:
        mov     byte [r13 + 6], 2
        jmp     .xf_next
.xf_al_right:
        mov     byte [r13 + 6], 3

.xf_next:
        inc     qword [.count]
        mov     rsi, [.xfEnd]
        jmp     .xf_loop

.xf_done:
        mov     rax, [.count]
        ret
endp


; Parse <cols> widths from worksheet XML -> dword pixel widths indexed by 1-based col.
; Returns RAX = number of column width entries applied.
proc FasmXlsxParseCols uses rbx rsi rdi r12 r13 r14, pXml, xmlLen, pWidthsPx, maxCols
        local   .end:QWORD
        local   .count:QWORD
        local   .sCols:QWORD
        local   .sEndCols:QWORD
        local   .sCol:QWORD
        local   .sMin:DWORD
        local   .sMax:DWORD
        local   .sWidth:QWORD
        local   .buf:rb 32
        mov     [pXml], rcx
        mov     [xmlLen], rdx
        mov     [pWidthsPx], r8
        mov     [maxCols], r9
        mov     qword [.count], 0
        test    rcx, rcx
        jz      .pc_done
        lea     rax, [rcx + rdx]
        mov     [.end], rax

        mov     dword [.sCols], '<col'
        mov     byte  [.sCols + 4], 's'
        mov     dword [.sEndCols], '</co'
        mov     word  [.sEndCols + 4], 'ls'
        mov     dword [.sCol], '<col'
        mov     byte  [.sCol + 4], ' '
        mov     dword [.sMin], 'min'
        mov     dword [.sMax], 'max'
        mov     dword [.sWidth], 'widt'
        mov     byte  [.sWidth + 4], 'h'

        lea     r8, [.sCols]
        fastcall _XlsxFindSub, rcx, rdx, r8, 5
        test    rax, rax
        jz      .pc_done
        mov     rsi, rax
        add     rsi, 5
        mov     rdx, [.end]
        sub     rdx, rsi
        lea     r8, [.sEndCols]
        fastcall _XlsxFindSub, rsi, rdx, r8, 6
        test    rax, rax
        jz      .pc_loop
        mov     [.end], rax

.pc_loop:
        mov     rdx, [.end]
        sub     rdx, rsi
        cmp     rdx, 5
        jb      .pc_done
        lea     r8, [.sCol]
        fastcall _XlsxFindSub, rsi, rdx, r8, 5
        test    rax, rax
        jz      .pc_done
        mov     rsi, rax
        mov     rdi, rsi
.pc_gt:
        cmp     rdi, [.end]
        jae     .pc_done
        cmp     byte [rdi], '>'
        je      .pc_got_gt
        inc     rdi
        jmp     .pc_gt
.pc_got_gt:
        inc     rdi
        mov     r12, rdi
        sub     r12, rsi
        mov     r13, rdi                ; save next

        lea     r8, [.sMin]
        lea     r10, [.buf]
        fastcall FasmXmlGetAttr, rsi, r12, r8, 3, r10, 32
        cmp     rax, 0
        jle     .pc_next
        lea     rcx, [.buf]
        fastcall _XlsxParseUint, rcx, rax
        mov     ebx, eax                ; min_c

        lea     r8, [.sMax]
        lea     r10, [.buf]
        fastcall FasmXmlGetAttr, rsi, r12, r8, 3, r10, 32
        cmp     rax, 0
        jle     .pc_next
        lea     rcx, [.buf]
        fastcall _XlsxParseUint, rcx, rax
        mov     r14d, eax               ; max_c

        lea     r8, [.sWidth]
        lea     r10, [.buf]
        fastcall FasmXmlGetAttr, rsi, r12, r8, 5, r10, 32
        cmp     rax, 0
        jle     .pc_next
        ; Parse integer part of width (and first decimal digit -> w*10)
        lea     rcx, [.buf]
        xor     eax, eax
        xor     edx, edx
.pc_wi:
        movzx   r8d, byte [rcx]
        cmp     r8b, '.'
        je      .pc_wf
        sub     r8d, '0'
        cmp     r8d, 9
        ja      .pc_wdone
        imul    eax, 10
        add     eax, r8d
        inc     rcx
        jmp     .pc_wi
.pc_wf:
        movzx   r8d, byte [rcx + 1]
        sub     r8d, '0'
        cmp     r8d, 9
        ja      .pc_wdone
        mov     edx, r8d
.pc_wdone:
        ; px = (w_int * 95 + w_frac * 9 + 140) / 10  (matches xlsx_native w * 9.5 + 14)
        imul    eax, 95
        imul    edx, 9
        add     eax, edx
        add     eax, 140
        xor     edx, edx
        mov     ecx, 10
        div     ecx
        test    eax, eax
        jz      .pc_next
        cmp     eax, 65
        jae     .pc_chk_hi
        mov     eax, 65
.pc_chk_hi:
        cmp     eax, 500
        jbe     .pc_store
        mov     eax, 500
.pc_store:
        mov     r10, [pWidthsPx]
        mov     r11, [maxCols]
.pc_fill:
        cmp     ebx, r14d
        ja      .pc_next
        cmp     ebx, r11d
        jae     .pc_next
        cmp     ebx, 1
        jb      .pc_fill_inc
        mov     dword [r10 + rbx*4], eax
        inc     qword [.count]
.pc_fill_inc:
        inc     ebx
        jmp     .pc_fill

.pc_next:
        mov     rsi, r13
        jmp     .pc_loop

.pc_done:
        mov     rax, [.count]
        ret
endp


; Parse <mergeCells> from worksheet XML -> 8-byte MergeRange entries:
;   +0 word r1(0-b), +2 word r2(0-b), +4 byte c1(1-b), +5 byte c2(1-b), +6 byte align(2), +7 byte flags(0)
proc FasmXlsxParseMerges uses rbx rsi rdi r12 r13 r14, pXml, xmlLen, pMerges, maxMerges
        local   .end:QWORD
        local   .count:QWORD
        local   .sMC:QWORD
        local   .sRef:DWORD
        local   .refBuf:rb 64
        local   .r1:DWORD
        local   .c1:DWORD
        local   .r2:DWORD
        local   .c2:DWORD
        mov     [pXml], rcx
        mov     [xmlLen], rdx
        mov     [pMerges], r8
        mov     [maxMerges], r9
        mov     qword [.count], 0
        test    rcx, rcx
        jz      .pm_done
        lea     rax, [rcx + rdx]
        mov     [.end], rax

        mov     rax, '<mergeCe'
        mov     [.sMC], rax
        mov     dword [.sRef], 'ref'

.pm_loop:
        mov     rax, [.count]
        cmp     rax, [maxMerges]
        jae     .pm_done
        mov     rdx, [.end]
        sub     rdx, rcx
        cmp     rdx, 11
        jb      .pm_done
        mov     rsi, rcx
        lea     r8, [.sMC]
        fastcall _XlsxFindSub, rsi, rdx, r8, 8
        test    rax, rax
        jz      .pm_done
        mov     rsi, rax
        ; Skip '<mergeCells' (plural)
        lea     rax, [rsi + 11]
        cmp     rax, [.end]
        ja      .pm_done
        cmp     byte [rsi + 10], 's'
        je      .pm_skip_plural
        mov     rdi, rsi
.pm_gt:
        cmp     rdi, [.end]
        jae     .pm_done
        cmp     byte [rdi], '>'
        je      .pm_got_gt
        inc     rdi
        jmp     .pm_gt
.pm_got_gt:
        inc     rdi
        mov     r12, rdi
        sub     r12, rsi
        mov     r13, rdi                ; next scan pos

        lea     r8, [.sRef]
        lea     r10, [.refBuf]
        fastcall FasmXmlGetAttr, rsi, r12, r8, 3, r10, 64
        cmp     rax, 3
        jl      .pm_next
        mov     r14, rax                ; refLen
        ; Find ':'
        lea     rbx, [.refBuf]
        xor     ecx, ecx
.pm_colon:
        cmp     ecx, r14d
        jae     .pm_next
        cmp     byte [rbx + rcx], ':'
        je      .pm_got_colon
        inc     ecx
        jmp     .pm_colon
.pm_got_colon:
        mov     r12d, ecx               ; left len
        lea     r8, [.c1]
        lea     r9, [.r1]
        fastcall FasmXlsxColRowFromRef, rbx, r12, r8, r9
        test    eax, eax
        jnz     .pm_next
        lea     rcx, [rbx + r12 + 1]
        mov     rdx, r14
        sub     rdx, r12
        dec     rdx
        lea     r8, [.c2]
        lea     r9, [.r2]
        fastcall FasmXlsxColRowFromRef, rcx, rdx, r8, r9
        test    eax, eax
        jnz     .pm_next

        mov     r10, [pMerges]
        mov     rax, [.count]
        lea     r10, [r10 + rax*8]
        mov     eax, [.r1]
        mov     word [r10], ax
        mov     eax, [.r2]
        mov     word [r10 + 2], ax
        mov     eax, [.c1]
        inc     eax                     ; 1-based col
        mov     byte [r10 + 4], al
        mov     eax, [.c2]
        inc     eax                     ; 1-based col
        mov     byte [r10 + 5], al
        mov     byte [r10 + 6], 2       ; ALIGN_CENTER default
        mov     byte [r10 + 7], 0
        inc     qword [.count]
        jmp     .pm_next

.pm_skip_plural:
        lea     r13, [rsi + 11]
.pm_next:
        mov     rcx, r13
        jmp     .pm_loop

.pm_done:
        mov     rax, [.count]
        ret
endp


; Parse all cells from worksheet XML and invoke pCallback(pUser, pCellRec) for each cell.
; Returns RAX = number of cells emitted.
proc FasmXlsxParseSheetCells uses rbx rsi rdi r12 r13 r14 r15, pXml, xmlLen, pSsBuf, pSsOffs, ssCount, pCallback, pUser
        local   .end:QWORD
        local   .cellEnd:QWORD
        local   .count:QWORD
        local   .cellRec:rb 32
        local   .sCell:DWORD
        local   .sEndCell:DWORD
        local   .sR:DWORD
        local   .sT:DWORD
        local   .sS:DWORD
        local   .sVOpen:DWORD
        local   .sVClose:DWORD
        local   .sFClose:DWORD
        local   .sTClose:DWORD
        local   .rBuf:rb 32
        local   .tBuf:rb 24
        local   .sBuf:rb 24
        local   .valBuf:rb 1024
        local   .formBuf:rb 512
        local   .row:DWORD
        local   .col:DWORD
        local   .styleIdx:DWORD
        local   .flags:DWORD
        mov     [pXml], rcx
        mov     [xmlLen], rdx
        mov     [pSsBuf], r8
        mov     [pSsOffs], r9
        mov     qword [.count], 0
        test    rcx, rcx
        jz      .sc_done
        lea     rax, [rcx + rdx]
        mov     [.end], rax
        mov     rsi, rcx

        mov     dword [.sCell], '<c '
        mov     dword [.sEndCell], '</c>'
        mov     word  [.sR], 'r'
        mov     word  [.sT], 't'
        mov     word  [.sS], 's'
        mov     dword [.sVOpen], '<v>'
        mov     dword [.sVClose], '</v>'
        mov     dword [.sFClose], '</f>'
        mov     dword [.sTClose], '</t>'

.sc_loop:
        mov     rdx, [.end]
        sub     rdx, rsi
        cmp     rdx, 3
        jb      .sc_done
        lea     r8, [.sCell]
        fastcall _XlsxFindSub, rsi, rdx, r8, 3
        test    rax, rax
        jz      .sc_done
        mov     rsi, rax
        mov     rdi, rsi
.sc_seek_gt:
        cmp     rdi, [.end]
        jae     .sc_done
        cmp     byte [rdi], '>'
        je      .sc_got_gt
        inc     rdi
        jmp     .sc_seek_gt
.sc_got_gt:
        mov     r12, rdi
        sub     r12, rsi
        inc     r12                     ; openTagLen
        cmp     byte [rdi - 1], '/'
        je      .sc_self_close
        mov     rdx, [.end]
        sub     rdx, rdi
        lea     r8, [.sEndCell]
        fastcall _XlsxFindSub, rdi, rdx, r8, 4
        test    rax, rax
        jz      .sc_self_close
        mov     r13, rax                ; </c> start
        add     rax, 4
        mov     [.cellEnd], rax
        jmp     .sc_parse_attrs
.sc_self_close:
        lea     r13, [rdi + 1]
        mov     [.cellEnd], r13

.sc_parse_attrs:
        lea     r8, [.sR]
        lea     r10, [.rBuf]
        mov     byte [r10], 0
        fastcall FasmXmlGetAttr, rsi, r12, r8, 1, r10, 32
        cmp     rax, 2
        jl      .sc_next
        lea     rcx, [.rBuf]
        lea     r8, [.col]
        lea     r9, [.row]
        fastcall FasmXlsxColRowFromRef, rcx, rax, r8, r9
        test    eax, eax
        jnz     .sc_next

        mov     dword [.styleIdx], 0
        lea     r8, [.sS]
        lea     r10, [.sBuf]
        mov     byte [r10], 0
        fastcall FasmXmlGetAttr, rsi, r12, r8, 1, r10, 24
        cmp     rax, 0
        jle     .sc_get_t
        lea     rcx, [.sBuf]
        fastcall _XlsxParseUint, rcx, rax
        mov     [.styleIdx], eax

.sc_get_t:
        lea     r8, [.sT]
        lea     r10, [.tBuf]
        mov     byte [r10], 0
        fastcall FasmXmlGetAttr, rsi, r12, r8, 1, r10, 24

        mov     byte [.valBuf], 0
        mov     byte [.formBuf], 0
        mov     dword [.flags], 0

        ; Check if t == "s" (shared string)
        cmp     byte [.tBuf], 's'
        jne     .sc_chk_inline
        cmp     byte [.tBuf + 1], 0
        jne     .sc_chk_inline
        or      dword [.flags], 4       ; is_string
        ; Find <v>...</v>
        mov     rdx, r13
        sub     rdx, rsi
        lea     r8, [.sVOpen]
        fastcall _XlsxFindSub, rsi, rdx, r8, 3
        test    rax, rax
        jz      .sc_emit
        lea     r14, [rax + 3]
        mov     rdx, r13
        sub     rdx, r14
        lea     r8, [.sVClose]
        fastcall _XlsxFindSub, r14, rdx, r8, 4
        test    rax, rax
        jz      .sc_emit
        sub     rax, r14
        fastcall _XlsxParseUint, r14, rax
        cmp     rax, [ssCount]
        jae     .sc_emit
        mov     r10, [pSsOffs]
        mov     edx, dword [r10 + rax*4]
        add     rdx, [pSsBuf]
        lea     rdi, [.valBuf]
        xor     ecx, ecx
.sc_ss_cp:
        cmp     ecx, 1023
        jae     .sc_ss_cp_done
        mov     al, [rdx + rcx]
        mov     [rdi + rcx], al
        test    al, al
        jz      .sc_ss_cp_done
        inc     ecx
        jmp     .sc_ss_cp
.sc_ss_cp_done:
        mov     byte [rdi + 1023], 0
        or      dword [.flags], 1
        jmp     .sc_emit

.sc_chk_inline:
        cmp     byte [.tBuf], 'i'       ; inlineStr
        jne     .sc_val_or_formula
        or      dword [.flags], 4       ; is_string
        ; Collect all <t> / <t ...>...</t> inside [rsi, r13)
        mov     rbx, rsi
        lea     rdi, [.valBuf]
.sc_in_loop:
        cmp     rbx, r13
        jae     .sc_in_done
        cmp     byte [rbx], '<'
        jne     .sc_in_next
        mov     rax, r13
        sub     rax, rbx
        cmp     rax, 3
        jb      .sc_in_done
        cmp     byte [rbx + 1], 't'
        jne     .sc_in_next
        mov     cl, [rbx + 2]
        cmp     cl, '>'
        je      .sc_in_gt2
        cmp     cl, ' '
        jne     .sc_in_next
        add     rbx, 2
.sc_in_sgt:
        cmp     rbx, r13
        jae     .sc_in_done
        cmp     byte [rbx], '>'
        je      .sc_in_gt
        inc     rbx
        jmp     .sc_in_sgt
.sc_in_gt2:
        add     rbx, 2
.sc_in_gt:
        cmp     byte [rbx - 1], '/'
        je      .sc_in_next
        inc     rbx
        mov     r14, rbx
        mov     rdx, r13
        sub     rdx, r14
        lea     r8, [.sTClose]
        fastcall _XlsxFindSub, r14, rdx, r8, 4
        test    rax, rax
        jz      .sc_in_done
        mov     r15, rax
        mov     rdx, r15
        sub     rdx, r14
        lea     r9, [.valBuf + 1023]
        sub     r9, rdi
        cmp     r9, 1
        jle     .sc_in_done
        fastcall _XlsxCopyDecodeXml, r14, rdx, rdi, r9
        add     rdi, rax
        mov     rbx, r15
        add     rbx, 4
        jmp     .sc_in_loop
.sc_in_next:
        inc     rbx
        jmp     .sc_in_loop
.sc_in_done:
        mov     byte [rdi], 0
        cmp     byte [.valBuf], 0
        je      .sc_emit
        or      dword [.flags], 1
        jmp     .sc_emit

.sc_val_or_formula:
        ; Check <f> or <f ...>...</f>
        mov     rbx, rsi
.sc_f_scan:
        mov     rax, r13
        sub     rax, rbx
        cmp     rax, 3
        jb      .sc_chk_v
        cmp     byte [rbx], '<'
        jne     .sc_f_next
        cmp     byte [rbx + 1], 'f'
        jne     .sc_f_next
        mov     cl, [rbx + 2]
        cmp     cl, '>'
        je      .sc_f_gt2
        cmp     cl, ' '
        jne     .sc_f_next
        add     rbx, 2
.sc_f_sgt:
        cmp     rbx, r13
        jae     .sc_chk_v
        cmp     byte [rbx], '>'
        je      .sc_f_gt
        inc     rbx
        jmp     .sc_f_sgt
.sc_f_gt2:
        add     rbx, 2
.sc_f_gt:
        cmp     byte [rbx - 1], '/'
        je      .sc_chk_v               ; self-closing <f .../>
        inc     rbx
        mov     r14, rbx
        mov     rdx, r13
        sub     rdx, r14
        lea     r8, [.sFClose]
        fastcall _XlsxFindSub, r14, rdx, r8, 4
        test    rax, rax
        jz      .sc_chk_v
        mov     rdx, rax
        sub     rdx, r14
        lea     r8, [.formBuf]
        fastcall _XlsxCopyDecodeXml, r14, rdx, r8, 512
        test    rax, rax
        jz      .sc_chk_v
        or      dword [.flags], 2       ; has_formula
        jmp     .sc_chk_v
.sc_f_next:
        inc     rbx
        jmp     .sc_f_scan

.sc_chk_v:
        mov     rdx, r13
        sub     rdx, rsi
        lea     r8, [.sVOpen]
        fastcall _XlsxFindSub, rsi, rdx, r8, 3
        test    rax, rax
        jz      .sc_emit
        lea     r14, [rax + 3]
        mov     rdx, r13
        sub     rdx, r14
        lea     r8, [.sVClose]
        fastcall _XlsxFindSub, r14, rdx, r8, 4
        test    rax, rax
        jz      .sc_emit
        mov     rdx, rax
        sub     rdx, r14
        lea     r8, [.valBuf]
        fastcall _XlsxCopyDecodeXml, r14, rdx, r8, 1024
        test    rax, rax
        jz      .sc_emit
        or      dword [.flags], 1       ; has_val

.sc_emit:
        ; Build CellRec and call pCallback(pUser, &cellRec)
        mov     eax, [.row]
        mov     dword [.cellRec], eax
        mov     eax, [.col]
        mov     dword [.cellRec + 4], eax
        mov     eax, [.styleIdx]
        mov     dword [.cellRec + 8], eax
        mov     eax, [.flags]
        mov     dword [.cellRec + 12], eax
        lea     rax, [.valBuf]
        mov     qword [.cellRec + 16], rax
        lea     rax, [.formBuf]
        mov     qword [.cellRec + 24], rax

        mov     rcx, [pUser]
        lea     rdx, [.cellRec]
        call    qword [pCallback]
        inc     qword [.count]

.sc_next:
        mov     rsi, [.cellEnd]
        jmp     .sc_loop

.sc_done:
        mov     rax, [.count]
        ret
endp
