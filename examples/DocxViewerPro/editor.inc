; ============================================================================
; Word Viewer Pro — RichEdit A4 Document Canvas & Typography Engine
; ============================================================================

; =============================================================================
; BuildDocumentEditor
; Loads Msftedit.dll / Riched20.dll and creates the RichEdit document canvas
; inside the centered A4 page sheet, plus the 5-part bottom StatusBar.
; =============================================================================
BuildDocumentEditor:
    push rbp
    mov rbp, rsp
    sub rsp, 70h
    mov [rbp-08h], rbx

    ; 1. Load RichEdit library (Msftedit.dll -> RICHEDIT50W, fallback Riched20.dll)
    lea rcx, [msftedit_dll]
    call [LoadLibraryA]
    test rax, rax
    jnz .create_re50

    lea rcx, [richedit20_dll]
    call [LoadLibraryA]
    test rax, rax
    jnz .create_re20
    jmp .create_edit_fallback

.create_re50:
    xor ecx, ecx            ; Flat clean borderless inside A4 paper card
    lea rdx, [richedit50_class_w]
    xor r8, r8
    mov r9d, WS_CHILD or WS_VISIBLE or ES_MULTILINE or ES_AUTOVSCROLL or ES_WANTRETURN or ES_NOHIDESEL or WS_CLIPSIBLINGS
    mov dword [rsp+20h], 256
    mov dword [rsp+28h], 180
    mov dword [rsp+30h], 708
    mov dword [rsp+38h], 560
    mov rax, [hWnd]
    mov qword [rsp+40h], rax
    mov qword [rsp+48h], ID_EDITOR
    mov rax, [hInst]
    mov qword [rsp+50h], rax
    mov qword [rsp+58h], 0
    call [CreateWindowExW]
    mov [hEditor], rax
    jmp .editor_created

.create_re20:
    lea rdx, [richedit20_class]
    jmp .do_create_editor

.create_edit_fallback:
    lea rdx, [edit_class]

.do_create_editor:
    xor ecx, ecx            ; Flat clean borderless inside A4 paper card
    xor r8, r8
    mov r9d, WS_CHILD or WS_VISIBLE or ES_MULTILINE or ES_AUTOVSCROLL or ES_WANTRETURN or ES_NOHIDESEL or WS_CLIPSIBLINGS
    mov dword [rsp+20h], 256
    mov dword [rsp+28h], 180
    mov dword [rsp+30h], 708
    mov dword [rsp+38h], 560
    mov rax, [hWnd]
    mov qword [rsp+40h], rax
    mov qword [rsp+48h], ID_EDITOR
    mov rax, [hInst]
    mov qword [rsp+50h], rax
    mov qword [rsp+58h], 0
    call [CreateWindowExA]
    mov [hEditor], rax

.editor_created:

    ; Set default document font (Calibri 11pt)
    mov rcx, [hEditor]
    mov edx, WM_SETFONT
    mov r8, [hFontDocDefault]
    mov r9d, 1
    call [SendMessageA]

    ; Set pure white paper background (#FFFFFF)
    mov rcx, [hEditor]
    mov edx, EM_SETBKGNDCOLOR
    xor r8d, r8d
    mov r9d, 00FFFFFFh
    call [SendMessageA]

    ; Enable ENM_CHANGE and ENM_SELCHANGE notifications so status bar updates live
    mov rcx, [hEditor]
    mov edx, EM_SETEVENTMASK
    xor r8d, r8d
    mov r9d, ENM_CHANGE or ENM_SELCHANGE
    call [SendMessageA]

    ; Subclass hEditor to handle double-clicks on equations
    mov rcx, [hEditor]
    mov edx, GWLP_WNDPROC
    lea r8, [EditorSubclassProc]
    call [SetWindowLongPtrW]
    mov [wpOrigEditorProc], rax

    ; 2. Create 5-Part Bottom StatusBar
    xor ecx, ecx
    lea rdx, [statusbar_class]
    xor r8, r8
    mov r9d, WS_CHILD or WS_VISIBLE or WS_CLIPSIBLINGS
    mov dword [rsp+20h], 0
    mov dword [rsp+28h], 0
    mov dword [rsp+30h], 0
    mov dword [rsp+38h], 0
    mov rax, [hWnd]
    mov qword [rsp+40h], rax
    mov qword [rsp+48h], ID_STATUSBAR
    mov rax, [hInst]
    mov qword [rsp+50h], rax
    mov qword [rsp+58h], 0
    call [CreateWindowExA]
    mov [hStatusBar], rax

    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    mov rcx, [hStatusBar]
    mov edx, SB_SETPARTS
    mov r8d, 5
    lea r9, [sb_parts]
    call [SendMessageA]

    mov rcx, [hStatusBar]
    mov edx, SB_SETTEXTA
    xor r8d, r8d
    lea r9, [sb_ready_txt]
    call [SendMessageA]

    ; 3. Create Desk Vertical ScrollBar at the far right edge of the window
    xor ecx, ecx
    lea rdx, [scrollbar_class]
    xor r8, r8
    mov r9d, WS_CHILD or WS_VISIBLE or SBS_VERT or WS_CLIPSIBLINGS
    mov dword [rsp+20h], 1260
    mov dword [rsp+28h], 146
    mov dword [rsp+30h], 17
    mov dword [rsp+38h], 600
    mov rax, [hWnd]
    mov qword [rsp+40h], rax
    mov qword [rsp+48h], ID_VSCROLLBAR
    mov rax, [hInst]
    mov qword [rsp+50h], rax
    mov qword [rsp+58h], 0
    call [CreateWindowExA]
    mov [hVScrollBar], rax

    ; Load initial Executive Demo Document
    call LoadDemoDocument
    call UpdateVScrollPos

    mov rbx, [rbp-08h]
    leave
    ret


; =============================================================================
; EditorToggleCharEffect
; Toggles a character format flag (CFM_BOLD, CFM_ITALIC, CFM_UNDERLINE, CFM_STRIKEOUT).
; Input:
;   ECX = dwMask (e.g. CFM_BOLD)
;   EDX = dwEffect (e.g. CFE_BOLD)
; =============================================================================
EditorToggleCharEffect:
    push rbp
    mov rbp, rsp
    sub rsp, 40h
    mov [rbp-08h], rbx
    mov [rbp-10h], r12
    mov [rbp-18h], r13

    mov r12d, ecx           ; dwMask
    mov r13d, edx           ; dwEffect

    ; Zero charfmt (116 bytes)
    lea rdi, [charfmt]
    xor eax, eax
    mov ecx, 116
    rep stosb

    mov dword [charfmt], 116 ; cbSize = sizeof(CHARFORMAT2A)
    mov dword [charfmt+4], r12d

    ; Query current selection format
    mov rcx, [hEditor]
    mov edx, EM_GETCHARFORMAT
    mov r8d, SCF_SELECTION
    lea r9, [charfmt]
    call [SendMessageA]

    ; Toggle effect bit in dwEffects ([charfmt+8])
    mov eax, dword [charfmt+8]
    xor eax, r13d
    mov dword [charfmt+8], eax
    mov dword [charfmt+4], r12d

    ; Apply back to selection
    mov rcx, [hEditor]
    mov edx, EM_SETCHARFORMAT
    mov r8d, SCF_SELECTION
    lea r9, [charfmt]
    call [SendMessageA]

    mov rcx, [hEditor]
    call [SetFocus]

    mov rbx, [rbp-08h]
    mov r12, [rbp-10h]
    mov r13, [rbp-18h]
    leave
    ret


; =============================================================================
; EditorSetFontFamily
; Sets the font face name on the current selection (or entire document if none).
; Input: RCX = pointer to null-terminated font name (e.g. "Calibri")
; =============================================================================
EditorSetFontFamily:
    push rbp
    mov rbp, rsp
    sub rsp, 40h
    mov [rbp-08h], rsi
    mov [rbp-10h], rdi

    mov rsi, rcx

    lea rdi, [charfmt]
    xor eax, eax
    mov ecx, 116
    rep stosb

    mov dword [charfmt], 116
    mov dword [charfmt+4], CFM_FACE

    ; Copy face name into szFaceName at offset +26 (up to 31 chars)
    lea rdi, [charfmt+26]
    mov ecx, 31
.copy_face:
    lodsb
    stosb
    test al, al
    jz .face_copied
    dec ecx
    jnz .copy_face
    mov byte [rdi], 0
.face_copied:

    mov rcx, [hEditor]
    mov edx, EM_SETCHARFORMAT
    mov r8d, SCF_SELECTION
    lea r9, [charfmt]
    call [SendMessageA]

    mov rcx, [hEditor]
    call [SetFocus]

    mov rsi, [rbp-08h]
    mov rdi, [rbp-10h]
    leave
    ret


; =============================================================================
; EditorSetFontSizePt
; Sets the font size in points on the current selection.
; Input: ECX = font size in points (e.g. 11 -> yHeight = 11 * 20 = 220 twips)
; =============================================================================
EditorSetFontSizePt:
    push rbp
    mov rbp, rsp
    sub rsp, 40h
    mov [rbp-08h], rdi

    cmp ecx, 6
    jge @f
    mov ecx, 6
@@:
    cmp ecx, 72
    jle @f
    mov ecx, 72
@@:
    mov [cur_font_size_pt], ecx
    imul ecx, 20            ; points -> twips
    mov edx, ecx

    lea rdi, [charfmt]
    xor eax, eax
    mov ecx, 116
    rep stosb

    mov dword [charfmt], 116
    mov dword [charfmt+4], CFM_SIZE
    mov dword [charfmt+12], edx ; yHeight in twips

    mov rcx, [hEditor]
    mov edx, EM_SETCHARFORMAT
    mov r8d, SCF_SELECTION
    lea r9, [charfmt]
    call [SendMessageA]

    mov rcx, [hEditor]
    call [SetFocus]

    mov rdi, [rbp-08h]
    leave
    ret


; =============================================================================
; EditorClearFormatting
; Resets selection formatting to Normal (Calibri 11pt, dark slate #0F172A, no effects)
; =============================================================================
EditorClearFormatting:
    push rbp
    mov rbp, rsp
    sub rsp, 40h
    mov [rbp-08h], rsi
    mov [rbp-10h], rdi

    lea rdi, [charfmt]
    xor eax, eax
    mov ecx, 116
    rep stosb

    mov dword [charfmt], 116
    mov dword [charfmt+4], CFM_BOLD or CFM_ITALIC or CFM_UNDERLINE or CFM_STRIKEOUT or CFM_SIZE or CFM_COLOR or CFM_BACKCOLOR or CFM_FACE
    mov dword [charfmt+8], 0            ; clear bold/italic/underline/strike
    mov dword [charfmt+12], 11 * 20     ; 11pt in twips
    mov dword [charfmt+20], 002A170Fh   ; #0F172A text color
    mov dword [charfmt+64], 00FFFFFFh   ; #FFFFFF back color (offset +64 for ANSI)
    mov dword [charfmt+96], 00FFFFFFh   ; #FFFFFF back color (offset +96 for CHARFORMAT2W)

    lea rsi, [font_doc_name]
    lea rdi, [charfmt+26]
.copy_def_fnt:
    lodsb
    stosb
    test al, al
    jnz .copy_def_fnt

    mov rcx, [hEditor]
    mov edx, EM_SETCHARFORMAT
    mov r8d, SCF_SELECTION
    lea r9, [charfmt]
    call [SendMessageA]

    mov rcx, [hEditor]
    call [SetFocus]

    mov rsi, [rbp-08h]
    mov rdi, [rbp-10h]
    leave
    ret


; =============================================================================
; EditorFormatPainter & EditorApplyPainterSelection
; Implements Word 365 Format Painter (ID_BTN_PAINTER):
; - 1st click: copies CHARFORMAT2A + PARAFORMAT2 from current selection/caret,
;   highlights the Format button, and arms painter_active = 1.
; - Next mouse selection (WM_LBUTTONUP / double-click) or 2nd click on Format:
;   applies copied formatting to the new selection and disarms painter_active = 0.
; =============================================================================
EditorFormatPainter:
    push rbp
    mov rbp, rsp
    sub rsp, 40h
    mov [rbp-08h], rdi

    cmp dword [painter_active], 0
    jne .painter_second_click

    ; 1. Copy character format from current selection / caret into charfmt_painter
    lea rdi, [charfmt_painter]
    xor eax, eax
    mov ecx, 116
    rep stosb

    mov dword [charfmt_painter], 116
    mov dword [charfmt_painter+4], CFM_BOLD or CFM_ITALIC or CFM_UNDERLINE or CFM_STRIKEOUT or CFM_SIZE or CFM_COLOR or CFM_BACKCOLOR or CFM_FACE

    mov rcx, [hEditor]
    mov edx, EM_GETCHARFORMAT
    mov r8d, SCF_SELECTION
    lea r9, [charfmt_painter]
    call [SendMessageA]

    mov dword [charfmt_painter], 116
    mov dword [charfmt_painter+4], CFM_BOLD or CFM_ITALIC or CFM_UNDERLINE or CFM_STRIKEOUT or CFM_SIZE or CFM_COLOR or CFM_BACKCOLOR or CFM_FACE

    ; 2. Copy paragraph alignment into paraFmt_painter
    lea rdi, [paraFmt_painter]
    xor eax, eax
    mov ecx, 188
    rep stosb

    mov dword [paraFmt_painter], 188
    mov dword [paraFmt_painter+4], PFM_ALIGNMENT

    mov rcx, [hEditor]
    mov edx, EM_GETPARAFORMAT
    xor r8d, r8d
    lea r9, [paraFmt_painter]
    call [SendMessageA]

    ; 3. Arm painter_active = 1 and redraw ID_BTN_PAINTER button
    mov dword [painter_active], 1

    mov rcx, [hWnd]
    mov edx, ID_BTN_PAINTER
    call [GetDlgItem]
    test rax, rax
    jz @f
    mov rcx, rax
    xor edx, edx
    mov r8d, 1
    call [InvalidateRect]
@@:
    lea rcx, [msg_painter_copied]
    call ShowInfoStatus

    mov rcx, [hEditor]
    call [SetFocus]
    jmp .painter_done

.painter_second_click:
    ; Check if user selected target text and clicked Format again
    mov rcx, [hEditor]
    mov edx, EM_EXGETSEL
    xor r8d, r8d
    lea r9, [chrg]
    call [SendMessageA]

    mov eax, [chrg]
    cmp eax, [chrg+4]
    je .painter_cancel_only

    call EditorApplyPainterSelection
    jmp .painter_done

.painter_cancel_only:
    mov dword [painter_active], 0
    mov rcx, [hWnd]
    mov edx, ID_BTN_PAINTER
    call [GetDlgItem]
    test rax, rax
    jz @f
    mov rcx, rax
    xor edx, edx
    mov r8d, 1
    call [InvalidateRect]
@@:
    lea rcx, [msg_painter_cancel]
    call ShowInfoStatus
    mov rcx, [hEditor]
    call [SetFocus]

.painter_done:
    mov rdi, [rbp-08h]
    leave
    ret


EditorApplyPainterSelection:
    push rbp
    mov rbp, rsp
    sub rsp, 30h

    mov dword [charfmt_painter], 116
    mov dword [charfmt_painter+4], CFM_BOLD or CFM_ITALIC or CFM_UNDERLINE or CFM_STRIKEOUT or CFM_SIZE or CFM_COLOR or CFM_BACKCOLOR or CFM_FACE

    mov rcx, [hEditor]
    mov edx, EM_SETCHARFORMAT
    mov r8d, SCF_SELECTION
    lea r9, [charfmt_painter]
    call [SendMessageA]

    mov dword [paraFmt_painter], 188
    mov dword [paraFmt_painter+4], PFM_ALIGNMENT

    mov rcx, [hEditor]
    mov edx, EM_SETPARAFORMAT
    xor r8d, r8d
    lea r9, [paraFmt_painter]
    call [SendMessageA]

    mov dword [painter_active], 0

    mov rcx, [hWnd]
    mov edx, ID_BTN_PAINTER
    call [GetDlgItem]
    test rax, rax
    jz @f
    mov rcx, rax
    xor edx, edx
    mov r8d, 1
    call [InvalidateRect]
@@:
    lea rcx, [msg_painter_applied]
    call ShowInfoStatus

    mov rcx, [hEditor]
    call [SetFocus]

    leave
    ret


; =============================================================================
; EditorApplyStylePreset
; Applies a Word 365 Style Gallery preset to the current selection.
; Input: ECX = style ID (ID_BTN_STYLE_NORM, ID_BTN_STYLE_NOSP, ID_BTN_STYLE_H1..H3)
; =============================================================================
EditorApplyStylePreset:
    push rbp
    mov rbp, rsp
    sub rsp, 40h
    mov [rbp-08h], rbx
    mov [rbp-10h], rsi
    mov [rbp-18h], rdi

    mov ebx, ecx

    lea rdi, [charfmt]
    xor eax, eax
    mov ecx, 116
    rep stosb

    mov dword [charfmt], 116
    mov dword [charfmt+4], CFM_BOLD or CFM_ITALIC or CFM_UNDERLINE or CFM_STRIKEOUT or CFM_SIZE or CFM_COLOR or CFM_FACE

    lea rsi, [font_ui_name]
    lea rdi, [charfmt+26]
.copy_st_fnt:
    lodsb
    stosb
    test al, al
    jnz .copy_st_fnt

    cmp ebx, ID_BTN_STYLE_H1
    je .style_h1
    cmp ebx, ID_BTN_STYLE_H2
    je .style_h2
    cmp ebx, ID_BTN_STYLE_H3
    je .style_h3
    cmp ebx, ID_BTN_STYLE_NOSP
    je .style_nosp

    ; Normal Style: 11pt, #0F172A
    mov dword [charfmt+8], 0
    mov dword [charfmt+12], 11 * 20
    mov dword [charfmt+20], 002A170Fh
    jmp .apply_style_cf

.style_nosp:
    mov dword [charfmt+8], 0
    mov dword [charfmt+12], 10 * 20
    mov dword [charfmt+20], 002A170Fh
    jmp .apply_style_cf

.style_h1:
    ; Heading 1: 18pt Bold, Word Navy #185ABD (BGR 0x00BD5A18)
    mov dword [charfmt+8], CFE_BOLD
    mov dword [charfmt+12], 18 * 20
    mov dword [charfmt+20], 00BD5A18h
    jmp .apply_style_cf

.style_h2:
    ; Heading 2: 14pt Bold, Word Blue #0284C7 (BGR 0x00C78402)
    mov dword [charfmt+8], CFE_BOLD
    mov dword [charfmt+12], 14 * 20
    mov dword [charfmt+20], 00C78402h
    jmp .apply_style_cf

.style_h3:
    ; Heading 3: 12pt Bold Italic, Slate #334155 (BGR 0x00554133)
    mov dword [charfmt+8], CFE_BOLD or CFE_ITALIC
    mov dword [charfmt+12], 12 * 20
    mov dword [charfmt+20], 00554133h

.apply_style_cf:
    mov rcx, [hEditor]
    mov edx, EM_SETCHARFORMAT
    mov r8d, SCF_SELECTION
    lea r9, [charfmt]
    call [SendMessageA]

    mov rcx, [hEditor]
    call [SetFocus]

    mov rbx, [rbp-08h]
    mov rsi, [rbp-10h]
    mov rdi, [rbp-18h]
    leave
    ret


; =============================================================================
; EditorChooseFontColor
; Opens native Win32 ChooseColorA dialog and sets selection text color.
; =============================================================================
EditorChooseFontColor:
    push rbp
    mov rbp, rsp
    sub rsp, 40h
    mov [rbp-08h], rdi

    lea rdi, [choose_clr]
    xor eax, eax
    mov ecx, 72
    rep stosb

    mov dword [choose_clr], 72          ; lStructSize = 72 on x64
    mov rax, [hWnd]
    mov qword [choose_clr+8], rax       ; hwndOwner
    mov dword [choose_clr+24], 00BD5A18h ; rgbResult default (#185ABD)
    lea rax, [custom_colors]
    mov qword [choose_clr+32], rax      ; lpCustColors
    mov dword [choose_clr+40], 00000103h ; CC_RGBINIT | CC_FULLOPEN | CC_ANYCOLOR

    lea rcx, [choose_clr]
    call [ChooseColorA]
    test eax, eax
    jz .fcol_cancel

    mov edx, dword [choose_clr+24]      ; chosen COLORREF

    lea rdi, [charfmt]
    xor eax, eax
    mov ecx, 116
    rep stosb

    mov dword [charfmt], 116
    mov dword [charfmt+4], CFM_COLOR
    mov dword [charfmt+8], 0            ; clear CFE_AUTOCOLOR
    mov dword [charfmt+20], edx         ; crTextColor

    mov rcx, [hEditor]
    mov edx, EM_SETCHARFORMAT
    mov r8d, SCF_SELECTION
    lea r9, [charfmt]
    call [SendMessageA]

.fcol_cancel:
    mov rcx, [hEditor]
    call [SetFocus]

    mov rdi, [rbp-08h]
    leave
    ret


; =============================================================================
; EditorCycleHighlight
; Cycles selection background highlight color (Yellow -> Cyan -> Green -> Pink -> Clear).
; =============================================================================
EditorCycleHighlight:
    push rbp
    mov rbp, rsp
    sub rsp, 40h
    mov [rbp-08h], rdi

    mov eax, [highlight_idx]
    lea rdx, [highlight_colors]
    mov edx, [rdx + rax*4]

    inc eax
    cmp eax, 5
    jl @f
    xor eax, eax
@@:
    mov [highlight_idx], eax

    lea rdi, [charfmt]
    xor eax, eax
    mov ecx, 116
    rep stosb

    mov dword [charfmt], 116
    mov dword [charfmt+4], CFM_BACKCOLOR
    cmp edx, 00FFFFFFh
    jne .set_hl_color
    mov dword [charfmt+8], CFE_AUTOBACKCOLOR
    mov dword [charfmt+64], 00FFFFFFh
    mov dword [charfmt+96], 00FFFFFFh
    jmp .apply_hl
.set_hl_color:
    mov dword [charfmt+8], 0            ; clear CFE_AUTOBACKCOLOR
    mov dword [charfmt+64], edx         ; offset +64 (ANSI fallback)
    mov dword [charfmt+96], edx         ; offset +96 (Unicode CHARFORMAT2W crBackColor)
.apply_hl:
    mov rcx, [hEditor]
    mov edx, EM_SETCHARFORMAT
    mov r8d, SCF_SELECTION
    lea r9, [charfmt]
    call [SendMessageA]

    mov rcx, [hEditor]
    call [SetFocus]

    mov rdi, [rbp-08h]
    leave
    ret


; =============================================================================
; EditorChooseHighlightColor
; Opens native Win32 ChooseColorA dialog and sets selection background color.
; =============================================================================
EditorChooseHighlightColor:
    push rbp
    mov rbp, rsp
    sub rsp, 40h
    mov [rbp-08h], rdi

    lea rdi, [choose_clr]
    xor eax, eax
    mov ecx, 72
    rep stosb

    mov dword [choose_clr], 72          ; lStructSize = 72 on x64
    mov rax, [hWnd]
    mov qword [choose_clr+8], rax       ; hwndOwner
    mov dword [choose_clr+24], 0000FFFFh ; default yellow (#FFFF00)
    lea rax, [custom_colors]
    mov qword [choose_clr+32], rax      ; lpCustColors
    mov dword [choose_clr+40], 00000103h ; CC_RGBINIT | CC_FULLOPEN | CC_ANYCOLOR

    lea rcx, [choose_clr]
    call [ChooseColorA]
    test eax, eax
    jz .hcol_cancel

    mov edx, dword [choose_clr+24]      ; chosen COLORREF

    lea rdi, [charfmt]
    xor eax, eax
    mov ecx, 116
    rep stosb

    mov dword [charfmt], 116
    mov dword [charfmt+4], CFM_BACKCOLOR
    mov dword [charfmt+8], 0            ; clear CFE_AUTOBACKCOLOR
    mov dword [charfmt+64], edx         ; offset +64
    mov dword [charfmt+96], edx         ; offset +96

    mov rcx, [hEditor]
    mov edx, EM_SETCHARFORMAT
    mov r8d, SCF_SELECTION
    lea r9, [charfmt]
    call [SendMessageA]

.hcol_cancel:
    mov rcx, [hEditor]
    call [SetFocus]

    mov rdi, [rbp-08h]
    leave
    ret


; =============================================================================
; EditorSetAlignment
; Sets paragraph alignment (PFA_LEFT, PFA_CENTER, PFA_RIGHT, PFA_JUSTIFY).
; Input: ECX = wAlignment
; =============================================================================
EditorSetAlignment:
    push rbp
    mov rbp, rsp
    sub rsp, 40h
    mov [rbp-08h], rdi

    mov [cur_align_mode], ecx
    mov edx, ecx

    lea rdi, [paraFmt]
    xor eax, eax
    mov ecx, 188
    rep stosb

    mov dword [paraFmt], 188            ; cbSize = sizeof(PARAFORMAT2)
    mov dword [paraFmt+4], PFM_ALIGNMENT
    mov word [paraFmt+24], dx           ; wAlignment at offset +24

    mov rcx, [hEditor]
    mov edx, EM_SETPARAFORMAT
    xor r8d, r8d
    lea r9, [paraFmt]
    call [SendMessageA]

    mov rcx, [hEditor]
    call [SetFocus]

    mov rdi, [rbp-08h]
    leave
    ret


; =============================================================================
; EditorToggleBullets
; Toggles paragraph bullet numbering (PFN_BULLET).
; =============================================================================
EditorToggleBullets:
    push rbp
    mov rbp, rsp
    sub rsp, 40h
    mov [rbp-08h], rdi

    lea rdi, [paraFmt]
    xor eax, eax
    mov ecx, 188
    rep stosb

    mov dword [paraFmt], 188
    mov dword [paraFmt+4], PFM_NUMBERING

    mov rcx, [hEditor]
    mov edx, EM_GETPARAFORMAT
    xor r8d, r8d
    lea r9, [paraFmt]
    call [SendMessageA]

    movzx eax, word [paraFmt+8]         ; wNumbering at offset +8
    test eax, eax
    jnz .clear_bul
    mov word [paraFmt+8], PFN_BULLET
    mov dword [paraFmt+20], 360         ; dxOffset = 360 twips
    mov dword [paraFmt+4], PFM_NUMBERING or PFM_OFFSET
    jmp .apply_bul
.clear_bul:
    mov word [paraFmt+8], 0
    mov dword [paraFmt+4], PFM_NUMBERING
.apply_bul:

    mov rcx, [hEditor]
    mov edx, EM_SETPARAFORMAT
    xor r8d, r8d
    lea r9, [paraFmt]
    call [SendMessageA]

    mov rcx, [hEditor]
    call [SetFocus]

    mov rdi, [rbp-08h]
    leave
    ret


; =============================================================================
; EditorAdjustIndent
; Adjusts paragraph left indent by ECX twips (e.g. +360 or -360).
; =============================================================================
EditorAdjustIndent:
    push rbp
    mov rbp, rsp
    sub rsp, 40h
    mov [rbp-08h], rbx
    mov [rbp-10h], rdi

    mov ebx, ecx            ; delta twips

    lea rdi, [paraFmt]
    xor eax, eax
    mov ecx, 188
    rep stosb

    mov dword [paraFmt], 188
    mov dword [paraFmt+4], PFM_STARTINDENT

    mov rcx, [hEditor]
    mov edx, EM_GETPARAFORMAT
    xor r8d, r8d
    lea r9, [paraFmt]
    call [SendMessageA]

    mov eax, dword [paraFmt+12] ; dxStartIndent
    add eax, ebx
    cmp eax, 0
    jge @f
    xor eax, eax
@@:
    mov dword [paraFmt+12], eax
    mov dword [paraFmt+4], PFM_STARTINDENT

    mov rcx, [hEditor]
    mov edx, EM_SETPARAFORMAT
    xor r8d, r8d
    lea r9, [paraFmt]
    call [SendMessageA]

    mov rcx, [hEditor]
    call [SetFocus]

    mov rbx, [rbp-08h]
    mov rdi, [rbp-10h]
    leave
    ret


; =============================================================================
; EditorSetLineSpacing
; Sets paragraph line spacing on the selection (or current caret paragraph).
; Input: ECX = line spacing mode:
;   0 = 1.0 (Single)             -> bLineSpacingRule = 0, dyLineSpacing = 0
;   1 = 1.15 (Word 365 default)   -> bLineSpacingRule = 5, dyLineSpacing = 23
;   2 = 1.5                      -> bLineSpacingRule = 1, dyLineSpacing = 0
;   3 = 2.0 (Double)             -> bLineSpacingRule = 2, dyLineSpacing = 0
;   4 = 2.5                      -> bLineSpacingRule = 5, dyLineSpacing = 50
;   5 = 3.0                      -> bLineSpacingRule = 5, dyLineSpacing = 60
; =============================================================================
EditorSetLineSpacing:
    push rbp
    mov rbp, rsp
    sub rsp, 40h
    mov [rbp-08h], rbx
    mov [rbp-10h], rdi

    mov [cur_line_spacing_mode], ecx
    mov ebx, ecx

    lea rdi, [paraFmt]
    xor eax, eax
    mov ecx, 188
    rep stosb

    mov dword [paraFmt], 188
    mov dword [paraFmt+4], PFM_LINESPACING

    cmp ebx, 1
    je .lspc_115
    cmp ebx, 2
    je .lspc_15
    cmp ebx, 3
    je .lspc_20
    cmp ebx, 4
    je .lspc_25
    cmp ebx, 5
    je .lspc_30

    ; Default 0: Single (1.0)
    mov byte [paraFmt+170], 0        ; bLineSpacingRule = 0
    mov dword [paraFmt+164], 0       ; dyLineSpacing = 0
    lea rdx, [str_lspc_10]
    jmp .apply_lspc

.lspc_115:
    mov byte [paraFmt+170], 5        ; bLineSpacingRule = 5 (multiple of 20)
    mov dword [paraFmt+164], 23      ; dyLineSpacing = 23 (1.15x)
    lea rdx, [str_lspc_115]
    jmp .apply_lspc

.lspc_15:
    mov byte [paraFmt+170], 1        ; bLineSpacingRule = 1 (1.5x)
    mov dword [paraFmt+164], 0
    lea rdx, [str_lspc_15]
    jmp .apply_lspc

.lspc_20:
    mov byte [paraFmt+170], 2        ; bLineSpacingRule = 2 (2.0x)
    mov dword [paraFmt+164], 0
    lea rdx, [str_lspc_20]
    jmp .apply_lspc

.lspc_25:
    mov byte [paraFmt+170], 5
    mov dword [paraFmt+164], 50      ; dyLineSpacing = 50 (2.5x)
    lea rdx, [str_lspc_25]
    jmp .apply_lspc

.lspc_30:
    mov byte [paraFmt+170], 5
    mov dword [paraFmt+164], 60      ; dyLineSpacing = 60 (3.0x)
    lea rdx, [str_lspc_30]

.apply_lspc:
    mov [rbp-18h], rdx              ; save string ptr
    mov rcx, [hEditor]
    mov edx, EM_SETPARAFORMAT
    xor r8d, r8d
    lea r9, [paraFmt]
    call [SendMessageA]

    mov rcx, [hEditor]
    call [SetFocus]

    ; Update status
    lea rcx, [szTemp]
    lea rdx, [msg_lspc_fmt]
    mov r8, [rbp-18h]
    call [sprintf]
    lea rcx, [szTemp]
    call ShowInfoStatus

    mov rbx, [rbp-08h]
    mov rdi, [rbp-10h]
    leave
    ret


; =============================================================================
; EditorCycleLineSpacing
; Cycles line spacing through Word presets (1.0 -> 1.15 -> 1.5 -> 2.0 -> 2.5 -> 3.0 -> 1.0)
; =============================================================================
EditorCycleLineSpacing:
    push rbp
    mov rbp, rsp
    sub rsp, 20h
    mov eax, [cur_line_spacing_mode]
    inc eax
    cmp eax, 6
    jl @f
    xor eax, eax
@@:
    mov ecx, eax
    call EditorSetLineSpacing
    leave
    ret


; =============================================================================
; EditorAdjustSpaceBefore
; Cycles paragraph Space Before: 0 -> 6 -> 12 -> 18 -> 24 -> 0 pt
; =============================================================================
EditorAdjustSpaceBefore:
    push rbp
    mov rbp, rsp
    sub rsp, 40h
    mov [rbp-08h], rdi

    mov eax, [cur_space_before_pt]
    add eax, 6
    cmp eax, 24
    jle @f
    xor eax, eax
@@:
    mov [cur_space_before_pt], eax
    imul eax, 20                     ; pt -> twips

    lea rdi, [paraFmt]
    xor ecx, ecx
    mov [paraFmt], 188
    mov dword [paraFmt+4], PFM_SPACEBEFORE
    mov dword [paraFmt+156], eax

    mov rcx, [hEditor]
    mov edx, EM_SETPARAFORMAT
    xor r8d, r8d
    lea r9, [paraFmt]
    call [SendMessageA]

    mov rcx, [hEditor]
    call [SetFocus]

    lea rcx, [szTemp]
    lea rdx, [msg_spc_bef_fmt]
    mov r8d, [cur_space_before_pt]
    call [sprintf]
    lea rcx, [szTemp]
    call ShowInfoStatus

    mov rdi, [rbp-08h]
    leave
    ret


; =============================================================================
; EditorAdjustSpaceAfter
; Cycles paragraph Space After: 0 -> 6 -> 8 -> 10 -> 12 -> 18 -> 0 pt
; =============================================================================
EditorAdjustSpaceAfter:
    push rbp
    mov rbp, rsp
    sub rsp, 40h
    mov [rbp-08h], rdi

    mov eax, [cur_space_after_pt]
    cmp eax, 0
    jne .chk_6
    mov eax, 6
    jmp .set_spc_aft
.chk_6:
    cmp eax, 6
    jne .chk_8
    mov eax, 8
    jmp .set_spc_aft
.chk_8:
    cmp eax, 8
    jne .chk_10
    mov eax, 10
    jmp .set_spc_aft
.chk_10:
    cmp eax, 10
    jne .chk_12
    mov eax, 12
    jmp .set_spc_aft
.chk_12:
    cmp eax, 12
    jne .chk_18
    mov eax, 18
    jmp .set_spc_aft
.chk_18:
    xor eax, eax

.set_spc_aft:
    mov [cur_space_after_pt], eax
    imul eax, 20                     ; pt -> twips

    lea rdi, [paraFmt]
    mov dword [paraFmt], 188
    mov dword [paraFmt+4], PFM_SPACEAFTER
    mov dword [paraFmt+160], eax

    mov rcx, [hEditor]
    mov edx, EM_SETPARAFORMAT
    xor r8d, r8d
    lea r9, [paraFmt]
    call [SendMessageA]

    mov rcx, [hEditor]
    call [SetFocus]

    lea rcx, [szTemp]
    lea rdx, [msg_spc_aft_fmt]
    mov r8d, [cur_space_after_pt]
    call [sprintf]
    lea rcx, [szTemp]
    call ShowInfoStatus

    mov rdi, [rbp-08h]
    leave
    ret


; =============================================================================
; EditorToggleSpaceBefore12Pt
; Toggles paragraph Space Before: 0 <-> 12 pt (240 twips) (Ctrl+0 shortcut)
; =============================================================================
EditorToggleSpaceBefore12Pt:
    push rbp
    mov rbp, rsp
    sub rsp, 40h
    mov [rbp-08h], rdi

    mov eax, [cur_space_before_pt]
    test eax, eax
    jnz .clear_spc_bef
    mov eax, 12
    jmp .apply_spc_bef_tog
.clear_spc_bef:
    xor eax, eax
.apply_spc_bef_tog:
    mov [cur_space_before_pt], eax
    imul eax, 20

    lea rdi, [paraFmt]
    mov dword [paraFmt], 188
    mov dword [paraFmt+4], PFM_SPACEBEFORE
    mov dword [paraFmt+156], eax

    mov rcx, [hEditor]
    mov edx, EM_SETPARAFORMAT
    xor r8d, r8d
    lea r9, [paraFmt]
    call [SendMessageA]

    mov rcx, [hEditor]
    call [SetFocus]

    lea rcx, [szTemp]
    lea rdx, [msg_spc_bef_fmt]
    mov r8d, [cur_space_before_pt]
    call [sprintf]
    lea rcx, [szTemp]
    call ShowInfoStatus

    mov rdi, [rbp-08h]
    leave
    ret


; =============================================================================
; EditorToggleNumbering
; Toggles numbered list (1., 2., 3. via PFN_ARABIC) distinct from bullets.
; =============================================================================
EditorToggleNumbering:
    push rbp
    mov rbp, rsp
    sub rsp, 40h
    mov [rbp-08h], rdi

    lea rdi, [paraFmt]
    xor eax, eax
    mov ecx, 188
    rep stosb

    mov dword [paraFmt], 188
    mov dword [paraFmt+4], PFM_NUMBERING

    mov rcx, [hEditor]
    mov edx, EM_GETPARAFORMAT
    xor r8d, r8d
    lea r9, [paraFmt]
    call [SendMessageA]

    movzx eax, word [paraFmt+8]         ; wNumbering
    cmp eax, PFN_ARABIC
    je .clear_num
    mov word [paraFmt+8], PFN_ARABIC
    mov dword [paraFmt+20], 360         ; dxOffset = 360 twips
    mov dword [paraFmt+4], PFM_NUMBERING or PFM_OFFSET
    lea rcx, [msg_num_on]
    jmp .apply_num
.clear_num:
    mov word [paraFmt+8], 0
    mov dword [paraFmt+4], PFM_NUMBERING
    lea rcx, [msg_num_off]
.apply_num:
    mov [rbp-18h], rcx

    mov rcx, [hEditor]
    mov edx, EM_SETPARAFORMAT
    xor r8d, r8d
    lea r9, [paraFmt]
    call [SendMessageA]

    mov rcx, [hEditor]
    call [SetFocus]

    mov rcx, [rbp-18h]
    call ShowInfoStatus

    mov rdi, [rbp-08h]
    leave
    ret


; =============================================================================
; EditorAdjustRightIndent
; Adjusts paragraph right indent by ECX twips.
; =============================================================================
EditorAdjustRightIndent:
    push rbp
    mov rbp, rsp
    sub rsp, 40h
    mov [rbp-08h], rbx
    mov [rbp-10h], rdi

    mov ebx, ecx            ; delta twips

    lea rdi, [paraFmt]
    xor eax, eax
    mov ecx, 188
    rep stosb

    mov dword [paraFmt], 188
    mov dword [paraFmt+4], PFM_RIGHTINDENT

    mov rcx, [hEditor]
    mov edx, EM_GETPARAFORMAT
    xor r8d, r8d
    lea r9, [paraFmt]
    call [SendMessageA]

    mov eax, dword [paraFmt+16] ; dxRightIndent
    add eax, ebx
    cmp eax, 0
    jge @f
    xor eax, eax
@@:
    mov dword [paraFmt+16], eax
    mov dword [paraFmt+4], PFM_RIGHTINDENT

    mov rcx, [hEditor]
    mov edx, EM_SETPARAFORMAT
    xor r8d, r8d
    lea r9, [paraFmt]
    call [SendMessageA]

    mov rcx, [hEditor]
    call [SetFocus]

    mov rbx, [rbp-08h]
    mov rdi, [rbp-10h]
    leave
    ret


; =============================================================================
; EditorApplyParagraphSettings
; Atomically applies paragraph alignment, left/right indent, special indent,
; space before/after, and line spacing.
; Parameters in stack/registers:
;   ECX = wAlignment (PFA_LEFT=1, PFA_RIGHT=2, PFA_CENTER=3, PFA_JUSTIFY=4)
;   EDX = dxStartIndent (left indent in twips)
;   R8D = dxRightIndent (right indent in twips)
;   R9D = dxOffset (special indent in twips: >0 first line, <0 hanging, 0 none)
;   [rbp+30h] = dySpaceBefore (twips)
;   [rbp+38h] = dySpaceAfter (twips)
;   [rbp+40h] = lspcMode (0=1.0, 1=1.15, 2=1.5, 3=2.0, 4=2.5, 5=3.0)
; =============================================================================
EditorApplyParagraphSettings:
    push rbp
    mov rbp, rsp
    sub rsp, 60h
    mov [rbp-08h], rbx
    mov [rbp-10h], rsi
    mov [rbp-18h], rdi

    mov [rbp-20h], ecx      ; wAlignment
    mov [rbp-24h], edx      ; dxStartIndent
    mov [rbp-28h], r8d      ; dxRightIndent
    mov [rbp-2Ch], r9d      ; dxOffset

    lea rdi, [paraFmt]
    xor eax, eax
    mov ecx, 188
    rep stosb

    mov dword [paraFmt], 188
    mov dword [paraFmt+4], PFM_ALIGNMENT or PFM_STARTINDENT or PFM_RIGHTINDENT or PFM_OFFSET or PFM_SPACEBEFORE or PFM_SPACEAFTER or PFM_LINESPACING

    mov eax, [rbp-20h]
    mov word [paraFmt+24], ax    ; wAlignment

    mov eax, [rbp-24h]
    mov dword [paraFmt+12], eax        ; dxStartIndent

    mov eax, [rbp-28h]
    mov dword [paraFmt+16], eax        ; dxRightIndent

    mov eax, [rbp-2Ch]
    mov dword [paraFmt+20], eax        ; dxOffset

    mov eax, [rbp+30h]
    mov dword [paraFmt+156], eax       ; dySpaceBefore

    mov eax, [rbp+38h]
    mov dword [paraFmt+160], eax       ; dySpaceAfter

    ; Line Spacing
    mov eax, [rbp+40h]
    cmp eax, 1
    je .app_lspc_115
    cmp eax, 2
    je .app_lspc_15
    cmp eax, 3
    je .app_lspc_20
    cmp eax, 4
    je .app_lspc_25
    cmp eax, 5
    je .app_lspc_30

    ; 1.0 Single
    mov byte [paraFmt+170], 0
    mov dword [paraFmt+164], 0
    jmp .app_para_send

.app_lspc_115:
    mov byte [paraFmt+170], 5
    mov dword [paraFmt+164], 23
    jmp .app_para_send

.app_lspc_15:
    mov byte [paraFmt+170], 1
    mov dword [paraFmt+164], 0
    jmp .app_para_send

.app_lspc_20:
    mov byte [paraFmt+170], 2
    mov dword [paraFmt+164], 0
    jmp .app_para_send

.app_lspc_25:
    mov byte [paraFmt+170], 5
    mov dword [paraFmt+164], 50
    jmp .app_para_send

.app_lspc_30:
    mov byte [paraFmt+170], 5
    mov dword [paraFmt+164], 60

.app_para_send:
    mov rcx, [hEditor]
    mov edx, EM_SETPARAFORMAT
    xor r8d, r8d
    lea r9, [paraFmt]
    call [SendMessageA]

    mov rcx, [hEditor]
    call [SetFocus]

    lea rcx, [msg_para_applied]
    call ShowInfoStatus

    mov rbx, [rbp-08h]
    mov rsi, [rbp-10h]
    mov rdi, [rbp-18h]
    leave
    ret


; =============================================================================
; RtfStreamInCallback
; RichEdit EM_STREAMIN callback function.
; RCX = dwCookie (pointer to rtfStreamCookie: [pData, cbTotal, cbRead])
; RDX = pbBuff (buffer provided by RichEdit)
; R8D = cb (buffer capacity in bytes)
; R9  = pcb (pointer to LONG for actual bytes written)
; =============================================================================
RtfStreamInCallback:
    push rbp
    mov rbp, rsp
    push rbx
    push rsi
    push rdi

    mov rbx, rcx            ; rbx = cookie
    mov rdi, rdx            ; rdi = pbBuff
    mov esi, r8d            ; esi = max cb

    mov rax, [rbx]          ; pData
    mov r8, [rbx+8]         ; cbTotal
    mov r10, [rbx+16]       ; cbRead

    sub r8, r10             ; remaining
    jle .rtf_stream_eof

    cmp rsi, r8
    jle @f
    mov rsi, r8             ; min(cb, remaining)
@@:
    lea rdx, [rax + r10]
    add [rbx+16], rsi
    mov [r9], esi

    mov rcx, rsi
    mov rsi, rdx
    cld
    rep movsb
    xor eax, eax
    jmp .rtf_stream_ret

.rtf_stream_eof:
    mov dword [r9], 0
    xor eax, eax
.rtf_stream_ret:
    pop rdi
    pop rsi
    pop rbx
    leave
    ret


; =============================================================================
; RtfStreamOutCallback
; RichEdit EM_STREAMOUT callback function for saving RTF files.
; RCX = dwCookie (FILE* stream)
; RDX = pbBuff (bytes to write)
; R8D = cb (number of bytes to write)
; R9  = pcb (pointer to LONG for actual bytes written)
; =============================================================================
RtfStreamOutCallback:
    push rbp
    mov rbp, rsp
    sub rsp, 30h
    mov [rbp-08h], rbx
    mov [rbp-10h], r12

    mov rbx, r9             ; rbx = pcb (LONG*)
    mov r12d, r8d           ; r12d = cb

    mov r9, rcx             ; r9 = FILE* (dwCookie)
    mov rcx, rdx            ; rcx = pbBuff
    mov edx, 1              ; edx = size (1 byte)
    movsxd r8, r12d         ; r8 = count (cb)
    call [fwrite]

    mov [rbx], eax          ; *pcb = bytes written
    xor eax, eax            ; return 0 (continue streaming)

    mov rbx, [rbp-08h]
    mov r12, [rbp-10h]
    leave
    ret


; =============================================================================
; EditorSetTextUtf8
; Replaces the entire RichEdit document with a UTF-8 text string (supporting
; arbitrarily large buffers, Russian text, and Unicode math symbols).
; Input: RCX = pointer to null-terminated UTF-8 string
; =============================================================================
EditorSetTextUtf8:
    push rbp
    mov rbp, rsp
    sub rsp, 50h
    mov [rbp-08h], rbx
    mov [rbp-10h], rsi
    mov [rbp-18h], rdi
    mov [rbp-20h], r12
    mov [rbp-28h], r13

    test rcx, rcx
    jz .estu_done
    mov rsi, rcx

    ; Skip UTF-8 BOM (EF BB BF) if present
    cmp byte [rsi], 0EFh
    jne .no_bom
    cmp byte [rsi+1], 0BBh
    jne .no_bom
    cmp byte [rsi+2], 0BFh
    jne .no_bom
    add rsi, 3
.no_bom:

    ; Clear existing text & reset default Calibri 11pt formatting first
    mov byte [szTemp], 0
    mov rcx, [hEditor]
    lea rdx, [szTemp]
    call [SetWindowTextA]
    call EditorClearFormatting

    ; Query required UTF-16 character count
    mov ecx, 65001          ; CP_UTF8
    xor edx, edx
    mov r8, rsi
    mov r9d, -1
    mov qword [rsp+20h], 0
    mov dword [rsp+28h], 0
    call [MultiByteToWideChar]
    cmp eax, 0
    jle .fallback_ansi
    mov r12d, eax           ; r12d = wide char count including null

    ; Allocate UTF-16 buffer: (r12d + 16) * 2 bytes
    mov ecx, GMEM_ZEROINIT
    mov edx, r12d
    add edx, 16
    shl edx, 1
    call [GlobalAlloc]
    test rax, rax
    jz .fallback_ansi
    mov r13, rax            ; r13 = wide buffer

    ; Convert UTF-8 to UTF-16
    mov ecx, 65001          ; CP_UTF8
    xor edx, edx
    mov r8, rsi
    mov r9d, -1
    mov [rsp+20h], r13
    mov [rsp+28h], r12d
    call [MultiByteToWideChar]

    ; Set document text via SendMessageW(hEditor, WM_SETTEXT, 0, r13)
    mov rcx, [hEditor]
    mov edx, WM_SETTEXT
    xor r8d, r8d
    mov r9, r13
    call [SendMessageW]

    mov rcx, r13
    call [GlobalFree]
    jmp .estu_scroll_top

.fallback_ansi:
    mov rcx, [hEditor]
    mov rdx, rsi
    call [SetWindowTextA]

.estu_scroll_top:
    mov rcx, [hEditor]
    mov edx, EM_SETSEL
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]

    mov rcx, [hEditor]
    mov edx, EM_SCROLLCARET
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]

    call UpdateVScrollPos
    call UpdateDocumentStats

.estu_done:
    mov rbx, [rbp-08h]
    mov rsi, [rbp-10h]
    mov rdi, [rbp-18h]
    mov r12, [rbp-20h]
    mov r13, [rbp-28h]
    leave
    ret


; =============================================================================
; EditorInsertRtf
; Streams a formatted RTF string into RichEdit at the current selection.
; Input: RCX = pointer to null-terminated RTF string
; =============================================================================
EditorInsertRtf:
    push rbp
    mov rbp, rsp
    sub rsp, 40h

    mov [rtfStreamCookie], rcx
    call [strlen]
    mov [rtfStreamCookie+8], rax
    mov qword [rtfStreamCookie+16], 0

    lea rax, [rtfStreamCookie]
    mov [rtfEditStream], rax
    mov dword [rtfEditStream+8], 0
    lea rax, [RtfStreamInCallback]
    mov [rtfEditStream+12], rax

    mov rcx, [hEditor]
    mov edx, EM_STREAMIN
    mov r8d, SF_RTF or SFF_SELECTION
    lea r9, [rtfEditStream]
    call [SendMessageA]

    call UpdateDocumentStats
    mov rcx, [hEditor]
    call [SetFocus]

    leave
    ret


; =============================================================================
; EditorLoadRtf
; Streams a formatted RTF string into RichEdit replacing the entire document.
; Input: RCX = pointer to null-terminated RTF string
; =============================================================================
EditorLoadRtf:
    push rbp
    mov rbp, rsp
    sub rsp, 40h

    mov [rtfStreamCookie], rcx
    call [strlen]
    mov [rtfStreamCookie+8], rax
    mov qword [rtfStreamCookie+16], 0

    lea rax, [rtfStreamCookie]
    mov [rtfEditStream], rax
    mov dword [rtfEditStream+8], 0
    lea rax, [RtfStreamInCallback]
    mov [rtfEditStream+12], rax

    mov rcx, [hEditor]
    mov edx, EM_STREAMIN
    mov r8d, SF_RTF
    lea r9, [rtfEditStream]
    call [SendMessageA]

    call UpdateDocumentStats
    mov rcx, [hEditor]
    call [SetFocus]

    leave
    ret


; =============================================================================
; EditorInsertUnicode
; Converts UTF-8 string to UTF-16 and inserts via SendMessageW EM_REPLACESEL.
; Input: RCX = pointer to null-terminated UTF-8 string
; =============================================================================
EditorInsertUnicode:
    push rbp
    mov rbp, rsp
    sub rsp, 40h

    test rcx, rcx
    jz .eiu_done

    mov r8, rcx
    mov ecx, 65001          ; CP_UTF8
    xor edx, edx
    mov r9d, -1
    lea rax, [szWideTemp]
    mov [rsp+20h], rax
    mov dword [rsp+28h], 4096
    call [MultiByteToWideChar]

    mov rcx, [hEditor]
    mov edx, EM_REPLACESEL
    mov r8d, 1              ; bCanUndo = TRUE
    lea r9, [szWideTemp]
    call [SendMessageW]

    call UpdateDocumentStats
    mov rcx, [hEditor]
    call [SetFocus]

.eiu_done:
    leave
    ret


; =============================================================================
; EditorInsertSnippet
; Smart snippet inserter: routes RTF to EditorInsertRtf and Unicode to EditorInsertUnicode
; Input: RCX = pointer to null-terminated string
; =============================================================================
EditorInsertSnippet:
    push rbp
    mov rbp, rsp
    sub rsp, 20h

    test rcx, rcx
    jz .eis_done

    ; Check if string starts with "{\rtf"
    cmp byte [rcx], '{'
    jne .eis_unicode
    cmp byte [rcx+1], '\'
    jne .eis_unicode
    cmp byte [rcx+2], 'r'
    jne .eis_unicode
    cmp byte [rcx+3], 't'
    jne .eis_unicode
    cmp byte [rcx+4], 'f'
    jne .eis_unicode

    call EditorInsertRtf
    jmp .eis_done

.eis_unicode:
    call EditorInsertUnicode

.eis_done:
    leave
    ret


; =============================================================================
; EditorSetZoom
; Sets RichEdit zoom percentage (50% .. 250%) and updates status bar.
; Input: ECX = zoom percentage (e.g. 100)
; =============================================================================
EditorSetZoom:
    push rbp
    mov rbp, rsp
    sub rsp, 40h

    cmp ecx, 50
    jge @f
    mov ecx, 50
@@:
    cmp ecx, 250
    jle @f
    mov ecx, 250
@@:
    mov [cur_zoom_pct], ecx

    mov r8d, ecx            ; numerator = zoom_pct
    mov r9d, 100            ; denominator = 100
    mov rcx, [hEditor]
    mov edx, EM_SETZOOM
    call [SendMessageA]

    call UpdateStatusZoom

    mov rcx, [hRulerBar]
    test rcx, rcx
    jz @f
    xor edx, edx
    mov r8d, 1
    call [InvalidateRect]
@@:
    mov rcx, [hWnd]
    test rcx, rcx
    jz @f
    xor edx, edx
    mov r8d, 1
    call [InvalidateRect]
@@:

    leave
    ret


; =============================================================================
; EditorSetPageBgColor
; Sets the A4 paper background color (Pure White, Warm Sepia, or Soft Mint).
; Input: ECX = COLORREF
; =============================================================================
EditorSetPageBgColor:
    push rbp
    mov rbp, rsp
    sub rsp, 30h
    mov [rbp-08h], rbx

    mov ebx, ecx
    mov [cur_page_bg_color], ebx

    ; Recreate hBrPageBg brush
    mov rcx, [hBrPageBg]
    test rcx, rcx
    jz @f
    call [DeleteObject]
@@:
    mov ecx, ebx
    call [CreateSolidBrush]
    mov [hBrPageBg], rax

    ; Update RichEdit background color
    mov rcx, [hEditor]
    mov edx, EM_SETBKGNDCOLOR
    xor r8d, r8d
    mov r9d, ebx
    call [SendMessageA]

    ; Redraw main window & editor
    mov rcx, [hWnd]
    xor edx, edx
    mov r8d, 1
    call [InvalidateRect]

    mov rcx, [hEditor]
    xor edx, edx
    mov r8d, 1
    call [InvalidateRect]

    mov rbx, [rbp-08h]
    leave
    ret


; =============================================================================
; UpdateVScrollPos
; Synchronizes the desk vertical scrollbar (hVScrollBar) at the far right edge
; of the window with the RichEdit document canvas (hEditor).
; =============================================================================
UpdateVScrollPos:
    push rbp
    mov rbp, rsp
    sub rsp, 40h
    mov [rbp-08h], rbx
    mov [rbp-10h], r12

    mov rcx, [hVScrollBar]
    test rcx, rcx
    jz .done_vscroll

    ; 1. Get total lines in hEditor
    mov rcx, [hEditor]
    test rcx, rcx
    jz .done_vscroll
    mov edx, EM_GETLINECOUNT
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]
    mov ebx, eax            ; ebx = total lines
    cmp ebx, 1
    jge @f
    mov ebx, 1
@@:

    ; 2. Get first visible line
    mov rcx, [hEditor]
    mov edx, EM_GETFIRSTVISIBLELINE
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]
    mov r12d, eax           ; r12d = current visible line

    ; 3. Setup SCROLLINFO
    ; SIF_RANGE (1) | SIF_PAGE (2) | SIF_POS (4) = 7
    lea rdi, [siScroll]
    mov dword [rdi], 28     ; cbSize = sizeof(SCROLLINFO)
    mov dword [rdi+4], 7    ; fMask = SIF_RANGE | SIF_PAGE | SIF_POS
    mov dword [rdi+8], 0    ; nMin = 0
    mov dword [rdi+12], ebx ; nMax = total lines
    mov dword [rdi+16], 12  ; nPage = 12 visible lines per page
    mov dword [rdi+20], r12d; nPos = current line
    mov dword [rdi+24], 0   ; nTrackPos

    mov rcx, [hVScrollBar]
    mov edx, 2              ; SB_CTL
    lea r8, [siScroll]
    mov r9d, 1              ; redraw = TRUE
    call [SetScrollInfo]

.done_vscroll:
    mov rbx, [rbp-08h]
    mov r12, [rbp-10h]
    leave
    ret


; =============================================================================
; EditorSubclassProc
; Subclass window procedure for hEditor (RichEdit).
; Intercepts WM_LBUTTONDBLCLK to allow editing equations directly by double-clicking.
; RCX = hwnd, EDX = uMsg, R8 = wParam, R9 = lParam
; =============================================================================
EditorSubclassProc:
    push rbp
    mov rbp, rsp
    sub rsp, 40h
    mov [rbp-08h], rbx
    mov [rbp-10h], r12
    mov [rbp-18h], r13
    mov [rbp-20h], r14

    mov r12, rcx        ; hwnd
    mov r13d, edx       ; uMsg
    mov r14, r8         ; wParam
    mov rbx, r9         ; lParam

    cmp r13d, WM_LBUTTONDBLCLK
    je .subclass_dblclk
    cmp r13d, WM_LBUTTONUP
    je .subclass_lbuttonup
    cmp r13d, WM_MOUSEWHEEL
    je .subclass_scroll_msg
    cmp r13d, WM_VSCROLL
    je .subclass_scroll_msg
    cmp r13d, WM_KEYDOWN
    je .subclass_scroll_msg
    jmp .subclass_default

.subclass_lbuttonup:
    mov rcx, [wpOrigEditorProc]
    test rcx, rcx
    jz .check_painter_up
    mov rdx, r12
    mov r8d, r13d
    mov r9, r14
    mov [rsp+20h], rbx
    call [CallWindowProcW]
    mov [rbp-28h], rax
.check_painter_up:
    cmp dword [painter_active], 0
    je .ret_painter_up
    mov rcx, [hEditor]
    mov edx, EM_EXGETSEL
    xor r8d, r8d
    lea r9, [chrg]
    call [SendMessageA]
    mov eax, [chrg]
    cmp eax, [chrg+4]
    je .ret_painter_up
    call EditorApplyPainterSelection
.ret_painter_up:
    mov rax, [rbp-28h]
    jmp .subclass_ret

.subclass_dblclk:
    ; Pass double click to original proc first so caret moves to double-clicked position
    mov rcx, [wpOrigEditorProc]
    test rcx, rcx
    jz .subclass_check_eq
    mov rdx, r12
    mov r8d, r13d
    mov r9, r14
    mov [rsp+20h], rbx
    call [CallWindowProcW]

.subclass_check_eq:
    cmp dword [painter_active], 0
    je @f
    call EditorApplyPainterSelection
    xor eax, eax
    jmp .subclass_ret
@@:
    ; Check if double-clicked inside an equation
    call CheckAndEditEquationUnderCursor
    test eax, eax
    jnz .subclass_handled

    xor eax, eax
    jmp .subclass_ret

.subclass_handled:
    xor eax, eax
    jmp .subclass_ret

.subclass_scroll_msg:
    mov rcx, [wpOrigEditorProc]
    test rcx, rcx
    jz @f
    mov rdx, r12
    mov r8d, r13d
    mov r9, r14
    mov [rsp+20h], rbx
    call [CallWindowProcW]
    mov [rbp-28h], rax
    call UpdateVScrollPos
    mov rax, [rbp-28h]
    jmp .subclass_ret
@@:
    mov rcx, r12
    mov edx, r13d
    mov r8, r14
    mov r9, rbx
    call [DefWindowProcW]
    mov [rbp-28h], rax
    call UpdateVScrollPos
    mov rax, [rbp-28h]
    jmp .subclass_ret

.subclass_default:
    mov rcx, [wpOrigEditorProc]
    test rcx, rcx
    jz .subclass_def_proc
    mov rdx, r12
    mov r8d, r13d
    mov r9, r14
    mov [rsp+20h], rbx
    call [CallWindowProcW]
    jmp .subclass_ret

.subclass_def_proc:
    mov rcx, r12
    mov edx, r13d
    mov r8, r14
    mov r9, rbx
    call [DefWindowProcW]

.subclass_ret:
    mov rbx, [rbp-08h]
    mov r12, [rbp-10h]
    mov r13, [rbp-18h]
    mov r14, [rbp-20h]
    leave
    ret


; =============================================================================
; CheckAndEditEquationUnderCursor
; Checks if the cursor is within or next to an equation block in RichEdit.
; If so, extracts the LaTeX formula and Unicode display text, selects the
; full equation block, sets isEditingEquation = 1, and opens ShowEquationDialog.
; Returns EAX = 1 if handled, EAX = 0 otherwise.
; =============================================================================
CheckAndEditEquationUnderCursor:
    push rbp
    mov rbp, rsp
    sub rsp, 480h
    mov [rbp-08h], rbx
    mov [rbp-10h], r12
    mov [rbp-18h], r13
    mov [rbp-20h], r14
    mov [rbp-28h], r15
    mov [rbp-60h], rsi
    mov [rbp-68h], rdi

    ; 1. Get current selection / cursor character index
    mov rcx, [hEditor]
    mov edx, EM_EXGETSEL
    xor r8d, r8d
    lea r9, [rbp-30h]
    call [SendMessageA]

    ; 2. Get line index for cpMin
    mov rcx, [hEditor]
    mov edx, EM_EXLINEFROMCHAR
    xor r8d, r8d
    movsxd r9, dword [rbp-30h]
    call [SendMessageA]
    mov [rbp-38h], eax      ; curLine = eax

    ; 3. Get total line count
    mov rcx, [hEditor]
    mov edx, EM_GETLINECOUNT
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]
    mov [rbp-3Ch], eax      ; totalLines

    ; 4. Define line scan range [curLine - 2 .. curLine + 2]
    mov ebx, [rbp-38h]
    sub ebx, 2
    cmp ebx, 0
    jge @f
    xor ebx, ebx
@@:
    mov r15d, [rbp-38h]
    add r15d, 2
    mov eax, [rbp-3Ch]
    dec eax
    cmp r15d, eax
    jle @f
    mov r15d, eax
@@:
    cmp ebx, r15d
    jg .not_found

.scan_eq_loop:
    cmp ebx, r15d
    jg .not_found

    ; Request line using SendMessageW so Unicode math symbols are preserved
    mov word [szWideTemp], 2000
    mov rcx, [hEditor]
    mov edx, EM_GETLINE
    mov r8d, ebx
    lea r9, [szWideTemp]
    call [SendMessageW]
    test eax, eax
    jle .next_scan_line
    mov word [szWideTemp + rax*2], 0

    ; Convert line to UTF-8 in szEqExtractUni
    mov ecx, 65001          ; CP_UTF8
    xor edx, edx
    lea r8, [szWideTemp]
    mov r9d, eax            ; cchWideChar
    lea rax, [szEqExtractUni]
    mov [rsp+20h], rax
    mov dword [rsp+28h], 1020
    mov qword [rsp+30h], 0
    mov qword [rsp+38h], 0
    call [WideCharToMultiByte]
    test eax, eax
    jle .next_scan_line
    mov byte [szEqExtractUni + rax], 0

    ; Also convert line to ANSI in r14 for strstr keyword searches
    lea r14, [rbp-258h]
    mov ecx, 0              ; CP_ACP
    xor edx, edx
    lea r8, [szWideTemp]
    mov r9d, -1
    mov [rsp+20h], r14
    mov dword [rsp+28h], 500
    mov qword [rsp+30h], 0
    mov qword [rsp+38h], 0
    call [WideCharToMultiByte]

    ; Check 1: "LaTeX:"
    mov rcx, r14
    lea rdx, [str_latex_prefix]
    call [strstr]
    test rax, rax
    jnz .found_latex_explicit

    ; Check 2: "4ac"
    mov rcx, r14
    lea rdx, [str_check_4ac]
    call [strstr]
    test rax, rax
    jnz .found_quad_formula

    ; Check 3: "e^"
    mov rcx, r14
    lea rdx, [str_check_exp]
    call [strstr]
    test rax, rax
    jnz .found_euler_formula

    ; Check 4: check for '='
    lea rsi, [r14]
.check_eq_char:
    mov al, [rsi]
    test al, al
    jz .next_scan_line
    cmp al, '='
    je .found_generic_math
    inc rsi
    jmp .check_eq_char

.next_scan_line:
    inc ebx
    jmp .scan_eq_loop

.found_latex_explicit:
    add rax, 6              ; Skip "LaTeX:"
.skip_latex_spaces:
    mov cl, [rax]
    cmp cl, ' '
    je @f
    cmp cl, 9
    je @f
    jmp .copy_latex
@@:
    inc rax
    jmp .skip_latex_spaces

.copy_latex:
    lea rdi, [szEqExtractLatex]
    xor ecx, ecx
.copy_lat_loop:
    mov dl, [rax]
    test dl, dl
    jz .lat_copy_done
    cmp dl, 13
    je .lat_copy_done
    cmp dl, 10
    je .lat_copy_done
    mov [rdi], dl
    inc rax
    inc rdi
    inc ecx
    cmp ecx, 1000
    jl .copy_lat_loop
.lat_copy_done:
    mov byte [rdi], 0
    jmp .finish_selection

.found_quad_formula:
    lea rsi, [str_default_quad_lat]
    lea rdi, [szEqExtractLatex]
.cp_quad:
    mov al, [rsi]
    mov [rdi], al
    inc rsi
    inc rdi
    test al, al
    jnz .cp_quad

    lea rsi, [str_default_demo_uni]
    lea rdi, [szEqExtractUni]
.cp_quad_uni:
    mov al, [rsi]
    mov [rdi], al
    inc rsi
    inc rdi
    test al, al
    jnz .cp_quad_uni
    jmp .finish_selection

.found_euler_formula:
    cmp byte [szLastInsertedLatex], 0
    jz @f
    lea rsi, [szLastInsertedLatex]
    lea rdi, [szEqExtractLatex]
.cp_euler_last:
    mov al, [rsi]
    mov [rdi], al
    inc rsi
    inc rdi
    test al, al
    jnz .cp_euler_last
    jmp .finish_selection
@@:
    lea rsi, [eq_val_euler_lat]
    lea rdi, [szEqExtractLatex]
.cp_eul_lat:
    mov al, [rsi]
    mov [rdi], al
    inc rsi
    inc rdi
    test al, al
    jnz .cp_eul_lat

    lea rsi, [eq_val_euler_uni]
    lea rdi, [szEqExtractUni]
.cp_eul_uni:
    mov al, [rsi]
    mov [rdi], al
    inc rsi
    inc rdi
    test al, al
    jnz .cp_eul_uni
    jmp .finish_selection

.found_generic_math:
    cmp byte [szLastInsertedLatex], 0
    jz @f
    lea rsi, [szLastInsertedLatex]
    lea rdi, [szEqExtractLatex]
.cp_gen_last:
    mov al, [rsi]
    mov [rdi], al
    inc rsi
    inc rdi
    test al, al
    jnz .cp_gen_last
    jmp .finish_selection
@@:
    lea rsi, [szEqExtractUni]
    lea rdi, [szEqExtractLatex]
    xor ecx, ecx
.copy_gen_loop:
    mov dl, [rsi]
    test dl, dl
    jz .gen_copy_done
    cmp dl, 13
    je .gen_copy_done
    cmp dl, 10
    je .gen_copy_done
    mov [rdi], dl
    inc rsi
    inc rdi
    inc ecx
    cmp ecx, 1000
    jl .copy_gen_loop
.gen_copy_done:
    mov byte [rdi], 0

.finish_selection:
    ; Strip any leading stray '?' or whitespace from szEqExtractUni
    lea rsi, [szEqExtractUni]
.skip_stray_loop:
    mov al, [rsi]
    cmp al, ' '
    je @f
    cmp al, '?'
    je @f
    cmp al, 9
    je @f
    jmp .stray_skipped
@@:
    inc rsi
    jmp .skip_stray_loop
.stray_skipped:
    lea rdi, [szEqExtractUni]
    cmp rsi, rdi
    je .uni_cleaned
.mv_clean_loop:
    mov al, [rsi]
    mov [rdi], al
    inc rsi
    inc rdi
    test al, al
    jnz .mv_clean_loop
.uni_cleaned:

    ; Select line ebx in RichEdit
    mov rcx, [hEditor]
    mov edx, EM_LINEINDEX
    mov r8d, ebx
    xor r9d, r9d
    call [SendMessageA]
    mov [rbp-50h], rax      ; startCp

    mov rcx, [hEditor]
    mov edx, EM_LINELENGTH
    mov r8, [rbp-50h]
    xor r9d, r9d
    call [SendMessageA]
    add rax, [rbp-50h]
    inc rax                 ; include newline if any
    mov [rbp-58h], rax      ; endCp

    mov rcx, [hEditor]
    mov edx, EM_SETSEL
    mov r8, [rbp-50h]
    mov r9, [rbp-58h]
    call [SendMessageA]

    mov dword [isEditingEquation], 1
    call ShowEquationDialog

    mov eax, 1
    jmp .ced_ret

.not_found:
    xor eax, eax

.ced_ret:
    mov rbx, [rbp-08h]
    mov r12, [rbp-10h]
    mov r13, [rbp-18h]
    mov r14, [rbp-20h]
    mov r15, [rbp-28h]
    mov rsi, [rbp-60h]
    mov rdi, [rbp-68h]
    leave
    ret


; =============================================================================
; EditorEditSelectedEquation
; Invoked when user selects "Edit Selected Formula" from Menu or Ribbon.
; If an equation is under cursor, extracts and opens editor.
; If not, opens ShowEquationDialog with default formula.
; =============================================================================
EditorEditSelectedEquation:
    push rbp
    mov rbp, rsp
    sub rsp, 30h

    call CheckAndEditEquationUnderCursor
    test eax, eax
    jnz .eese_done

    ; No equation under cursor, open ShowEquationDialog normally
    mov byte [szEqExtractLatex], 0
    mov byte [szEqExtractUni], 0
    mov dword [isEditingEquation], 0
    call ShowEquationDialog

.eese_done:
    leave
    ret
