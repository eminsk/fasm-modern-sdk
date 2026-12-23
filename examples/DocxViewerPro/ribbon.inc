; ============================================================================
; Word Viewer Pro — 7-Tab Word 365 Light Ribbon & Owner-Drawn Controls
; ============================================================================

; =============================================================================
; CreateRbnTableControls
; Creates group boxes and owner-drawn buttons from a table.
; Input:
;   RSI = pointer to table of 16-byte entries:
;         +0: dq lpText
;         +8: dw x, +10: dw y, +12: dw w, +14: dw h
;        +16: dd id, +20: dd flags (bit 0 = visible, bit 1 = groupbox, bit 2 = bold font)
;         (Each entry is 24 bytes; terminated by dq 0)
; =============================================================================
CreateRbnTableControls:
    push rbp
    mov rbp, rsp
    sub rsp, 70h
    mov [rbp-08h], rbx
    mov [rbp-10h], rsi
    mov [rbp-18h], r12

.loop_entry:
    mov r8, [rsi]           ; lpWindowName
    test r8, r8
    jz .done_table

    mov ebx, [rsi+20]       ; flags
    mov r9d, WS_CHILD or WS_CLIPSIBLINGS
    test ebx, 1             ; bit 0 = visible
    jz @f
    or r9d, WS_VISIBLE
@@:
    test ebx, 2             ; bit 1 = groupbox (0 = BS_OWNERDRAW)
    jz .is_owner_btn
    or r9d, BS_GROUPBOX
    jmp .style_ready
.is_owner_btn:
    or r9d, BS_OWNERDRAW
.style_ready:

    xor ecx, ecx            ; dwExStyle = 0
    lea rdx, [btn_class]    ; lpClassName = "BUTTON"
    movzx eax, word [rsi+8]
    mov dword [rsp+20h], eax ; x
    movzx eax, word [rsi+10]
    mov dword [rsp+28h], eax ; y
    movzx eax, word [rsi+12]
    mov dword [rsp+30h], eax ; w
    movzx eax, word [rsi+14]
    mov dword [rsp+38h], eax ; h
    mov rax, [hWnd]
    mov qword [rsp+40h], rax ; hWndParent
    mov eax, [rsi+16]
    mov qword [rsp+48h], rax ; hMenu (ID)
    mov rax, [hInst]
    mov qword [rsp+50h], rax ; hInstance
    mov qword [rsp+58h], 0
    call [CreateWindowExA]

    mov r12, rax             ; r12 = created control hwnd
    test ebx, 2              ; bit 1 = groupbox?
    jz .not_grp_subclass
    mov rcx, r12
    mov edx, -4              ; GWLP_WNDPROC
    lea r8, [GroupBoxSubclassProc]
    call [SetWindowLongPtrA]
    cmp qword [origGroupBoxProc], 0
    jne .not_grp_subclass
    mov [origGroupBoxProc], rax
.not_grp_subclass:

    mov rcx, r12
    mov edx, WM_SETFONT
    mov r8, [hFontSmall]
    test ebx, 4             ; bit 2 = bold font
    jz @f
    mov r8, [hFontBold]
@@:
    mov r9d, 1
    call [SendMessageA]

    add rsi, 24
    jmp .loop_entry

.done_table:
    mov rbx, [rbp-08h]
    mov rsi, [rbp-10h]
    mov r12, [rbp-18h]
    leave
    ret


; =============================================================================
; BuildRibbonBar
; Builds the 7-tab Word 365 Ribbon, Top Search Box, Font/Size Combos, and
; all tab groups & buttons.
; =============================================================================
BuildRibbonBar:
    push rbp
    mov rbp, rsp
    sub rsp, 70h
    mov [rbp-08h], rbx

    ; 1. Ribbon Tabs Control (Home, Insert, Layout, References, Review, View, Help)
    xor ecx, ecx
    lea rdx, [tab_class]
    xor r8, r8
    mov r9d, WS_CHILD or WS_VISIBLE
    mov dword [rsp+20h], 4
    mov dword [rsp+28h], 2
    mov dword [rsp+30h], 1256
    mov dword [rsp+38h], 118
    mov rax, [hWnd]
    mov qword [rsp+40h], rax
    mov qword [rsp+48h], ID_RIBBON_TABS
    mov rax, [hInst]
    mov qword [rsp+50h], rax
    mov qword [rsp+58h], 0
    call [CreateWindowExA]
    mov [hRibbonTabs], rax

    ; Subclass hRibbonTabs to erase background with #F8FAFC and prevent bitblt artifacts
    mov rcx, [hRibbonTabs]
    mov edx, -4             ; GWLP_WNDPROC
    lea r8, [RibbonTabsSubclassProc]
    call [SetWindowLongPtrA]
    mov [origRibbonTabsProc], rax

    mov rcx, [hRibbonTabs]
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    ; Insert 7 Tabs
    lea rdi, [tcitem]
    xor eax, eax
    mov ecx, 48
    rep stosb
    mov dword [tcitem], TCIF_TEXT

    lea rax, [rtab_home]
    mov qword [tcitem+16], rax
    mov rcx, [hRibbonTabs]
    mov edx, TCM_INSERTITEMA
    mov r8d, 0
    lea r9, [tcitem]
    call [SendMessageA]

    lea rax, [rtab_insert]
    mov qword [tcitem+16], rax
    mov rcx, [hRibbonTabs]
    mov edx, TCM_INSERTITEMA
    mov r8d, 1
    lea r9, [tcitem]
    call [SendMessageA]

    lea rax, [rtab_layout]
    mov qword [tcitem+16], rax
    mov rcx, [hRibbonTabs]
    mov edx, TCM_INSERTITEMA
    mov r8d, 2
    lea r9, [tcitem]
    call [SendMessageA]

    lea rax, [rtab_refs]
    mov qword [tcitem+16], rax
    mov rcx, [hRibbonTabs]
    mov edx, TCM_INSERTITEMA
    mov r8d, 3
    lea r9, [tcitem]
    call [SendMessageA]

    lea rax, [rtab_review]
    mov qword [tcitem+16], rax
    mov rcx, [hRibbonTabs]
    mov edx, TCM_INSERTITEMA
    mov r8d, 4
    lea r9, [tcitem]
    call [SendMessageA]

    lea rax, [rtab_view]
    mov qword [tcitem+16], rax
    mov rcx, [hRibbonTabs]
    mov edx, TCM_INSERTITEMA
    mov r8d, 5
    lea r9, [tcitem]
    call [SendMessageA]

    lea rax, [rtab_help]
    mov qword [tcitem+16], rax
    mov rcx, [hRibbonTabs]
    mov edx, TCM_INSERTITEMA
    mov r8d, 6
    lea r9, [tcitem]
    call [SendMessageA]

    ; 2. Top-Right Quick Search Bar (x=960, y=3, w=210, h=21) + Find Button
    mov ecx, WS_EX_CLIENTEDGE
    lea rdx, [edit_class]
    xor r8, r8
    mov r9d, WS_CHILD or WS_VISIBLE or ES_AUTOHSCROLL or WS_CLIPSIBLINGS
    mov dword [rsp+20h], 960
    mov dword [rsp+28h], 3
    mov dword [rsp+30h], 210
    mov dword [rsp+38h], 21
    mov rax, [hWnd]
    mov qword [rsp+40h], rax
    mov qword [rsp+48h], ID_EDIT_SEARCH
    mov rax, [hInst]
    mov qword [rsp+50h], rax
    mov qword [rsp+58h], 0
    call [CreateWindowExA]
    mov [hSearchEdit], rax

    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontSmall]
    mov r9d, 1
    call [SendMessageA]

    ; Subclass hSearchEdit to trigger search on Enter
    mov rcx, [hSearchEdit]
    mov edx, -4 ; GWLP_WNDPROC
    lea r8, [SearchEditProc]
    call [SetWindowLongPtrA]
    mov [origSearchProc], rax

    ; Find Button next to Search Edit (x=1174, y=3, w=58, h=21)
    xor ecx, ecx
    lea rdx, [btn_class]
    lea r8, [btn_search_go_txt]
    mov r9d, WS_CHILD or WS_VISIBLE or BS_OWNERDRAW or WS_CLIPSIBLINGS
    mov dword [rsp+20h], 1174
    mov dword [rsp+28h], 3
    mov dword [rsp+30h], 58
    mov dword [rsp+38h], 21
    mov rax, [hWnd]
    mov qword [rsp+40h], rax
    mov qword [rsp+48h], ID_BTN_SEARCH_GO
    mov rax, [hInst]
    mov qword [rsp+50h], rax
    mov qword [rsp+58h], 0
    call [CreateWindowExA]
    mov [hBtnSearchGo], rax

    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontSmall]
    mov r9d, 1
    call [SendMessageA]

    ; 3. Font Family ComboBox on Home Tab (x=220, y=42, w=122, h=200)
    xor ecx, ecx
    lea rdx, [combo_class]
    xor r8, r8
    mov r9d, WS_CHILD or WS_VISIBLE or CBS_DROPDOWNLIST or WS_VSCROLL or WS_CLIPSIBLINGS
    mov dword [rsp+20h], 220
    mov dword [rsp+28h], 42
    mov dword [rsp+30h], 122
    mov dword [rsp+38h], 200
    mov rax, [hWnd]
    mov qword [rsp+40h], rax
    mov qword [rsp+48h], ID_COMBO_FONT
    mov rax, [hInst]
    mov qword [rsp+50h], rax
    mov qword [rsp+58h], 0
    call [CreateWindowExA]
    mov [hComboFont], rax

    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontSmall]
    mov r9d, 1
    call [SendMessageA]

    ; Populate Font Families (24 Microsoft Office / Word 365 fonts)
    lea rsi, [font_names_table]
.loop_add_font:
    mov r9, [rsi]
    test r9, r9
    jz .done_add_font
    mov rcx, [hComboFont]
    mov edx, CB_ADDSTRING
    xor r8d, r8d
    call [SendMessageA]
    add rsi, 8
    jmp .loop_add_font
.done_add_font:

    mov rcx, [hComboFont]
    mov edx, CB_SETCURSEL
    mov r8d, 2              ; Default = 'Calibri'
    xor r9d, r9d
    call [SendMessageA]

    ; 4. Font Size ComboBox on Home Tab (x=346, y=42, w=48, h=240)
    xor ecx, ecx
    lea rdx, [combo_class]
    xor r8, r8
    mov r9d, WS_CHILD or WS_VISIBLE or CBS_DROPDOWN or WS_VSCROLL or WS_CLIPSIBLINGS
    mov dword [rsp+20h], 346
    mov dword [rsp+28h], 42
    mov dword [rsp+30h], 48
    mov dword [rsp+38h], 240
    mov rax, [hWnd]
    mov qword [rsp+40h], rax
    mov qword [rsp+48h], ID_COMBO_SIZE
    mov rax, [hInst]
    mov qword [rsp+50h], rax
    mov qword [rsp+58h], 0
    call [CreateWindowExA]
    mov [hComboSize], rax

    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontSmall]
    mov r9d, 1
    call [SendMessageA]

    ; Populate Font Sizes (16 standard Word sizes)
    lea rsi, [font_sizes_table]
.loop_add_sz:
    mov r9, [rsi]
    test r9, r9
    jz .done_add_sz
    mov rcx, [hComboSize]
    mov edx, CB_ADDSTRING
    xor r8d, r8d
    call [SendMessageA]
    add rsi, 8
    jmp .loop_add_sz
.done_add_sz:

    mov rcx, [hComboSize]
    mov edx, CB_SETCURSEL
    mov r8d, 3              ; Default = '11' (index 3 in 8, 9, 10, 11...)
    xor r9d, r9d
    call [SendMessageA]

    ; 5. Create All Ribbon Tab Controls via Table
    lea rsi, [ribbon_ctrl_table]
    call CreateRbnTableControls

    ; 6. Horizontal Ruler Bar (y=122, h=24)
    xor ecx, ecx
    lea rdx, [static_class]
    xor r8, r8
    mov r9d, WS_CHILD or WS_VISIBLE or SS_OWNERDRAW or SS_NOTIFY or WS_CLIPSIBLINGS
    mov dword [rsp+20h], 4
    mov dword [rsp+28h], 122
    mov dword [rsp+30h], 1256
    mov dword [rsp+38h], 24
    mov rax, [hWnd]
    mov qword [rsp+40h], rax
    mov qword [rsp+48h], ID_RULER_BAR
    mov rax, [hInst]
    mov qword [rsp+50h], rax
    mov qword [rsp+58h], 0
    call [CreateWindowExA]
    mov [hRulerBar], rax

    ; Subclass hRulerBar for interactive indent & margin dragging
    mov rcx, [hRulerBar]
    mov edx, -4             ; GWLP_WNDPROC
    lea r8, [RulerBarSubclassProc]
    call [SetWindowLongPtrA]
    mov [origRulerProc], rax

    ; Set initial Tab 0 selection
    mov rcx, [hRibbonTabs]
    mov edx, TCM_SETCURSEL
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]

    ; 7. Explicitly activate Tab 0 (Home) to enforce initial visibility and hide other tabs
    xor ecx, ecx
    call SwitchRibbonTab

    mov rbx, [rbp-08h]
    leave
    ret


; =============================================================================
; Subclass Procedure for Horizontal Ruler Bar (hRulerBar)
; Handles interactive dragging of:
; - Left Indent / Margin (mode 1)
; - Right Indent / Margin (mode 2)
; - First-Line Indent marker (mode 3)
; =============================================================================
RulerBarSubclassProc:
    push rbp
    mov rbp, rsp
    sub rsp, 70h
    mov [rbp-08h], rbx
    mov [rbp-10h], r12
    mov [rbp-18h], r13
    mov [rbp-20h], r14
    mov [rbp-28h], r15

    mov r12, rcx            ; hwnd
    mov r13d, edx           ; uMsg
    mov r14, r8             ; wParam
    mov r15, r9             ; lParam

    cmp r13d, WM_NCHITTEST
    je .ruler_nchittest
    cmp r13d, WM_SETCURSOR
    je .ruler_setcursor
    cmp r13d, WM_LBUTTONDOWN
    je .ruler_lbuttondown
    cmp r13d, WM_MOUSEMOVE
    je .ruler_mousemove
    cmp r13d, WM_LBUTTONUP
    je .ruler_lbuttonup
    cmp r13d, WM_CAPTURECHANGED
    je .ruler_capturechanged
    cmp r13d, WM_LBUTTONDBLCLK
    je .ruler_dblclk

.call_orig_ruler:
    mov rax, [origRulerProc]
    mov [rsp+20h], r15
    mov r9, r14
    mov r8d, r13d
    mov rdx, r12
    mov rcx, rax
    call [CallWindowProcA]
    jmp .ruler_ret

.ruler_dblclk:
    call ShowParagraphDialog
    xor eax, eax
    jmp .ruler_ret

.ruler_nchittest:
    mov eax, HTCLIENT       ; 1 (ensures Windows always routes mouse messages to ruler)
    jmp .ruler_ret

.ruler_setcursor:
    cmp dword [ruler_drag_mode], 0
    jne .ruler_cursor_size_we

    lea rcx, [rbp-40h]
    call [GetCursorPos]
    mov rcx, r12
    lea rdx, [rbp-40h]
    call [ScreenToClient]
    movsx eax, word [rbp-40h]       ; client x
    movsx edx, word [rbp-3Eh]       ; client y

    ; Compute bounds
    mov ecx, [page_rect_left]
    sub ecx, 4
    cmp ecx, 26
    jge @f
    mov ecx, 26
@@:
    mov ebx, [page_rect_right]
    sub ebx, 4
    mov r8d, ecx
    add r8d, [cur_margin_px]        ; r8d = lm_end
    mov r9d, ebx
    sub r9d, [cur_margin_px]        ; r9d = rm_start
    mov r10d, r8d
    add r10d, [ruler_hanging_indent]
    add r10d, [ruler_first_line]    ; r10d = fli_x
    mov r11d, r8d
    add r11d, [ruler_hanging_indent]; r11d = hang_x

    ; Test First-line indent marker (fli_x, y <= 10)
    cmp edx, 10
    jg .sc_check_hang
    mov esi, eax
    sub esi, r10d
    cmp esi, -10
    jl .sc_check_hang
    cmp esi, 10
    jle .ruler_cursor_size_we

.sc_check_hang:
    ; Test Hanging indent marker (hang_x, y in 11..16)
    cmp edx, 16
    jg .sc_check_lm
    mov esi, eax
    sub esi, r11d
    cmp esi, -10
    jl .sc_check_lm
    cmp esi, 10
    jle .ruler_cursor_size_we

.sc_check_lm:
    ; Left margin test (lm_end)
    mov esi, eax
    sub esi, r8d
    cmp esi, -10
    jl .sc_check_rm
    cmp esi, 10
    jle .ruler_cursor_size_we

.sc_check_rm:
    ; Right margin / indent test (rm_start)
    mov esi, eax
    sub esi, r9d
    cmp esi, -10
    jl .sc_arrow
    cmp esi, 10
    jle .ruler_cursor_size_we

.sc_arrow:
    mov rcx, [hCursorArrow]
    test rcx, rcx
    jz .call_orig_ruler
    call [SetCursor]
    mov eax, 1
    jmp .ruler_ret

.ruler_cursor_size_we:
    mov rcx, [hCursorSizeWE]
    test rcx, rcx
    jz .call_orig_ruler
    call [SetCursor]
    mov eax, 1
    jmp .ruler_ret

.ruler_lbuttondown:
    movsx eax, r15w                 ; client x
    mov edx, r15d
    shr edx, 16
    movsx edx, dx                   ; client y

    mov ecx, [page_rect_left]
    sub ecx, 4
    cmp ecx, 26
    jge @f
    mov ecx, 26
@@:
    mov ebx, [page_rect_right]
    sub ebx, 4
    mov r8d, ecx
    add r8d, [cur_margin_px]        ; lm_end
    mov r9d, ebx
    sub r9d, [cur_margin_px]        ; rm_start
    mov r10d, r8d
    add r10d, [ruler_hanging_indent]
    add r10d, [ruler_first_line]    ; fli_x
    mov r11d, r8d
    add r11d, [ruler_hanging_indent]; hang_x

    ; 1. First-line indent test (fli_x, y <= 10)
    cmp edx, 10
    jg .lb_check_hang
    mov esi, eax
    sub esi, r10d
    cmp esi, -10
    jl .lb_check_hang
    cmp esi, 10
    jg .lb_check_hang
    ; Start dragging First-Line Indent
    mov dword [ruler_drag_mode], 3
    mov rcx, r12
    call [SetCapture]
    mov rcx, [hCursorSizeWE]
    test rcx, rcx
    jz @f
    call [SetCursor]
@@:
    xor eax, eax
    jmp .ruler_ret

.lb_check_hang:
    ; 2. Hanging indent test (hang_x, y in 11..16)
    cmp edx, 16
    jg .lb_check_rm
    mov esi, eax
    sub esi, r11d
    cmp esi, -10
    jl .lb_check_rm
    cmp esi, 10
    jg .lb_check_rm
    ; Start dragging Hanging Indent
    mov dword [ruler_drag_mode], 4
    mov rcx, r12
    call [SetCapture]
    mov rcx, [hCursorSizeWE]
    test rcx, rcx
    jz @f
    call [SetCursor]
@@:
    xor eax, eax
    jmp .ruler_ret

.lb_check_rm:
    ; 3. Right margin / indent test (tolerance 10px)
    mov esi, eax
    sub esi, r9d
    cmp esi, -10
    jl .lb_check_lm
    cmp esi, 10
    jg .lb_check_lm
    ; Start dragging Right Margin / Indent
    mov dword [ruler_drag_mode], 2
    mov rcx, r12
    call [SetCapture]
    mov rcx, [hCursorSizeWE]
    test rcx, rcx
    jz @f
    call [SetCursor]
@@:
    xor eax, eax
    jmp .ruler_ret

.lb_check_lm:
    ; 4. Left margin / indent base test (tolerance 10px)
    mov esi, eax
    sub esi, r8d
    cmp esi, -10
    jl .call_orig_ruler
    cmp esi, 10
    jg .call_orig_ruler
    ; Start dragging Left Margin / Base
    mov dword [ruler_drag_mode], 1
    mov rcx, r12
    call [SetCapture]
    mov rcx, [hCursorSizeWE]
    test rcx, rcx
    jz @f
    call [SetCursor]
@@:
    xor eax, eax
    jmp .ruler_ret

.ruler_mousemove:
    cmp dword [ruler_drag_mode], 0
    jz .call_orig_ruler

    movsx eax, r15w                 ; mouse x
    mov ecx, [page_rect_left]
    sub ecx, 4
    cmp ecx, 26
    jge @f
    mov ecx, 26
@@:
    mov ebx, [page_rect_right]
    sub ebx, 4

    cmp dword [ruler_drag_mode], 1
    je .do_drag_lm
    cmp dword [ruler_drag_mode], 2
    je .do_drag_rm
    cmp dword [ruler_drag_mode], 3
    je .do_drag_fli
    cmp dword [ruler_drag_mode], 4
    je .do_drag_hang
    jmp .call_orig_ruler

.do_drag_lm:
    sub eax, ecx
    cmp eax, 20
    jge @f
    mov eax, 20
@@:
    mov edx, ebx
    sub edx, ecx
    sar edx, 1
    sub edx, 30
    cmp eax, edx
    jle @f
    mov eax, edx
@@:
    cmp eax, [cur_margin_px]
    je .drag_set_cur
    mov [cur_margin_px], eax
    call RelayoutCanvasAfterRulerDrag
    jmp .drag_set_cur

.do_drag_rm:
    mov edx, ebx
    sub edx, eax
    mov eax, edx
    cmp eax, 20
    jge @f
    mov eax, 20
@@:
    mov edx, ebx
    sub edx, ecx
    sar edx, 1
    sub edx, 30
    cmp eax, edx
    jle @f
    mov eax, edx
@@:
    cmp eax, [cur_margin_px]
    je .drag_set_cur
    mov [cur_margin_px], eax
    call RelayoutCanvasAfterRulerDrag
    jmp .drag_set_cur

.do_drag_fli:
    add ecx, [cur_margin_px]
    add ecx, [ruler_hanging_indent]
    sub eax, ecx                    ; new_fli = mouse_x - (lm_end + hanging)
    mov edx, [cur_margin_px]
    neg edx
    add edx, 8
    cmp eax, edx
    jge @f
    mov eax, edx
@@:
    cmp eax, 150
    jle @f
    mov eax, 150
@@:
    cmp eax, [ruler_first_line]
    je .drag_set_cur
    mov [ruler_first_line], eax
    call ApplyRulerIndentsToEditor
    mov rcx, [hRulerBar]
    xor edx, edx
    mov r8d, 1
    call [InvalidateRect]
    mov rcx, [hRulerBar]
    call [UpdateWindow]
    jmp .drag_set_cur

.do_drag_hang:
    add ecx, [cur_margin_px]
    sub eax, ecx                    ; new_hang = mouse_x - lm_end
    test eax, eax
    jns @f
    xor eax, eax
@@:
    cmp eax, 150
    jle @f
    mov eax, 150
@@:
    cmp eax, [ruler_hanging_indent]
    je .drag_set_cur
    mov [ruler_hanging_indent], eax
    call ApplyRulerIndentsToEditor
    mov rcx, [hRulerBar]
    xor edx, edx
    mov r8d, 1
    call [InvalidateRect]
    mov rcx, [hRulerBar]
    call [UpdateWindow]
    jmp .drag_set_cur

.drag_set_cur:
    mov rcx, [hCursorSizeWE]
    test rcx, rcx
    jz @f
    call [SetCursor]
@@:
    xor eax, eax
    jmp .ruler_ret

.ruler_lbuttonup:
.ruler_capturechanged:
    cmp dword [ruler_drag_mode], 0
    jz .call_orig_ruler
    cmp dword [ruler_drag_mode], 3
    je .lb_up_apply
    cmp dword [ruler_drag_mode], 4
    jne .lb_up_finish
.lb_up_apply:
    call ApplyRulerIndentsToEditor
.lb_up_finish:
    mov dword [ruler_drag_mode], 0
    xor ecx, ecx
    call [ReleaseCapture]
    call RelayoutCanvasAfterRulerDrag
    xor eax, eax
    jmp .ruler_ret

.ruler_ret:
    mov rbx, [rbp-08h]
    mov r12, [rbp-10h]
    mov r13, [rbp-18h]
    mov r14, [rbp-20h]
    mov r15, [rbp-28h]
    leave
    ret


; =============================================================================
; ApplyRulerIndentsToEditor
; Applies paragraph first-line and hanging indent to hEditor using PARAFORMAT2.
; If text is selected, formats the selected paragraphs.
; If no text is selected, formats all paragraphs without flicker.
; =============================================================================
ApplyRulerIndentsToEditor:
    push rbp
    mov rbp, rsp
    sub rsp, 70h
    mov [rbp-08h], rbx
    mov [rbp-10h], r12
    mov [rbp-18h], rdi
    mov [rbp-20h], rsi

    mov rcx, [hEditor]
    test rcx, rcx
    jz .app_ind_done

    ; Query current selection: CHARRANGE at [rbp-30h]
    mov rcx, [hEditor]
    mov edx, EM_EXGETSEL
    xor r8d, r8d
    lea r9, [rbp-30h]
    call [SendMessageA]

    mov eax, [rbp-30h]          ; cpMin
    mov edx, [rbp-2Ch]          ; cpMax
    xor ebx, ebx                ; ebx = 0 (no select all)
    cmp eax, edx
    jne .app_ind_have_sel

    ; No selection: select all with redraw disabled so full doc indents
    mov ebx, 1
    mov rcx, [hEditor]
    mov edx, WM_SETREDRAW
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]

    mov rcx, [hEditor]
    mov edx, EM_SETSEL
    xor r8d, r8d
    mov r9d, -1
    call [SendMessageA]

.app_ind_have_sel:
    ; Zero out paraFmt (188 bytes)
    lea rdi, [paraFmt]
    xor eax, eax
    mov ecx, 188
    rep stosb

    mov dword [paraFmt], 188                ; cbSize
    mov dword [paraFmt+4], PFM_STARTINDENT or PFM_OFFSET

    ; dxStartIndent = max(0, (ruler_hanging_indent + ruler_first_line) * 15)
    mov eax, [ruler_hanging_indent]
    add eax, [ruler_first_line]
    test eax, eax
    jns @f
    xor eax, eax
@@:
    imul eax, 15
    mov dword [paraFmt+12], eax             ; dxStartIndent at +12

    ; dxOffset = -ruler_first_line * 15
    mov eax, [ruler_first_line]
    imul eax, -15
    mov dword [paraFmt+20], eax             ; dxOffset at +20

    mov rcx, [hEditor]
    mov edx, EM_SETPARAFORMAT
    xor r8d, r8d
    lea r9, [paraFmt]
    call [SendMessageA]

    ; Restore original selection if we selected all
    test ebx, ebx
    jz .app_ind_skip_restore

    mov rcx, [hEditor]
    mov edx, EM_SETSEL
    mov r8d, [rbp-30h]
    mov r9d, [rbp-2Ch]
    call [SendMessageA]

    mov rcx, [hEditor]
    mov edx, WM_SETREDRAW
    mov r8d, 1
    xor r9d, r9d
    call [SendMessageA]

    mov rcx, [hEditor]
    xor edx, edx
    mov r8d, 1
    call [InvalidateRect]

    mov rcx, [hEditor]
    call [UpdateWindow]

.app_ind_skip_restore:
.app_ind_done:
    mov rbx, [rbp-08h]
    mov r12, [rbp-10h]
    mov rdi, [rbp-18h]
    mov rsi, [rbp-20h]
    leave
    ret


; =============================================================================
; RelayoutCanvasAfterRulerDrag
; Updates the active RichEdit canvas position and immediately repaints both rulers
; =============================================================================
RelayoutCanvasAfterRulerDrag:
    push rbp
    mov rbp, rsp
    sub rsp, 40h

    mov rcx, [hRulerBar]
    test rcx, rcx
    jz @f
    xor edx, edx
    mov r8d, 1
    call [InvalidateRect]
    mov rcx, [hRulerBar]
    call [UpdateWindow]
@@:

    mov rcx, [hEditor]
    test rcx, rcx
    jz .rel_skip_ed

    mov edx, [page_rect_left]
    add edx, [cur_margin_px]
    mov r8d, [page_rect_top]
    add r8d, [cur_top_margin_px]
    mov r9d, [page_rect_right]
    sub r9d, [page_rect_left]
    mov eax, [cur_margin_px]
    shl eax, 1
    sub r9d, eax
    cmp r9d, 160
    jge @f
    mov r9d, 160
@@:
    mov eax, [page_rect_bottom]
    sub eax, r8d
    sub eax, 24
    cmp eax, 80
    jge @f
    mov eax, 80
@@:
    mov dword [rsp+20h], eax
    mov dword [rsp+28h], 1
    call [MoveWindow]

.rel_skip_ed:
    mov rcx, [hWnd]
    test rcx, rcx
    jz @f
    xor edx, edx
    mov r8d, 1
    call [InvalidateRect]
    mov rcx, [hWnd]
    call [UpdateWindow]
@@:

    leave
    ret


; =============================================================================
; Subclass Procedure for Quick Search Edit (Triggers DoFindText on Enter)
; =============================================================================
SearchEditProc:
    push rbp
    mov rbp, rsp
    sub rsp, 40h

    cmp edx, WM_KEYDOWN
    jne .call_orig_search
    cmp r8d, 0Dh            ; VK_RETURN
    jne .call_orig_search

    call DoFindFromSearchBox
    xor eax, eax
    leave
    ret

.call_orig_search:
    mov rax, [origSearchProc]
    mov [rsp+20h], r9
    mov r9, r8
    mov r8, rdx
    mov rdx, rcx
    mov rcx, rax
    call [CallWindowProcA]
    leave
    ret


; =============================================================================
; Subclass Procedure for Ribbon Tabs Control
; Erases background with #F8FAFC and repaints ribbon body cleanly
; =============================================================================
RibbonTabsSubclassProc:
    push rbp
    mov rbp, rsp
    sub rsp, 60h
    mov [rbp-08h], rbx
    mov [rbp-10h], rsi
    mov [rbp-18h], r12
    mov [rbp-20h], r13
    mov [rbp-28h], r14

    mov r12, rcx        ; hwnd
    mov r13d, edx       ; uMsg
    mov r14, r8         ; wParam
    mov rbx, r9         ; lParam

    cmp r13d, WM_ERASEBKGND
    je .tabs_erase

    cmp r13d, WM_PAINT
    je .tabs_paint

.tabs_default:
    mov rcx, [origRibbonTabsProc]
    mov rdx, r12
    mov r8d, r13d
    mov r9, r14
    sub rsp, 20h
    mov [rsp+20h], rbx
    call [CallWindowProcA]
    add rsp, 20h
    jmp .tabs_exit

.tabs_erase:
    ; Erase entire client area with hBrRulerBg (#F8FAFC)
    sub rsp, 20h
    mov rcx, r12
    lea rdx, [rsp]
    call [GetClientRect]
    mov rcx, r14        ; HDC
    lea rdx, [rsp]
    mov r8, [hBrRulerBg]
    call [FillRect]
    add rsp, 20h
    mov eax, 1
    jmp .tabs_exit

.tabs_paint:
    ; 1. Let SysTabControl32 paint tab items
    mov rcx, [origRibbonTabsProc]
    mov rdx, r12
    mov r8d, r13d
    mov r9, r14
    sub rsp, 20h
    mov [rsp+20h], rbx
    call [CallWindowProcA]
    add rsp, 20h

    ; 2. Paint ribbon body background below tab headers (y=24..bottom)
    sub rsp, 20h
    mov rcx, r12
    lea rdx, [rsp]
    call [GetClientRect]
    mov rcx, r12
    call [GetDC]
    test rax, rax
    jz .paint_done
    mov rsi, rax        ; rsi = hDC

    mov dword [rsp+4], 24   ; top = 24
    mov rcx, rsi
    lea rdx, [rsp]
    mov r8, [hBrRulerBg]
    call [FillRect]

    ; 3. Draw bottom border line at bottom - 1
    mov ecx, [rsp+12]   ; bottom
    dec ecx
    mov edx, [rsp+8]    ; right

    sub rsp, 30h
    mov [rsp+20h], rdx  ; save right
    mov [rsp+28h], rcx  ; save y
    mov rcx, rsi
    mov rdx, [hPenBorder]
    call [SelectObject]

    mov rcx, rsi
    xor edx, edx
    mov r8d, [rsp+28h]  ; y
    xor r9d, r9d
    call [MoveToEx]

    mov rcx, rsi
    mov edx, [rsp+20h]  ; right
    mov r8d, [rsp+28h]  ; y
    call [LineTo]
    add rsp, 30h

    mov rcx, r12
    mov rdx, rsi
    call [ReleaseDC]

.paint_done:
    add rsp, 20h
    xor eax, eax

.tabs_exit:
    mov rbx, [rbp-08h]
    mov rsi, [rbp-10h]
    mov r12, [rbp-18h]
    mov r13, [rbp-20h]
    mov r14, [rbp-28h]
    leave
    ret


; =============================================================================
; Subclass Procedure for Ribbon Group Boxes
; Erases interior rectangle with #F8FAFC on WM_ERASEBKGND
; =============================================================================
GroupBoxSubclassProc:
    push rbp
    mov rbp, rsp
    sub rsp, 40h
    mov [rbp-08h], rbx
    mov [rbp-10h], r12
    mov [rbp-18h], r13

    mov r12, rcx        ; hwnd
    mov r13d, edx       ; uMsg

    cmp r13d, WM_ERASEBKGND
    je .grp_erase

.grp_default:
    mov rcx, [origGroupBoxProc]
    mov rdx, r12
    mov r8d, r13d
    ; r8 is wParam, r9 is lParam
    sub rsp, 20h
    mov [rsp+20h], r9
    call [CallWindowProcA]
    add rsp, 20h
    jmp .grp_exit

.grp_erase:
    sub rsp, 20h
    mov rcx, r12
    lea rdx, [rsp]
    call [GetClientRect]
    mov rcx, r8         ; r8 = wParam (HDC)
    lea rdx, [rsp]
    mov r8, [hBrRulerBg]
    call [FillRect]
    add rsp, 20h
    mov eax, 1

.grp_exit:
    mov rbx, [rbp-08h]
    mov r12, [rbp-10h]
    mov r13, [rbp-18h]
    leave
    ret


; =============================================================================
; SwitchRibbonTab
; RCX = new_tab_index (0..6: Home, Insert, Layout, References, Review, View, Help)
; =============================================================================
SwitchRibbonTab:
    push rbp
    mov rbp, rsp
    sub rsp, 30h
    mov [rbp-08h], rcx

    mov eax, ecx
    mov [cur_ribbon_tab], eax

    ; Tab 0: Home
    mov edx, 0
    cmp qword [rbp-08h], 0
    jne @f
    mov edx, 5
@@:
    lea r8, [ids_home]
    call SetTabGroupVisibility

    ; Tab 1: Insert
    mov edx, 0
    cmp qword [rbp-08h], 1
    jne @f
    mov edx, 5
@@:
    lea r8, [ids_insert]
    call SetTabGroupVisibility

    ; Tab 2: Layout
    mov edx, 0
    cmp qword [rbp-08h], 2
    jne @f
    mov edx, 5
@@:
    lea r8, [ids_layout]
    call SetTabGroupVisibility

    ; Tab 3: References
    mov edx, 0
    cmp qword [rbp-08h], 3
    jne @f
    mov edx, 5
@@:
    lea r8, [ids_refs]
    call SetTabGroupVisibility

    ; Tab 4: Review
    mov edx, 0
    cmp qword [rbp-08h], 4
    jne @f
    mov edx, 5
@@:
    lea r8, [ids_review]
    call SetTabGroupVisibility

    ; Tab 5: View
    mov edx, 0
    cmp qword [rbp-08h], 5
    jne @f
    mov edx, 5
@@:
    lea r8, [ids_view]
    call SetTabGroupVisibility

    ; Tab 6: Help
    mov edx, 0
    cmp qword [rbp-08h], 6
    jne @f
    mov edx, 5
@@:
    lea r8, [ids_help]
    call SetTabGroupVisibility

    ; Invalidate ribbon region and all children for crisp redraw
    mov rcx, [hWnd]
    xor edx, edx
    xor r8d, r8d
    mov r9d, 0185h          ; RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN | RDW_UPDATENOW
    call [RedrawWindow]

    leave
    ret


; =============================================================================
; SetTabGroupVisibility
; R8 = pointer to zero-terminated array of DWORD control IDs
; EDX = nCmdShow (0 = SW_HIDE, 5 = SW_SHOW)
; =============================================================================
SetTabGroupVisibility:
    push rbp
    mov rbp, rsp
    sub rsp, 40h
    mov [rbp-08h], rdx
    mov [rbp-10h], r8

.loop_vis:
    mov r8, [rbp-10h]
    mov edx, dword [r8]
    test edx, edx
    jz .done_vis

    mov rcx, [hWnd]
    call [GetDlgItem]
    test rax, rax
    jz .next_vis

    mov rcx, rax
    mov edx, dword [rbp-08h]
    call [ShowWindow]

    cmp dword [rbp-08h], 0
    je .next_vis

    mov r8, [rbp-10h]
    mov edx, dword [r8]
    mov rcx, [hWnd]
    call [GetDlgItem]
    test rax, rax
    jz .next_vis

    mov rcx, rax
    xor edx, edx            ; HWND_TOP
    xor r8d, r8d
    xor r9d, r9d
    sub rsp, 30h
    mov dword [rsp+20h], 0
    mov dword [rsp+28h], 0
    mov dword [rsp+30h], 0043h ; SWP_NOMOVE | SWP_NOSIZE | SWP_SHOWWINDOW
    call [SetWindowPos]
    add rsp, 30h

.next_vis:
    add qword [rbp-10h], 4
    jmp .loop_vis

.done_vis:
    leave
    ret


; =============================================================================
; InitRibbonGdiResources & CleanupRibbonGdiResources
; Creates light Word 365 GDI brushes, pens, and typography fonts.
; =============================================================================
InitRibbonGdiResources:
    push rbp
    mov rbp, rsp
    sub rsp, 30h

    ; Desk background brush (#F0F2F5 -> BGR 0x00F5F2F0)
    mov ecx, 00F5F2F0h
    call [CreateSolidBrush]
    mov [hBrDeskBg], rax

    ; Page background brush (#FFFFFF)
    mov ecx, 00FFFFFFh
    call [CreateSolidBrush]
    mov [hBrPageBg], rax

    ; Ruler & Ribbon face brush (#F8FAFC -> BGR 0x00FCFAF8)
    mov ecx, 00FCFAF8h
    call [CreateSolidBrush]
    mov [hBrRulerBg], rax

    ; Ruler Margin shaded brush (#DDE5F0 -> BGR 0x00F0E5DD)
    mov ecx, 00F0E5DDh
    call [CreateSolidBrush]
    mov [hBrRulerMargin], rax

    mov ecx, 00FCFAF8h
    call [CreateSolidBrush]
    mov [hBrBtnFace], rax

    ; Hover brush (#E0F2FE -> BGR 0x00FEF2E0)
    mov ecx, 00FEF2E0h
    call [CreateSolidBrush]
    mov [hBrBtnHover], rax

    ; Pressed brush (#BAE6FD -> BGR 0x00FDE6BA)
    mov ecx, 00FDE6BAh
    call [CreateSolidBrush]
    mov [hBrBtnPress], rax

    ; Word 365 Accent Blue (#0284C7 -> BGR 0x00C78402)
    mov ecx, 00C78402h
    call [CreateSolidBrush]
    mov [hBrAccentBlue], rax

    ; Word 365 Accent Hover (#0369A1 -> BGR 0x00A16903)
    mov ecx, 00A16903h
    call [CreateSolidBrush]
    mov [hBrAccentHover], rax

    ; Word Navy (#185ABD -> BGR 0x00BD5A18)
    mov ecx, 00BD5A18h
    call [CreateSolidBrush]
    mov [hBrWordNavy], rax

    mov ecx, 00BD5A18h      ; Word Blue (#185ABD)
    call [CreateSolidBrush]
    mov [hBrBlue], rax

    ; Semantic Brushes
    mov ecx, 004AA316h
    call [CreateSolidBrush]
    mov [hBrGreen], rax

    mov ecx, 000C58EAh
    call [CreateSolidBrush]
    mov [hBrOrange], rax

    mov ecx, 0015CCFAh
    call [CreateSolidBrush]
    mov [hBrYellow], rax

    mov ecx, 002626DCh
    call [CreateSolidBrush]
    mov [hBrRed], rax

    mov ecx, 00FFFFFFh
    call [CreateSolidBrush]
    mov [hBrWhite], rax

    mov ecx, 00D4B606h      ; #06B6D4
    call [CreateSolidBrush]
    mov [hBrCyan], rax

    mov ecx, 00B8A394h      ; #94A3B8
    call [CreateSolidBrush]
    mov [hBrGray], rax

    mov ecx, 00FDE6BAh      ; #BAE6FD
    call [CreateSolidBrush]
    mov [hBrLightBlue], rax

    mov ecx, 008A3A1Eh      ; #1E3A8A
    call [CreateSolidBrush]
    mov [hBrDarkBlue], rax

    ; Pens
    xor ecx, ecx
    mov edx, 1
    mov r8d, 00E1D5CBh      ; #CBD5E1
    call [CreatePen]
    mov [hPenBorder], rax

    xor ecx, ecx
    mov edx, 1
    mov r8d, 00C78402h      ; #0284C7
    call [CreatePen]
    mov [hPenBorderHover], rax

    xor ecx, ecx
    mov edx, 1
    mov r8d, 00A16903h      ; #0369A1
    call [CreatePen]
    mov [hPenBorderPress], rax

    xor ecx, ecx
    mov edx, 1
    mov r8d, 00E1D5CBh      ; #CBD5E1
    call [CreatePen]
    mov [hPenPageBorder], rax

    xor ecx, ecx
    mov edx, 1
    mov r8d, 00B8A394h      ; #94A3B8
    call [CreatePen]
    mov [hPenPageShadow], rax

    xor ecx, ecx
    mov edx, 1
    mov r8d, 00BD5A18h      ; #185ABD
    call [CreatePen]
    mov [hPenBlue], rax

    xor ecx, ecx
    mov edx, 1
    mov r8d, 004AA316h      ; #16A34A
    call [CreatePen]
    mov [hPenGreen], rax

    xor ecx, ecx
    mov edx, 1
    mov r8d, 000C58EAh      ; #EA580C
    call [CreatePen]
    mov [hPenOrange], rax

    xor ecx, ecx
    mov edx, 1
    mov r8d, 002626DCh      ; #DC2626
    call [CreatePen]
    mov [hPenRed], rax

    xor ecx, ecx
    mov edx, 1
    mov r8d, 0015CCFAh      ; #FACC15
    call [CreatePen]
    mov [hPenYellow], rax

    xor ecx, ecx
    mov edx, 1
    mov r8d, 003B291Eh      ; #1E293B
    call [CreatePen]
    mov [hPenDark], rax

    xor ecx, ecx
    mov edx, 2
    mov r8d, 003B291Eh      ; #1E293B width=2
    call [CreatePen]
    mov [hPenDark2], rax

    xor ecx, ecx
    mov edx, 1
    mov r8d, 00FFFFFFh
    call [CreatePen]
    mov [hPenWhite], rax

    mov ecx, 5              ; PS_NULL = 5
    xor edx, edx
    xor r8d, r8d
    call [CreatePen]
    mov [hPenNull], rax

    xor ecx, ecx
    mov edx, 1
    mov r8d, 00C78402h      ; #0284C7
    call [CreatePen]
    mov [hPenAccentBlue], rax

    xor ecx, ecx
    mov edx, 2
    mov r8d, 00C78402h      ; #0284C7 width=2
    call [CreatePen]
    mov [hPenAccentBlue2], rax

    xor ecx, ecx
    mov edx, 1
    mov r8d, 008B7464h      ; #64748B (ruler half-cm tick)
    call [CreatePen]
    mov [hPenRulerTick], rax

    xor ecx, ecx
    mov edx, 1
    mov r8d, 00695547h      ; #475569 (ruler indent marker outline)
    call [CreatePen]
    mov [hPenRulerMarker], rax

    ; Symbol Font (Segoe UI Symbol 14px for math glyphs)
    sub rsp, 70h
    mov ecx, -14            ; 14px height
    xor edx, edx
    xor r8d, r8d
    xor r9d, r9d
    mov dword [rsp+20h], 400        ; FW_NORMAL
    mov dword [rsp+28h], 0
    mov dword [rsp+30h], 0
    mov dword [rsp+38h], 0
    mov dword [rsp+40h], 1          ; DEFAULT_CHARSET
    mov dword [rsp+48h], 0
    mov dword [rsp+50h], 0
    mov dword [rsp+58h], 5          ; CLEARTYPE_QUALITY
    mov dword [rsp+60h], 0
    lea rax, [font_symbol_name]
    mov [rsp+68h], rax
    call [CreateFontA]
    add rsp, 70h
    mov [hFontSymbol], rax

    ; Ruler Font (Segoe UI 11px for crisp centimeter numbers 1..17)
    sub rsp, 70h
    mov ecx, 11             ; 11px cell height (matches 7pt Segoe UI in Python)
    xor edx, edx
    xor r8d, r8d
    xor r9d, r9d
    mov dword [rsp+20h], 400        ; FW_NORMAL
    mov dword [rsp+28h], 0
    mov dword [rsp+30h], 0
    mov dword [rsp+38h], 0
    mov dword [rsp+40h], 1          ; DEFAULT_CHARSET
    mov dword [rsp+48h], 0
    mov dword [rsp+50h], 0
    mov dword [rsp+58h], 5          ; CLEARTYPE_QUALITY
    mov dword [rsp+60h], 0
    lea rax, [font_ui_name]
    mov [rsp+68h], rax
    call [CreateFontA]
    add rsp, 70h
    mov [hFontRuler], rax

    ; Load interactive sizing and arrow cursors
    xor ecx, ecx
    mov edx, 32644          ; IDC_SIZEWE
    call [LoadCursorA]
    mov [hCursorSizeWE], rax

    xor ecx, ecx
    mov edx, 32645          ; IDC_SIZENS
    call [LoadCursorA]
    mov [hCursorSizeNS], rax

    xor ecx, ecx
    mov edx, 32512          ; IDC_ARROW
    call [LoadCursorA]
    mov [hCursorArrow], rax

    leave
    ret


CleanupRibbonGdiResources:
    push rbp
    mov rbp, rsp
    sub rsp, 30h

    mov rcx, [hBrDeskBg]
    call [DeleteObject]
    mov rcx, [hBrPageBg]
    call [DeleteObject]
    mov rcx, [hBrRulerBg]
    call [DeleteObject]
    mov rcx, [hBrRulerMargin]
    call [DeleteObject]
    mov rcx, [hBrBtnFace]
    call [DeleteObject]
    mov rcx, [hBrBtnHover]
    call [DeleteObject]
    mov rcx, [hBrBtnPress]
    call [DeleteObject]
    mov rcx, [hBrAccentBlue]
    call [DeleteObject]
    mov rcx, [hBrAccentHover]
    call [DeleteObject]
    mov rcx, [hBrWordNavy]
    call [DeleteObject]
    mov rcx, [hBrBlue]
    call [DeleteObject]
    mov rcx, [hBrGreen]
    call [DeleteObject]
    mov rcx, [hBrOrange]
    call [DeleteObject]
    mov rcx, [hBrYellow]
    call [DeleteObject]
    mov rcx, [hBrRed]
    call [DeleteObject]
    mov rcx, [hBrWhite]
    call [DeleteObject]
    mov rcx, [hBrCyan]
    call [DeleteObject]
    mov rcx, [hBrGray]
    call [DeleteObject]
    mov rcx, [hBrLightBlue]
    call [DeleteObject]
    mov rcx, [hBrDarkBlue]
    call [DeleteObject]

    mov rcx, [hPenBorder]
    call [DeleteObject]
    mov rcx, [hPenBorderHover]
    call [DeleteObject]
    mov rcx, [hPenBorderPress]
    call [DeleteObject]
    mov rcx, [hPenPageBorder]
    call [DeleteObject]
    mov rcx, [hPenPageShadow]
    call [DeleteObject]
    mov rcx, [hPenRulerTick]
    call [DeleteObject]
    mov rcx, [hPenRulerMarker]
    call [DeleteObject]
    mov rcx, [hPenBlue]
    call [DeleteObject]
    mov rcx, [hPenGreen]
    call [DeleteObject]
    mov rcx, [hPenOrange]
    call [DeleteObject]
    mov rcx, [hPenRed]
    call [DeleteObject]
    mov rcx, [hPenYellow]
    call [DeleteObject]
    mov rcx, [hPenDark]
    call [DeleteObject]
    mov rcx, [hPenDark2]
    call [DeleteObject]
    mov rcx, [hPenWhite]
    call [DeleteObject]
    mov rcx, [hPenNull]
    call [DeleteObject]
    mov rcx, [hPenAccentBlue]
    call [DeleteObject]
    mov rcx, [hPenAccentBlue2]
    call [DeleteObject]

    mov rcx, [hFontSymbol]
    test rcx, rcx
    jz @f
    call [DeleteObject]
    mov qword [hFontSymbol], 0
@@:
    mov rcx, [hFontRuler]
    test rcx, rcx
    jz @f
    call [DeleteObject]
    mov qword [hFontRuler], 0
@@:

    leave
    ret


; =============================================================================
; DrawRibbonOwnerItem
; Handles WM_DRAWITEM for both the Horizontal Ruler (ID_RULER_BAR) and all
; owner-drawn Word 365 Ribbon buttons.
; Input: RSI = LPDRAWITEMSTRUCT
; =============================================================================
DrawRibbonOwnerItem:
    push rbp
    mov rbp, rsp
    sub rsp, 0B0h
    mov [rbp-08h], rbx
    mov [rbp-10h], r12
    mov [rbp-18h], r13
    mov [rbp-20h], r14
    mov [rbp-28h], r15
    mov [rbp-30h], rsi

    mov r12, [rsi+32]       ; r12 = hDC
    mov r13d, [rsi+4]       ; r13d = CtlID
    mov r14d, [rsi+16]      ; r14d = itemState
    mov r15, [rsi+24]       ; r15 = hwndItem

    cmp r13d, ID_RULER_BAR
    je .draw_ruler

    ; Copy rcItem
    mov eax, [rsi+40]
    mov [rbp-40h], eax      ; left
    mov [rcGlyphTemp], eax
    mov eax, [rsi+44]
    mov [rbp-44h], eax      ; top
    mov [rcGlyphTemp+4], eax
    mov eax, [rsi+48]
    mov [rbp-48h], eax      ; right
    mov [rcGlyphTemp+8], eax
    mov eax, [rsi+52]
    mov [rbp-4Ch], eax      ; bottom
    mov [rcGlyphTemp+12], eax

    ; Width & Height
    mov eax, [rbp-48h]
    sub eax, [rbp-40h]
    mov [rbp-50h], eax      ; width
    mov eax, [rbp-4Ch]
    sub eax, [rbp-44h]
    mov [rbp-54h], eax      ; height

    ; Default text color: Slate #1E293B
    mov dword [rbp-38h], 003B291Eh

    ; Determine button style class:
    ; Primary Blue Accent buttons: ID_BTN_PASTE, ID_BTN_SEARCH_GO, ID_BTN_INS_TABLE, ID_BTN_REV_WORDCNT, ID_BTN_HELP_ASM
    cmp r13d, ID_BTN_PASTE
    je .btn_primary_blue
    cmp r13d, ID_BTN_SEARCH_GO
    je .btn_primary_blue
    cmp r13d, ID_BTN_INS_TABLE
    je .btn_primary_blue
    cmp r13d, ID_BTN_INS_EQUATION
    je .btn_primary_blue
    cmp r13d, ID_BTN_REV_WORDCNT
    je .btn_primary_blue
    cmp r13d, ID_BTN_HELP_ASM
    je .btn_primary_blue

    cmp r13d, ID_BTN_SAVE
    je .btn_save_green

    cmp r13d, ID_BTN_STYLE_NORM
    jb .btn_standard
    cmp r13d, ID_BTN_STYLE_H3
    jbe .btn_style_card

.btn_standard:
    cmp r13d, ID_BTN_PAINTER
    jne @f
    cmp dword [painter_active], 0
    jne .std_pressed_state
@@:
    test r14d, 1            ; ODS_SELECTED
    jz .std_not_pressed
.std_pressed_state:
    mov rcx, r12
    mov rdx, [hBrBtnPress]
    call [SelectObject]
    mov rcx, r12
    mov rdx, [hPenBorderPress]
    call [SelectObject]
    mov dword [rbp-38h], 00592E05h
    jmp .draw_surface

.std_not_pressed:
    test r14d, 40h          ; ODS_HOTLIGHT
    jz .std_normal
    mov rcx, r12
    mov rdx, [hBrBtnHover]
    call [SelectObject]
    mov rcx, r12
    mov rdx, [hPenBorderHover]
    call [SelectObject]
    mov dword [rbp-38h], 00A16903h
    jmp .draw_surface

.std_normal:
    mov rcx, r12
    mov rdx, [hBrBtnFace]
    call [SelectObject]
    mov rcx, r12
    mov rdx, [hPenBorder]
    call [SelectObject]
    mov dword [rbp-38h], 003B291Eh
    jmp .draw_surface

.btn_primary_blue:
    test r14d, 1
    jz @f
    mov rcx, r12
    mov rdx, [hBrAccentHover]
    call [SelectObject]
    mov rcx, r12
    mov rdx, [hPenBorderPress]
    call [SelectObject]
    mov dword [rbp-38h], 00FFFFFFh
    jmp .draw_surface
@@:
    mov rcx, r12
    mov rdx, [hBrAccentBlue]
    call [SelectObject]
    mov rcx, r12
    mov rdx, [hPenBorderHover]
    call [SelectObject]
    mov dword [rbp-38h], 00FFFFFFh
    jmp .draw_surface

.btn_save_green:
    mov rcx, r12
    mov rdx, [hBrWhite]
    test r14d, 1
    jz @f
    mov rdx, [hBrBtnPress]
@@:
    call [SelectObject]
    mov rcx, r12
    mov rdx, [hPenGreen]
    call [SelectObject]
    mov dword [rbp-38h], 00356812h
    jmp .draw_surface

.btn_style_card:
    mov rcx, r12
    mov rdx, [hBrWhite]
    test r14d, 1
    jz @f
    mov rdx, [hBrBtnHover]
@@:
    call [SelectObject]
    mov rcx, r12
    mov rdx, [hPenBorderHover]
    call [SelectObject]
    mov dword [rbp-38h], 00BD5A18h

.draw_surface:
    mov rcx, r12
    mov edx, [rbp-40h]
    mov r8d, [rbp-44h]
    mov r9d, [rbp-48h]
    mov eax, [rbp-4Ch]
    mov [rsp+20h], eax
    mov dword [rsp+28h], 5
    mov dword [rsp+30h], 5
    call [RoundRect]

    ; Icon center coordinates:
    cmp dword [rbp-54h], 45
    jl .btn_small_layout

    ; Tall button: cx = left + width/2, cy = top + 18
    mov eax, [rbp-50h]
    shr eax, 1
    add eax, [rbp-40h]
    mov ebx, eax            ; cx
    mov eax, [rbp-44h]
    add eax, 18
    mov edx, eax            ; cy
    jmp .icon_coords_ready

.btn_small_layout:
    cmp dword [rbp-50h], 34
    jg .btn_small_wide

    ; Small square button (width <= 34): centered
    mov eax, [rbp-50h]
    shr eax, 1
    add eax, [rbp-40h]
    mov ebx, eax            ; cx
    mov eax, [rbp-54h]
    shr eax, 1
    add eax, [rbp-44h]
    mov edx, eax            ; cy
    jmp .icon_coords_ready

.btn_small_wide:
    ; Small wide button (width > 34): icon on left
    mov eax, [rbp-40h]
    add eax, 11
    mov ebx, eax            ; cx
    mov eax, [rbp-54h]
    shr eax, 1
    add eax, [rbp-44h]
    mov edx, eax            ; cy

.icon_coords_ready:
    mov [rbp-58h], ebx      ; cx
    mov [rbp-5Ch], edx      ; cy

    ; Style Gallery Cards
    cmp r13d, ID_BTN_STYLE_NORM
    jb @f
    cmp r13d, ID_BTN_STYLE_H3
    jbe .ico_style_card
@@:
    cmp r13d, ID_BTN_BOLD
    je .ico_bold
    cmp r13d, ID_BTN_ITALIC
    je .ico_italic
    cmp r13d, ID_BTN_UNDERLINE
    je .ico_under
    cmp r13d, ID_BTN_STRIKE
    je .ico_strike
    cmp r13d, ID_BTN_FONT_COLOR
    je .ico_fcol
    cmp r13d, ID_BTN_HIGHLIGHT
    je .ico_high

    ; Tab 0 (Home)
    cmp r13d, ID_BTN_SAVE
    je .ico_save
    cmp r13d, ID_BTN_UNDO
    je .ico_undo
    cmp r13d, ID_BTN_REDO
    je .ico_redo
    cmp r13d, ID_BTN_PASTE
    je .ico_paste
    cmp r13d, ID_BTN_CUT
    je .ico_cut
    cmp r13d, ID_BTN_COPY
    je .ico_copy
    cmp r13d, ID_BTN_PAINTER
    je .ico_painter
    cmp r13d, ID_BTN_FONT_INC
    je .ico_font_inc
    cmp r13d, ID_BTN_FONT_DEC
    je .ico_font_dec
    cmp r13d, ID_BTN_CLEAR_FMT
    je .ico_clear_fmt
    cmp r13d, ID_BTN_BULLETS
    je .ico_bullets
    cmp r13d, ID_BTN_NUMBERING
    je .ico_numbering
    cmp r13d, ID_BTN_INDENT_DEC
    je .ico_indent_dec
    cmp r13d, ID_BTN_INDENT_INC
    je .ico_indent_inc
    cmp r13d, ID_BTN_LINE_SPACE
    je .ico_line_space
    cmp r13d, ID_BTN_ALIGN_LEFT
    je .ico_align_left
    cmp r13d, ID_BTN_ALIGN_CENTER
    je .ico_align_center
    cmp r13d, ID_BTN_ALIGN_RIGHT
    je .ico_align_right
    cmp r13d, ID_BTN_ALIGN_JUST
    je .ico_align_just
    cmp r13d, ID_BTN_FIND
    je .ico_find
    cmp r13d, ID_BTN_SEARCH_GO
    je .ico_search_go
    cmp r13d, ID_BTN_REPLACE
    je .ico_replace
    cmp r13d, ID_BTN_SELECT_ALL
    je .ico_select_all

    ; Tab 1 (Insert)
    cmp r13d, ID_BTN_INS_COVER
    je .ico_ins_cover
    cmp r13d, ID_BTN_INS_BLANK
    je .ico_ins_blank
    cmp r13d, ID_BTN_INS_BREAK
    je .ico_ins_break
    cmp r13d, ID_BTN_INS_TABLE
    je .ico_ins_table
    cmp r13d, ID_BTN_INS_PICTURE
    je .ico_ins_pic
    cmp r13d, ID_BTN_INS_SHAPES
    je .ico_ins_shape
    cmp r13d, ID_BTN_INS_LINK
    je .ico_ins_link
    cmp r13d, ID_BTN_INS_BOOKMARK
    je .ico_ins_bmk
    cmp r13d, ID_BTN_INS_HEADER
    je .ico_ins_hdr
    cmp r13d, ID_BTN_INS_FOOTER
    je .ico_ins_ftr
    cmp r13d, ID_BTN_INS_PAGENUM
    je .ico_ins_pgn
    cmp r13d, ID_BTN_INS_DATE
    je .ico_ins_date
    cmp r13d, ID_BTN_INS_SYMBOL
    je .ico_ins_sym
    cmp r13d, ID_BTN_INS_HRULE
    je .ico_ins_hrule
    cmp r13d, ID_BTN_INS_EQUATION
    je .ico_ins_equation

    ; Tab 2 (Layout)
    cmp r13d, ID_BTN_LAY_MARGINS
    je .ico_lay_margins
    cmp r13d, ID_BTN_LAY_ORIENT
    je .ico_lay_orient
    cmp r13d, ID_BTN_LAY_SIZE
    je .ico_lay_size
    cmp r13d, ID_BTN_LAY_COLS
    je .ico_lay_cols
    cmp r13d, ID_BTN_LAY_IND_L
    je .ico_lay_ind_l
    cmp r13d, ID_BTN_LAY_IND_R
    je .ico_lay_ind_r
    cmp r13d, ID_BTN_LAY_SPC_BEF
    je .ico_lay_spc_bef
    cmp r13d, ID_BTN_LAY_SPC_AFT
    je .ico_lay_spc_aft
    cmp r13d, ID_BTN_LAY_BG_WHITE
    je .ico_lay_bg_white
    cmp r13d, ID_BTN_LAY_BG_SEPIA
    je .ico_lay_bg_sepia
    cmp r13d, ID_BTN_LAY_BG_MINT
    je .ico_lay_bg_mint

    ; Tab 3 (References)
    cmp r13d, ID_BTN_REF_TOC
    je .ico_ref_toc
    cmp r13d, ID_BTN_REF_ADD_TXT
    je .ico_ref_add_txt
    cmp r13d, ID_BTN_REF_UPD_TOC
    je .ico_ref_upd_toc
    cmp r13d, ID_BTN_REF_FOOTNOTE
    je .ico_ref_fn
    cmp r13d, ID_BTN_REF_ENDNOTE
    je .ico_ref_en
    cmp r13d, ID_BTN_REF_CITE
    je .ico_ref_cite
    cmp r13d, ID_BTN_REF_BIBLIO
    je .ico_ref_biblio
    cmp r13d, ID_BTN_REF_CAPTION
    je .ico_ref_caption

    ; Tab 4 (Review)
    cmp r13d, ID_BTN_REV_SPELL
    je .ico_rev_spell
    cmp r13d, ID_BTN_REV_THESAUR
    je .ico_rev_thesaur
    cmp r13d, ID_BTN_REV_WORDCNT
    je .ico_rev_wordcnt
    cmp r13d, ID_BTN_REV_READ
    je .ico_rev_read
    cmp r13d, ID_BTN_REV_ACCESS
    je .ico_rev_access
    cmp r13d, ID_BTN_REV_NEW_CMT
    je .ico_rev_new_cmt
    cmp r13d, ID_BTN_REV_DEL_CMT
    je .ico_rev_del_cmt
    cmp r13d, ID_BTN_REV_TRACK
    je .ico_rev_track
    cmp r13d, ID_BTN_REV_ACCEPT
    je .ico_rev_accept

    ; Tab 5 (View)
    cmp r13d, ID_BTN_VIEW_READ
    je .ico_view_read
    cmp r13d, ID_BTN_VIEW_PRINT
    je .ico_view_print
    cmp r13d, ID_BTN_VIEW_WEB
    je .ico_view_web
    cmp r13d, ID_BTN_VIEW_RULER
    je .ico_view_ruler
    cmp r13d, ID_BTN_VIEW_NAVPANE
    je .ico_view_navpane
    cmp r13d, ID_BTN_VIEW_ZOOM_IN
    je .ico_view_zoom_in
    cmp r13d, ID_BTN_VIEW_ZOOM_OUT
    je .ico_view_zoom_out
    cmp r13d, ID_BTN_VIEW_ZOOM100
    je .ico_view_zoom100
    cmp r13d, ID_BTN_VIEW_PAGEW
    je .ico_view_pagew

    ; Tab 6 (Help)
    cmp r13d, ID_BTN_HELP_GUIDE
    je .ico_help_guide
    cmp r13d, ID_BTN_HELP_KEYS
    je .ico_help_keys
    cmp r13d, ID_BTN_HELP_ASM
    je .ico_help_asm
    cmp r13d, ID_BTN_HELP_DEMO
    je .ico_help_demo
    cmp r13d, ID_BTN_HELP_ABOUT
    je .ico_help_about

    jmp .render_label

; -----------------------------------------------------------------------------
; STYLE CARDS (Word 365 Style Gallery: Title Top, AaBbCc Bottom)
; -----------------------------------------------------------------------------
.ico_style_card:
    mov rcx, r15
    lea rdx, [szBtnText]
    mov r8d, 120
    call [GetWindowTextA]

    mov rcx, r12
    mov edx, TRANSPARENT
    call [SetBkMode]

    ; Top label: [left+2, top+3, right-2, top+18]
    mov eax, [rbp-40h]
    add eax, 2
    mov [rbp-70h], eax
    mov eax, [rbp-44h]
    add eax, 3
    mov [rbp-6Ch], eax
    mov eax, [rbp-48h]
    sub eax, 2
    mov [rbp-68h], eax
    mov eax, [rbp-44h]
    add eax, 18
    mov [rbp-64h], eax

    mov rcx, r12
    mov edx, 0064748Bh
    call [SetTextColor]

    mov rcx, r12
    mov rdx, [hFontSmall]
    call [SelectObject]

    mov rcx, r12
    lea rdx, [szBtnText]
    mov r8d, -1
    lea r9, [rbp-70h]
    mov dword [rsp+20h], DT_CENTER or DT_SINGLELINE or DT_NOPREFIX
    call [DrawTextA]

    ; Bottom preview text: "AaBbCc" at [left+2, top+19, right-2, bottom-3]
    mov eax, [rbp-40h]
    add eax, 2
    mov [rbp-70h], eax
    mov eax, [rbp-44h]
    add eax, 19
    mov [rbp-6Ch], eax
    mov eax, [rbp-48h]
    sub eax, 2
    mov [rbp-68h], eax
    mov eax, [rbp-4Ch]
    sub eax, 3
    mov [rbp-64h], eax

    mov edx, 00BD5A18h
    cmp r13d, ID_BTN_STYLE_NORM
    je @f
    cmp r13d, ID_BTN_STYLE_NOSP
    je @f
    jmp .style_color_set
@@:
    mov edx, 001E293Bh
.style_color_set:
    mov rcx, r12
    call [SetTextColor]

    mov rdx, [hFontBold]
    cmp r13d, ID_BTN_STYLE_H1
    je @f
    cmp r13d, ID_BTN_STYLE_H2
    je @f
    mov rdx, [hFontSmall]
@@:
    mov rcx, r12
    call [SelectObject]

    mov rcx, r12
    lea rdx, [szStylePreviewText]
    mov r8d, 6
    lea r9, [rbp-70h]
    mov dword [rsp+20h], DT_CENTER or DT_VCENTER or DT_SINGLELINE or DT_NOPREFIX
    call [DrawTextA]
    jmp .done_draw

; -----------------------------------------------------------------------------
; SMALL FONT STYLE BUTTONS (B, I, U, S)
; -----------------------------------------------------------------------------
.ico_bold:
.ico_italic:
.ico_under:
.ico_strike:
    mov rcx, r15
    lea rdx, [szBtnText]
    mov r8d, 120
    call [GetWindowTextA]

    mov rcx, r12
    mov edx, TRANSPARENT
    call [SetBkMode]

    mov rcx, r12
    mov edx, [rbp-38h]
    call [SetTextColor]

    mov rdx, [hFontSmall]
    cmp r13d, ID_BTN_BOLD
    je .ico_fnt_bold
    cmp r13d, ID_BTN_ITALIC
    je .ico_fnt_italic
    jmp .ico_fnt_apply
.ico_fnt_bold:
    mov rdx, [hFontBold]
    jmp .ico_fnt_apply
.ico_fnt_italic:
    mov rdx, [hFontItalic]
.ico_fnt_apply:
    mov rcx, r12
    call [SelectObject]

    mov eax, [rbp-40h]
    mov [rbp-70h], eax
    mov eax, [rbp-44h]
    mov [rbp-6Ch], eax
    mov eax, [rbp-48h]
    mov [rbp-68h], eax
    mov eax, [rbp-4Ch]
    mov [rbp-64h], eax

    mov rcx, r12
    lea rdx, [szBtnText]
    mov r8d, -1
    lea r9, [rbp-70h]
    mov dword [rsp+20h], DT_CENTER or DT_VCENTER or DT_SINGLELINE or DT_NOPREFIX
    call [DrawTextA]

    cmp r13d, ID_BTN_UNDERLINE
    jne @f
    mov rcx, r12
    mov rdx, [hPenDark]
    call [SelectObject]
    mov rcx, r12
    mov edx, [rbp-58h]
    sub edx, 6
    mov eax, [rbp-5Ch]
    lea r8d, [eax+6]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    mov edx, [rbp-58h]
    add edx, 6
    mov eax, [rbp-5Ch]
    lea r8d, [eax+6]
    call [LineTo]
@@:
    cmp r13d, ID_BTN_STRIKE
    jne .done_draw
    mov rcx, r12
    mov rdx, [hPenDark]
    call [SelectObject]
    mov rcx, r12
    mov edx, [rbp-58h]
    sub edx, 6
    mov r8d, [rbp-5Ch]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    mov edx, [rbp-58h]
    add edx, 6
    mov r8d, [rbp-5Ch]
    call [LineTo]
    jmp .done_draw

.ico_fcol:
    mov rcx, r12
    mov edx, TRANSPARENT
    call [SetBkMode]
    mov rcx, r12
    mov edx, 001E293Bh
    call [SetTextColor]
    mov rcx, r12
    mov rdx, [hFontBold]
    call [SelectObject]

    mov eax, [rbp-40h]
    mov [rbp-70h], eax
    mov eax, [rbp-44h]
    mov [rbp-6Ch], eax
    mov eax, [rbp-48h]
    mov [rbp-68h], eax
    mov eax, [rbp-4Ch]
    sub eax, 6
    mov [rbp-64h], eax

    mov rcx, r12
    lea rdx, [szGlyphA]
    mov r8d, 1
    lea r9, [rbp-70h]
    mov dword [rsp+20h], DT_CENTER or DT_VCENTER or DT_SINGLELINE or DT_NOPREFIX
    call [DrawTextA]

    mov rcx, r12
    mov rdx, [hBrRed]
    call [SelectObject]
    mov rcx, r12
    mov rdx, [hPenRed]
    call [SelectObject]
    mov rcx, r12
    mov edx, [rbp-40h]
    add edx, 5
    mov r8d, [rbp-4Ch]
    sub r8d, 6
    mov r9d, [rbp-48h]
    sub r9d, 5
    mov eax, [rbp-4Ch]
    sub eax, 3
    mov dword [rsp+20h], eax
    call [Rectangle]
    jmp .done_draw

.ico_high:
    mov rcx, r12
    mov edx, TRANSPARENT
    call [SetBkMode]
    mov rcx, r12
    mov edx, 001E293Bh
    call [SetTextColor]
    mov rcx, r12
    mov rdx, [hFontSmall]
    call [SelectObject]

    mov eax, [rbp-40h]
    mov [rbp-70h], eax
    mov eax, [rbp-44h]
    mov [rbp-6Ch], eax
    mov eax, [rbp-48h]
    mov [rbp-68h], eax
    mov eax, [rbp-4Ch]
    sub eax, 6
    mov [rbp-64h], eax

    mov rcx, r12
    lea rdx, [szGlyphAB]
    mov r8d, 2
    lea r9, [rbp-70h]
    mov dword [rsp+20h], DT_CENTER or DT_VCENTER or DT_SINGLELINE or DT_NOPREFIX
    call [DrawTextA]

    mov rcx, r12
    mov rdx, [hBrYellow]
    call [SelectObject]
    mov rcx, r12
    mov rdx, [hPenOrange]
    call [SelectObject]
    mov rcx, r12
    mov edx, [rbp-40h]
    add edx, 5
    mov r8d, [rbp-4Ch]
    sub r8d, 6
    mov r9d, [rbp-48h]
    sub r9d, 5
    mov eax, [rbp-4Ch]
    sub eax, 3
    mov dword [rsp+20h], eax
    call [Rectangle]
    jmp .done_draw

; -----------------------------------------------------------------------------
; TAB 0: HOME ICONS
; -----------------------------------------------------------------------------
.ico_save:
    mov rdx, [hBrGreen]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenGreen]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-6]
    lea r9d, [ebx+6]
    lea eax, [eax+6]
    mov [rsp+20h], eax
    call [Rectangle]
    mov rdx, [hBrWhite]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenWhite]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-4]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-6]
    lea r9d, [ebx+2]
    lea eax, [eax-2]
    mov [rsp+20h], eax
    call [Rectangle]
    mov rcx, r12
    lea edx, [ebx-4]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+1]
    lea r9d, [ebx+4]
    lea eax, [eax+5]
    mov [rsp+20h], eax
    call [Rectangle]
    jmp .render_label

.ico_undo:
    mov rdx, [hPenAccentBlue]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-5]
    mov r8d, [rbp-5Ch]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx-2]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-3]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx-5]
    mov r8d, [rbp-5Ch]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx-2]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+3]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx-4]
    mov r8d, [rbp-5Ch]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+2]
    mov r8d, [rbp-5Ch]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx+4]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+2]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx+4]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+4]
    call [LineTo]
    jmp .render_label

.ico_redo:
    mov rdx, [hPenAccentBlue]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx+5]
    mov r8d, [rbp-5Ch]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+2]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-3]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx+5]
    mov r8d, [rbp-5Ch]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+2]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+3]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx+4]
    mov r8d, [rbp-5Ch]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx-2]
    mov r8d, [rbp-5Ch]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx-4]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+2]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx-4]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+4]
    call [LineTo]
    jmp .render_label

.ico_paste:
    mov rdx, [hBrYellow]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenOrange]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-8]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-10]
    lea r9d, [ebx+8]
    lea eax, [eax+10]
    mov [rsp+20h], eax
    mov dword [rsp+28h], 2
    mov dword [rsp+30h], 2
    call [RoundRect]
    mov rdx, [hBrWhite]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenDark]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-7]
    lea r9d, [ebx+6]
    lea eax, [eax+8]
    mov [rsp+20h], eax
    call [Rectangle]
    mov rdx, [hBrGray]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-4]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-11]
    lea r9d, [ebx+4]
    lea eax, [eax-8]
    mov [rsp+20h], eax
    call [Rectangle]
    mov rdx, [hPenBlue]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-4]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-3]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+4]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-3]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx-4]
    mov eax, [rbp-5Ch]
    mov r8d, eax
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+4]
    mov eax, [rbp-5Ch]
    mov r8d, eax
    call [LineTo]
    jmp .render_label

.ico_cut:
    mov rdx, [hPenBlue]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-5]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-5]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+5]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+5]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx+5]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-5]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx-5]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+5]
    call [LineTo]
    jmp .render_label

.ico_copy:
    mov rdx, [hBrWhite]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenBlue]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-6]
    lea r9d, [ebx+2]
    lea eax, [eax+2]
    mov [rsp+20h], eax
    call [Rectangle]
    mov rcx, r12
    lea edx, [ebx-2]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-2]
    lea r9d, [ebx+6]
    lea eax, [eax+6]
    mov [rsp+20h], eax
    call [Rectangle]
    jmp .render_label

.ico_painter:
    mov rdx, [hBrYellow]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenOrange]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-5]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-6]
    lea r9d, [ebx+5]
    mov eax, [rbp-5Ch]
    mov [rsp+20h], eax
    call [Rectangle]
    mov rdx, [hBrBlue]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenBlue]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-2]
    mov eax, [rbp-5Ch]
    mov r8d, eax
    lea r9d, [ebx+2]
    lea eax, [eax+6]
    mov [rsp+20h], eax
    call [Rectangle]
    jmp .render_label

.ico_font_inc:
    mov rcx, r12
    mov edx, TRANSPARENT
    call [SetBkMode]
    mov rcx, r12
    mov edx, 001E293Bh
    call [SetTextColor]
    mov rcx, r12
    mov rdx, [hFontBold]
    call [SelectObject]
    mov eax, ebx
    sub eax, 10
    mov [rbp-70h], eax
    mov eax, [rbp-5Ch]
    sub eax, 8
    mov [rbp-6Ch], eax
    mov eax, ebx
    mov [rbp-68h], eax
    mov eax, [rbp-5Ch]
    add eax, 8
    mov [rbp-64h], eax
    mov rcx, r12
    lea rdx, [szGlyphA]
    mov r8d, 1
    lea r9, [rbp-70h]
    mov dword [rsp+20h], DT_CENTER or DT_VCENTER or DT_SINGLELINE or DT_NOPREFIX
    call [DrawTextA]
    mov rdx, [hPenGreen]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx+4]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+4]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+4]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-5]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx+1]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-2]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+4]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-5]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx+7]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-2]
    call [LineTo]
    jmp .done_draw

.ico_font_dec:
    mov rcx, r12
    mov edx, TRANSPARENT
    call [SetBkMode]
    mov rcx, r12
    mov edx, 001E293Bh
    call [SetTextColor]
    mov rcx, r12
    mov rdx, [hFontSmall]
    call [SelectObject]
    mov eax, ebx
    sub eax, 10
    mov [rbp-70h], eax
    mov eax, [rbp-5Ch]
    sub eax, 8
    mov [rbp-6Ch], eax
    mov eax, ebx
    mov [rbp-68h], eax
    mov eax, [rbp-5Ch]
    add eax, 8
    mov [rbp-64h], eax
    mov rcx, r12
    lea rdx, [szGlyphA]
    mov r8d, 1
    lea r9, [rbp-70h]
    mov dword [rsp+20h], DT_CENTER or DT_VCENTER or DT_SINGLELINE or DT_NOPREFIX
    call [DrawTextA]
    mov rdx, [hPenRed]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx+4]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-5]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+4]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+4]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx+1]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+1]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+4]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+4]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx+7]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+1]
    call [LineTo]
    jmp .done_draw

.ico_clear_fmt:
    mov rcx, r12
    mov edx, TRANSPARENT
    call [SetBkMode]
    mov rcx, r12
    mov edx, 001E293Bh
    call [SetTextColor]
    mov rcx, r12
    mov rdx, [hFontBold]
    call [SelectObject]
    mov eax, ebx
    sub eax, 10
    mov [rbp-70h], eax
    mov eax, [rbp-5Ch]
    sub eax, 8
    mov [rbp-6Ch], eax
    mov eax, ebx
    mov [rbp-68h], eax
    mov eax, [rbp-5Ch]
    add eax, 8
    mov [rbp-64h], eax
    mov rcx, r12
    lea rdx, [szGlyphA]
    mov r8d, 1
    lea r9, [rbp-70h]
    mov dword [rsp+20h], DT_CENTER or DT_VCENTER or DT_SINGLELINE or DT_NOPREFIX
    call [DrawTextA]
    mov rdx, [hBrRed]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenRed]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx+1]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+1]
    lea r9d, [ebx+8]
    lea eax, [eax+6]
    mov [rsp+20h], eax
    call [Rectangle]
    jmp .done_draw

.ico_bullets:
    mov rdx, [hBrAccentBlue]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenAccentBlue]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-5]
    lea r9d, [ebx-3]
    lea eax, [eax-2]
    mov [rsp+20h], eax
    call [Ellipse]
    mov rcx, r12
    lea edx, [ebx-6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-1]
    lea r9d, [ebx-3]
    lea eax, [eax+2]
    mov [rsp+20h], eax
    call [Ellipse]
    mov rcx, r12
    lea edx, [ebx-6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+3]
    lea r9d, [ebx-3]
    lea eax, [eax+6]
    mov [rsp+20h], eax
    call [Ellipse]
    mov rdx, [hPenDark]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    mov edx, ebx
    mov eax, [rbp-5Ch]
    lea r8d, [eax-4]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-4]
    call [LineTo]
    mov rcx, r12
    mov edx, ebx
    mov r8d, [rbp-5Ch]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+6]
    mov r8d, [rbp-5Ch]
    call [LineTo]
    mov rcx, r12
    mov edx, ebx
    mov eax, [rbp-5Ch]
    lea r8d, [eax+4]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+4]
    call [LineTo]
    jmp .render_label

.ico_numbering:
    mov rdx, [hPenBlue]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-5]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-5]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx-5]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-2]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx-5]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-1]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx-5]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+2]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx-5]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+3]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx-5]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+6]
    call [LineTo]
    mov rdx, [hPenDark]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-2]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-4]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-4]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx-2]
    mov r8d, [rbp-5Ch]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+6]
    mov r8d, [rbp-5Ch]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx-2]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+4]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+4]
    call [LineTo]
    jmp .render_label

.ico_indent_dec:
    mov rdx, [hPenAccentBlue]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-6]
    mov r8d, [rbp-5Ch]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx-2]
    mov r8d, [rbp-5Ch]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx-4]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-2]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx-6]
    mov r8d, [rbp-5Ch]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx-4]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+2]
    call [LineTo]
    mov rdx, [hPenDark]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    mov edx, ebx
    mov eax, [rbp-5Ch]
    lea r8d, [eax-4]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-4]
    call [LineTo]
    mov rcx, r12
    mov edx, ebx
    mov eax, [rbp-5Ch]
    lea r8d, [eax+4]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+4]
    call [LineTo]
    jmp .render_label

.ico_indent_inc:
    mov rdx, [hPenAccentBlue]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-2]
    mov r8d, [rbp-5Ch]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+2]
    mov r8d, [rbp-5Ch]
    call [LineTo]
    mov rcx, r12
    mov edx, ebx
    mov eax, [rbp-5Ch]
    lea r8d, [eax-2]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+2]
    mov r8d, [rbp-5Ch]
    call [LineTo]
    mov rcx, r12
    mov edx, ebx
    mov eax, [rbp-5Ch]
    lea r8d, [eax+2]
    call [LineTo]
    mov rdx, [hPenDark]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-4]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-4]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx-6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+4]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+4]
    call [LineTo]
    jmp .render_label

.ico_line_space:
    mov rdx, [hPenAccentBlue]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-5]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-5]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx-5]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+5]
    call [LineTo]
    mov rdx, [hPenDark]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-1]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-4]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-4]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx-1]
    mov r8d, [rbp-5Ch]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+6]
    mov r8d, [rbp-5Ch]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx-1]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+4]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+4]
    call [LineTo]
    jmp .render_label

.ico_align_left:
    mov rdx, [hPenDark]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-5]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-5]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx-6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-2]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+2]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-2]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx-6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+1]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+1]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx-6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+4]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    mov edx, ebx
    mov eax, [rbp-5Ch]
    lea r8d, [eax+4]
    call [LineTo]
    jmp .render_label

.ico_align_center:
    mov rdx, [hPenDark]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-5]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-5]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx-4]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-2]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+4]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-2]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx-6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+1]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+1]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx-3]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+4]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+3]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+4]
    call [LineTo]
    jmp .render_label

.ico_align_right:
    mov rdx, [hPenDark]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-5]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-5]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx-2]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-2]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-2]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx-6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+1]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+1]
    call [LineTo]
    mov rcx, r12
    mov edx, ebx
    mov eax, [rbp-5Ch]
    lea r8d, [eax+4]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+4]
    call [LineTo]
    jmp .render_label

.ico_align_just:
    mov rdx, [hPenDark]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-5]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-5]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx-6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-2]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-2]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx-6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+1]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+1]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx-6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+4]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+4]
    call [LineTo]
    jmp .render_label

.ico_find:
.ico_search_go:
    mov rdx, [hBrWhite]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenAccentBlue]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-6]
    lea r9d, [ebx+2]
    lea eax, [eax+2]
    mov [rsp+20h], eax
    call [Ellipse]
    mov rdx, [hPenDark]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx+1]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+1]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+6]
    call [LineTo]
    jmp .render_label

.ico_replace:
    mov rdx, [hBrWhite]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenBlue]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-5]
    mov r9d, ebx
    lea eax, [eax+1]
    mov [rsp+20h], eax
    call [Ellipse]
    mov rdx, [hPenGreen]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    mov edx, ebx
    mov eax, [rbp-5Ch]
    lea r8d, [eax+3]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+3]
    call [LineTo]
    jmp .render_label

.ico_select_all:
    mov rdx, [hBrLightBlue]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenBlue]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-6]
    lea r9d, [ebx+6]
    lea eax, [eax+6]
    mov [rsp+20h], eax
    call [Rectangle]
    jmp .render_label

; -----------------------------------------------------------------------------
; TAB 1: INSERT ICONS
; -----------------------------------------------------------------------------
.ico_ins_cover:
    mov rdx, [hBrWhite]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenDark]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-7]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-9]
    lea r9d, [ebx+7]
    lea eax, [eax+9]
    mov [rsp+20h], eax
    call [Rectangle]
    mov rdx, [hBrAccentBlue]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenAccentBlue]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-8]
    lea r9d, [ebx+6]
    lea eax, [eax-3]
    mov [rsp+20h], eax
    call [Rectangle]
    mov rdx, [hBrOrange]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenOrange]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-4]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-1]
    lea r9d, [ebx+4]
    lea eax, [eax+1]
    mov [rsp+20h], eax
    call [Rectangle]
    mov rdx, [hPenBorder]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-4]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+4]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+4]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+4]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx-4]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+7]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    mov edx, ebx
    mov eax, [rbp-5Ch]
    lea r8d, [eax+7]
    call [LineTo]
    jmp .render_label

.ico_ins_blank:
    mov rdx, [hBrWhite]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenBlue]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-8]
    lea r9d, [ebx+6]
    lea eax, [eax+8]
    mov [rsp+20h], eax
    call [Rectangle]
    mov rcx, r12
    lea edx, [ebx+2]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-8]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+2]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-4]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx+6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-4]
    call [LineTo]
    jmp .render_label

.ico_ins_break:
    mov rdx, [hBrWhite]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenDark]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-9]
    lea r9d, [ebx+6]
    lea eax, [eax-2]
    mov [rsp+20h], eax
    call [Rectangle]
    mov rcx, r12
    lea edx, [ebx-6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+2]
    lea r9d, [ebx+6]
    lea eax, [eax+9]
    mov [rsp+20h], eax
    call [Rectangle]
    mov rdx, [hPenRed]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-7]
    mov r8d, [rbp-5Ch]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+7]
    mov r8d, [rbp-5Ch]
    call [LineTo]
    jmp .render_label

.ico_ins_table:
    mov rdx, [hBrWhite]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenDark]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-8]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-7]
    lea r9d, [ebx+8]
    lea eax, [eax+7]
    mov [rsp+20h], eax
    call [Rectangle]
    mov rdx, [hBrAccentBlue]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenAccentBlue]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-8]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-7]
    lea r9d, [ebx+8]
    lea eax, [eax-2]
    mov [rsp+20h], eax
    call [Rectangle]
    mov rdx, [hPenBorder]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-8]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+2]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+8]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+2]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx-3]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-2]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx-3]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+7]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx+3]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-2]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+3]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+7]
    call [LineTo]
    jmp .render_label

.ico_ins_pic:
    mov rdx, [hBrCyan]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenDark]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-8]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-7]
    lea r9d, [ebx+8]
    lea eax, [eax+7]
    mov [rsp+20h], eax
    call [Rectangle]
    mov rdx, [hBrYellow]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenNull]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx+2]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-5]
    lea r9d, [ebx+6]
    lea eax, [eax-1]
    mov [rsp+20h], eax
    call [Ellipse]
    mov rdx, [hBrGreen]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-8]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+2]
    lea r9d, [ebx+8]
    lea eax, [eax+7]
    mov [rsp+20h], eax
    call [Rectangle]
    jmp .render_label

.ico_ins_shape:
    mov rdx, [hBrAccentBlue]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenAccentBlue]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-2]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-2]
    lea r9d, [ebx+7]
    lea eax, [eax+6]
    mov [rsp+20h], eax
    call [Rectangle]
    mov rdx, [hBrOrange]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenOrange]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-7]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-6]
    lea r9d, [ebx+2]
    lea eax, [eax+3]
    mov [rsp+20h], eax
    call [Ellipse]
    jmp .render_label

.ico_ins_link:
    mov rdx, [hPenAccentBlue]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hBrWhite]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-3]
    lea r9d, [ebx]
    lea eax, [eax+3]
    mov [rsp+20h], eax
    mov dword [rsp+28h], 2
    mov dword [rsp+30h], 2
    call [RoundRect]
    mov rcx, r12
    mov edx, ebx
    mov eax, [rbp-5Ch]
    lea r8d, [eax-3]
    lea r9d, [ebx+6]
    lea eax, [eax+3]
    mov [rsp+20h], eax
    mov dword [rsp+28h], 2
    mov dword [rsp+30h], 2
    call [RoundRect]
    jmp .render_label

.ico_ins_bmk:
    mov rdx, [hBrAccentBlue]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenAccentBlue]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-4]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-8]
    lea r9d, [ebx+4]
    lea eax, [eax+6]
    mov [rsp+20h], eax
    call [Rectangle]
    mov rdx, [hPenWhite]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-4]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+6]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    mov edx, ebx
    mov eax, [rbp-5Ch]
    lea r8d, [eax+2]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx+4]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+6]
    call [LineTo]
    jmp .render_label

.ico_ins_hdr:
    mov rdx, [hBrWhite]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenDark]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-8]
    lea r9d, [ebx+6]
    lea eax, [eax+8]
    mov [rsp+20h], eax
    call [Rectangle]
    mov rdx, [hBrAccentBlue]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenAccentBlue]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-5]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-7]
    lea r9d, [ebx+5]
    lea eax, [eax-4]
    mov [rsp+20h], eax
    call [Rectangle]
    jmp .render_label

.ico_ins_ftr:
    mov rdx, [hBrWhite]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenDark]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-8]
    lea r9d, [ebx+6]
    lea eax, [eax+8]
    mov [rsp+20h], eax
    call [Rectangle]
    mov rdx, [hBrAccentBlue]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenAccentBlue]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-5]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+4]
    lea r9d, [ebx+5]
    lea eax, [eax+7]
    mov [rsp+20h], eax
    call [Rectangle]
    jmp .render_label

.ico_ins_pgn:
    mov rdx, [hBrWhite]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenDark]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-8]
    lea r9d, [ebx+6]
    lea eax, [eax+8]
    mov [rsp+20h], eax
    call [Rectangle]
    mov rdx, [hBrAccentBlue]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenAccentBlue]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-3]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+3]
    lea r9d, [ebx+3]
    lea eax, [eax+7]
    mov [rsp+20h], eax
    call [Rectangle]
    jmp .render_label

.ico_ins_date:
    mov rdx, [hBrWhite]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenDark]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-7]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-7]
    lea r9d, [ebx+7]
    lea eax, [eax+7]
    mov [rsp+20h], eax
    call [Rectangle]
    mov rdx, [hBrRed]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenRed]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-7]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-7]
    lea r9d, [ebx+7]
    lea eax, [eax-3]
    mov [rsp+20h], eax
    call [Rectangle]
    mov rdx, [hBrAccentBlue]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenNull]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-4]
    mov eax, [rbp-5Ch]
    lea r8d, [eax]
    lea r9d, [ebx-2]
    lea eax, [eax+2]
    mov [rsp+20h], eax
    call [Ellipse]
    mov rcx, r12
    lea edx, [ebx+2]
    mov eax, [rbp-5Ch]
    lea r8d, [eax]
    lea r9d, [ebx+4]
    lea eax, [eax+2]
    mov [rsp+20h], eax
    call [Ellipse]
    mov rcx, r12
    lea edx, [ebx-4]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+4]
    lea r9d, [ebx-2]
    lea eax, [eax+6]
    mov [rsp+20h], eax
    call [Ellipse]
    mov rcx, r12
    lea edx, [ebx+2]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+4]
    lea r9d, [ebx+4]
    lea eax, [eax+6]
    mov [rsp+20h], eax
    call [Ellipse]
    jmp .render_label

.ico_ins_sym:
    mov rdx, [hPenAccentBlue]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+4]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx-2]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+4]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx-5]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-2]
    call [LineTo]
    mov rcx, r12
    mov edx, ebx
    mov eax, [rbp-5Ch]
    lea r8d, [eax-6]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx+5]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-2]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx+2]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+4]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx+6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+4]
    call [LineTo]
    jmp .render_label

.ico_ins_hrule:
    mov rdx, [hPenBlue]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-7]
    mov r8d, [rbp-5Ch]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+7]
    mov r8d, [rbp-5Ch]
    call [LineTo]
    mov rdx, [hBrAccentBlue]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-2]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-2]
    lea r9d, [ebx+2]
    lea eax, [eax+2]
    mov [rsp+20h], eax
    call [Rectangle]
    jmp .render_label

.ico_ins_equation:
    mov rdx, [hPenAccentBlue2]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-7]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-6]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+7]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-6]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx-4]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-6]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx-4]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+6]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx+3]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-6]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+3]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+4]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx+6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+6]
    call [LineTo]
    jmp .render_label

; -----------------------------------------------------------------------------
; TAB 2: LAYOUT ICONS
; -----------------------------------------------------------------------------
.ico_lay_margins:
    mov rdx, [hBrWhite]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenDark]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-8]
    lea r9d, [ebx+6]
    lea eax, [eax+8]
    mov [rsp+20h], eax
    call [Rectangle]
    mov rdx, [hPenBlue]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-3]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-5]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx-3]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-2]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx+3]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-5]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+3]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-2]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx-3]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+5]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx-3]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+2]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx+3]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+5]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+3]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+2]
    call [LineTo]
    jmp .render_label

.ico_lay_orient:
    mov rdx, [hBrWhite]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenBlue]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-7]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-7]
    lea r9d, [ebx-1]
    lea eax, [eax+5]
    mov [rsp+20h], eax
    call [Rectangle]
    mov rdx, [hPenOrange]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-2]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-1]
    lea r9d, [ebx+7]
    lea eax, [eax+7]
    mov [rsp+20h], eax
    call [Rectangle]
    jmp .render_label

.ico_lay_size:
    mov rdx, [hBrWhite]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenDark]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-5]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-7]
    lea r9d, [ebx+5]
    lea eax, [eax+7]
    mov [rsp+20h], eax
    call [Rectangle]
    mov rdx, [hPenBlue]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-7]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-7]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx-7]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+7]
    call [LineTo]
    jmp .render_label

.ico_lay_cols:
    mov rdx, [hPenDark]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-5]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx-1]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-5]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx-6]
    mov r8d, [rbp-5Ch]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx-1]
    mov r8d, [rbp-5Ch]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx-6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+5]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx-1]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+5]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx+1]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-5]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-5]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx+1]
    mov r8d, [rbp-5Ch]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+6]
    mov r8d, [rbp-5Ch]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx+1]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+5]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+5]
    call [LineTo]
    jmp .render_label

.ico_lay_ind_l:
    mov rdx, [hPenDark]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-6]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx-6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+6]
    call [LineTo]
    mov rdx, [hPenBlue]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-4]
    mov r8d, [rbp-5Ch]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+5]
    mov r8d, [rbp-5Ch]
    call [LineTo]
    jmp .render_label

.ico_lay_ind_r:
    mov rdx, [hPenDark]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx+6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-6]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+6]
    call [LineTo]
    mov rdx, [hPenBlue]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx+4]
    mov r8d, [rbp-5Ch]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx-5]
    mov r8d, [rbp-5Ch]
    call [LineTo]
    jmp .render_label

.ico_lay_spc_bef:
    mov rdx, [hPenBlue]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    mov edx, ebx
    mov eax, [rbp-5Ch]
    lea r8d, [eax+4]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    mov edx, ebx
    mov eax, [rbp-5Ch]
    lea r8d, [eax-5]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx-3]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-2]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    mov edx, ebx
    mov eax, [rbp-5Ch]
    lea r8d, [eax-5]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx+3]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-2]
    call [LineTo]
    jmp .render_label

.ico_lay_spc_aft:
    mov rdx, [hPenBlue]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    mov edx, ebx
    mov eax, [rbp-5Ch]
    lea r8d, [eax-5]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    mov edx, ebx
    mov eax, [rbp-5Ch]
    lea r8d, [eax+4]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx-3]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+1]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    mov edx, ebx
    mov eax, [rbp-5Ch]
    lea r8d, [eax+4]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx+3]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+1]
    call [LineTo]
    jmp .render_label

.ico_lay_bg_white:
    mov rdx, [hBrWhite]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenBorder]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-7]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-7]
    lea r9d, [ebx+7]
    lea eax, [eax+7]
    mov [rsp+20h], eax
    call [Ellipse]
    jmp .render_label

.ico_lay_bg_sepia:
    mov rdx, [hBrYellow]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenOrange]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-7]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-7]
    lea r9d, [ebx+7]
    lea eax, [eax+7]
    mov [rsp+20h], eax
    call [Ellipse]
    jmp .render_label

.ico_lay_bg_mint:
    mov rdx, [hBrGreen]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenGreen]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-7]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-7]
    lea r9d, [ebx+7]
    lea eax, [eax+7]
    mov [rsp+20h], eax
    call [Ellipse]
    jmp .render_label

; -----------------------------------------------------------------------------
; TAB 3: REFERENCES ICONS
; -----------------------------------------------------------------------------
.ico_ref_toc:
    mov rdx, [hBrWhite]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenBlue]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-7]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-8]
    lea r9d, [ebx+7]
    lea eax, [eax+8]
    mov [rsp+20h], eax
    call [Rectangle]
    mov rdx, [hPenDark]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-4]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-4]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    mov edx, ebx
    mov eax, [rbp-5Ch]
    lea r8d, [eax-4]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx-4]
    mov r8d, [rbp-5Ch]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    mov edx, ebx
    mov r8d, [rbp-5Ch]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx-4]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+4]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    mov edx, ebx
    mov eax, [rbp-5Ch]
    lea r8d, [eax+4]
    call [LineTo]
    mov rdx, [hPenBlue]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx+3]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-4]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+4]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-4]
    call [LineTo]
    jmp .render_label

.ico_ref_add_txt:
    mov rdx, [hBrWhite]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenDark]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-8]
    lea r9d, [ebx+6]
    lea eax, [eax+8]
    mov [rsp+20h], eax
    call [Rectangle]
    mov rdx, [hBrGreen]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenGreen]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    mov edx, ebx
    mov eax, [rbp-5Ch]
    mov r8d, eax
    lea r9d, [ebx+7]
    lea eax, [eax+7]
    mov [rsp+20h], eax
    call [Ellipse]
    jmp .render_label

.ico_ref_upd_toc:
    mov rdx, [hBrWhite]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenDark]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-8]
    lea r9d, [ebx+6]
    lea eax, [eax+8]
    mov [rsp+20h], eax
    call [Rectangle]
    mov rdx, [hPenGreen]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    mov edx, ebx
    mov eax, [rbp-5Ch]
    lea r8d, [eax-4]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+4]
    mov r8d, [rbp-5Ch]
    call [LineTo]
    mov rcx, r12
    mov edx, ebx
    mov eax, [rbp-5Ch]
    lea r8d, [eax+4]
    call [LineTo]
    jmp .render_label

.ico_ref_fn:
    mov rdx, [hBrWhite]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenDark]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-8]
    lea r9d, [ebx+6]
    lea eax, [eax+8]
    mov [rsp+20h], eax
    call [Rectangle]
    mov rdx, [hPenAccentBlue]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-3]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+2]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx-3]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+6]
    call [LineTo]
    jmp .render_label

.ico_ref_en:
    mov rdx, [hBrWhite]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenDark]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-8]
    lea r9d, [ebx+6]
    lea eax, [eax+8]
    mov [rsp+20h], eax
    call [Rectangle]
    mov rdx, [hPenOrange]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx+2]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+2]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+2]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+6]
    call [LineTo]
    jmp .render_label

.ico_ref_cite:
    mov rdx, [hBrAccentBlue]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenAccentBlue]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-4]
    lea r9d, [ebx-2]
    mov eax, [rbp-5Ch]
    mov [rsp+20h], eax
    call [Ellipse]
    mov rcx, r12
    mov edx, ebx
    mov eax, [rbp-5Ch]
    lea r8d, [eax-4]
    lea r9d, [ebx+4]
    mov eax, [rbp-5Ch]
    mov [rsp+20h], eax
    call [Ellipse]
    jmp .render_label

.ico_ref_biblio:
    mov rdx, [hBrRed]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenRed]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-7]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+3]
    lea r9d, [ebx+7]
    lea eax, [eax+7]
    mov [rsp+20h], eax
    call [Rectangle]
    mov rdx, [hBrAccentBlue]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenAccentBlue]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-1]
    lea r9d, [ebx+6]
    lea eax, [eax+3]
    mov [rsp+20h], eax
    call [Rectangle]
    mov rdx, [hBrGreen]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenGreen]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-5]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-5]
    lea r9d, [ebx+5]
    lea eax, [eax-1]
    mov [rsp+20h], eax
    call [Rectangle]
    jmp .render_label

.ico_ref_caption:
    mov rdx, [hBrWhite]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenDark]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-7]
    lea r9d, [ebx+6]
    lea eax, [eax+1]
    mov [rsp+20h], eax
    call [Rectangle]
    mov rdx, [hBrAccentBlue]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenAccentBlue]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-4]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+3]
    lea r9d, [ebx+4]
    lea eax, [eax+6]
    mov [rsp+20h], eax
    call [Rectangle]
    jmp .render_label

; -----------------------------------------------------------------------------
; TAB 4: REVIEW ICONS
; -----------------------------------------------------------------------------
.ico_rev_spell:
    mov rcx, r12
    mov edx, TRANSPARENT
    call [SetBkMode]
    mov rcx, r12
    mov edx, 00185ABDh
    call [SetTextColor]
    mov rcx, r12
    mov rdx, [hFontBold]
    call [SelectObject]
    mov eax, ebx
    sub eax, 10
    mov [rbp-70h], eax
    mov eax, [rbp-5Ch]
    sub eax, 8
    mov [rbp-6Ch], eax
    mov eax, ebx
    add eax, 4
    mov [rbp-68h], eax
    mov eax, [rbp-5Ch]
    add eax, 4
    mov [rbp-64h], eax
    mov rcx, r12
    lea rdx, [szGlyphABC]
    mov r8d, 3
    lea r9, [rbp-70h]
    mov dword [rsp+20h], DT_CENTER or DT_VCENTER or DT_SINGLELINE or DT_NOPREFIX
    call [DrawTextA]
    mov rdx, [hPenGreen]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx+1]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+2]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+4]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+6]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx+8]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-2]
    call [LineTo]
    jmp .done_draw

.ico_rev_thesaur:
    mov rdx, [hBrWhite]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenDark]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-7]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-6]
    mov r9d, ebx
    lea eax, [eax+6]
    mov [rsp+20h], eax
    call [Rectangle]
    mov rcx, r12
    mov edx, ebx
    mov eax, [rbp-5Ch]
    lea r8d, [eax-6]
    lea r9d, [ebx+7]
    lea eax, [eax+6]
    mov [rsp+20h], eax
    call [Rectangle]
    jmp .render_label

.ico_rev_wordcnt:
    mov rdx, [hBrWhite]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenDark]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-8]
    lea r9d, [ebx+6]
    lea eax, [eax+8]
    mov [rsp+20h], eax
    call [Rectangle]
    mov rdx, [hPenAccentBlue]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-3]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-4]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+3]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-4]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx-3]
    mov r8d, [rbp-5Ch]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+3]
    mov r8d, [rbp-5Ch]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx-3]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+4]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+3]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+4]
    call [LineTo]
    jmp .render_label

.ico_rev_read:
    mov rdx, [hBrAccentBlue]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenAccentBlue]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-7]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-3]
    lea r9d, [ebx-3]
    lea eax, [eax+3]
    mov [rsp+20h], eax
    call [Rectangle]
    mov rdx, [hPenDark]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    mov edx, ebx
    mov eax, [rbp-5Ch]
    lea r8d, [eax-4]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+3]
    mov r8d, [rbp-5Ch]
    call [LineTo]
    mov rcx, r12
    mov edx, ebx
    mov eax, [rbp-5Ch]
    lea r8d, [eax+4]
    call [LineTo]
    jmp .render_label

.ico_rev_access:
    mov rdx, [hBrAccentBlue]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenNull]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-2]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-7]
    lea r9d, [ebx+2]
    lea eax, [eax-3]
    mov [rsp+20h], eax
    call [Ellipse]
    mov rdx, [hPenAccentBlue]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-1]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-1]
    call [LineTo]
    mov rcx, r12
    mov edx, ebx
    mov eax, [rbp-5Ch]
    lea r8d, [eax-1]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    mov edx, ebx
    mov eax, [rbp-5Ch]
    lea r8d, [eax+6]
    call [LineTo]
    jmp .render_label

.ico_rev_new_cmt:
    mov rdx, [hBrYellow]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenOrange]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-6]
    lea r9d, [ebx+6]
    lea eax, [eax+4]
    mov [rsp+20h], eax
    mov dword [rsp+28h], 3
    mov dword [rsp+30h], 3
    call [RoundRect]
    mov rdx, [hPenGreen]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    mov edx, ebx
    mov eax, [rbp-5Ch]
    lea r8d, [eax-4]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    mov edx, ebx
    mov eax, [rbp-5Ch]
    lea r8d, [eax+2]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx-3]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-1]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+3]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-1]
    call [LineTo]
    jmp .render_label

.ico_rev_del_cmt:
    mov rdx, [hBrWhite]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenDark]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-6]
    lea r9d, [ebx+6]
    lea eax, [eax+4]
    mov [rsp+20h], eax
    mov dword [rsp+28h], 3
    mov dword [rsp+30h], 3
    call [RoundRect]
    mov rdx, [hPenRed]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-3]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-4]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+3]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+2]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx+3]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-4]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx-3]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+2]
    call [LineTo]
    jmp .render_label

.ico_rev_track:
    mov rdx, [hPenRed]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-5]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    mov edx, ebx
    mov eax, [rbp-5Ch]
    lea r8d, [eax+2]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx-6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+5]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+5]
    call [LineTo]
    jmp .render_label

.ico_rev_accept:
    mov rdx, [hPenGreen]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-6]
    mov r8d, [rbp-5Ch]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx-3]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+4]
    call [LineTo]
    mov rcx, r12
    mov edx, ebx
    mov eax, [rbp-5Ch]
    lea r8d, [eax-4]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx-1]
    mov r8d, [rbp-5Ch]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+2]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+4]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx+6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-4]
    call [LineTo]
    jmp .render_label

; -----------------------------------------------------------------------------
; TAB 5: VIEW ICONS
; -----------------------------------------------------------------------------
.ico_view_read:
    mov rdx, [hBrWhite]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenBlue]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-7]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-6]
    mov r9d, ebx
    lea eax, [eax+6]
    mov [rsp+20h], eax
    call [Rectangle]
    mov rcx, r12
    mov edx, ebx
    mov eax, [rbp-5Ch]
    lea r8d, [eax-6]
    lea r9d, [ebx+7]
    lea eax, [eax+6]
    mov [rsp+20h], eax
    call [Rectangle]
    jmp .render_label

.ico_view_print:
    mov rdx, [hBrWhite]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenBlue]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-4]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-8]
    lea r9d, [ebx+4]
    mov eax, [rbp-5Ch]
    mov [rsp+20h], eax
    call [Rectangle]
    mov rdx, [hBrGray]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenDark]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-7]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-1]
    lea r9d, [ebx+7]
    lea eax, [eax+7]
    mov [rsp+20h], eax
    mov dword [rsp+28h], 2
    mov dword [rsp+30h], 2
    call [RoundRect]
    jmp .render_label

.ico_view_web:
    mov rdx, [hBrWhite]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenDark]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-7]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-6]
    lea r9d, [ebx+7]
    lea eax, [eax+6]
    mov [rsp+20h], eax
    call [Rectangle]
    mov rdx, [hBrAccentBlue]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenAccentBlue]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-7]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-6]
    lea r9d, [ebx+7]
    lea eax, [eax-2]
    mov [rsp+20h], eax
    call [Rectangle]
    jmp .render_label

.ico_view_ruler:
    mov rdx, [hBrWhite]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenDark]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-8]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-4]
    lea r9d, [ebx+8]
    lea eax, [eax+4]
    mov [rsp+20h], eax
    call [Rectangle]
    mov rdx, [hPenBlue]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-4]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-4]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx-4]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-1]
    call [LineTo]
    mov rcx, r12
    mov edx, ebx
    mov eax, [rbp-5Ch]
    lea r8d, [eax-4]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    mov edx, ebx
    mov eax, [rbp-5Ch]
    lea r8d, [eax+1]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx+4]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-4]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+4]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-1]
    call [LineTo]
    jmp .render_label

.ico_view_navpane:
    mov rdx, [hBrWhite]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenDark]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-7]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-6]
    lea r9d, [ebx+7]
    lea eax, [eax+6]
    mov [rsp+20h], eax
    call [Rectangle]
    mov rdx, [hBrAccentBlue]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenAccentBlue]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-7]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-6]
    lea r9d, [ebx-2]
    lea eax, [eax+6]
    mov [rsp+20h], eax
    call [Rectangle]
    jmp .render_label

.ico_view_zoom_in:
    mov rdx, [hBrWhite]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenAccentBlue]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-6]
    lea r9d, [ebx+2]
    lea eax, [eax+2]
    mov [rsp+20h], eax
    call [Ellipse]
    mov rdx, [hPenDark]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx+1]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+1]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+6]
    call [LineTo]
    mov rdx, [hPenAccentBlue]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-2]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-4]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx-2]
    mov r8d, [rbp-5Ch]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx-4]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-2]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    mov edx, ebx
    mov eax, [rbp-5Ch]
    lea r8d, [eax-2]
    call [LineTo]
    jmp .render_label

.ico_view_zoom_out:
    mov rdx, [hBrWhite]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenAccentBlue]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-6]
    lea r9d, [ebx+2]
    lea eax, [eax+2]
    mov [rsp+20h], eax
    call [Ellipse]
    mov rdx, [hPenDark]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx+1]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+1]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+6]
    call [LineTo]
    mov rdx, [hPenAccentBlue]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-4]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-2]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    mov edx, ebx
    mov eax, [rbp-5Ch]
    lea r8d, [eax-2]
    call [LineTo]
    jmp .render_label

.ico_view_zoom100:
    mov rdx, [hBrWhite]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenAccentBlue]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-7]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-7]
    lea r9d, [ebx+3]
    lea eax, [eax+3]
    mov [rsp+20h], eax
    call [Ellipse]
    mov rdx, [hPenDark]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx+2]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+2]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+7]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+7]
    call [LineTo]
    jmp .render_label

.ico_view_pagew:
    mov rdx, [hBrWhite]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenDark]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-4]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-6]
    lea r9d, [ebx+4]
    lea eax, [eax+6]
    mov [rsp+20h], eax
    call [Rectangle]
    mov rdx, [hPenBlue]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-8]
    mov r8d, [rbp-5Ch]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx-5]
    mov r8d, [rbp-5Ch]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx+5]
    mov r8d, [rbp-5Ch]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx+8]
    mov r8d, [rbp-5Ch]
    call [LineTo]
    jmp .render_label

; -----------------------------------------------------------------------------
; TAB 6: HELP ICONS
; -----------------------------------------------------------------------------
.ico_help_guide:
    mov rdx, [hBrWhite]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenBlue]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-7]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-6]
    lea r9d, [ebx+7]
    lea eax, [eax+6]
    mov [rsp+20h], eax
    call [Rectangle]
    mov rcx, r12
    mov edx, ebx
    mov eax, [rbp-5Ch]
    lea r8d, [eax-6]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    mov edx, ebx
    mov eax, [rbp-5Ch]
    lea r8d, [eax+6]
    call [LineTo]
    jmp .render_label

.ico_help_keys:
    mov rdx, [hBrWhite]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenDark]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-7]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-5]
    lea r9d, [ebx+7]
    lea eax, [eax+5]
    mov [rsp+20h], eax
    call [Rectangle]
    mov rdx, [hBrAccentBlue]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenAccentBlue]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-4]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+2]
    lea r9d, [ebx+4]
    lea eax, [eax+4]
    mov [rsp+20h], eax
    call [Rectangle]
    jmp .render_label

.ico_help_asm:
    mov rdx, [hBrDarkBlue]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenDark]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-6]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-6]
    lea r9d, [ebx+6]
    lea eax, [eax+6]
    mov [rsp+20h], eax
    call [Rectangle]
    mov rdx, [hPenOrange]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx+1]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-4]
    xor r9d, r9d
    call [MoveToEx]
    mov rcx, r12
    lea edx, [ebx-2]
    mov r8d, [rbp-5Ch]
    call [LineTo]
    mov rcx, r12
    mov edx, ebx
    mov r8d, [rbp-5Ch]
    call [LineTo]
    mov rcx, r12
    lea edx, [ebx-1]
    mov eax, [rbp-5Ch]
    lea r8d, [eax+4]
    call [LineTo]
    jmp .render_label

.ico_help_demo:
    mov rdx, [hBrYellow]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenOrange]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-7]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-4]
    lea r9d, [ebx+7]
    lea eax, [eax+6]
    mov [rsp+20h], eax
    call [Rectangle]
    mov rdx, [hBrWhite]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenDark]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-4]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-7]
    lea r9d, [ebx+4]
    mov eax, [rbp-5Ch]
    mov [rsp+20h], eax
    call [Rectangle]
    jmp .render_label

.ico_help_about:
    mov rdx, [hBrWordNavy]
    mov rcx, r12
    call [SelectObject]
    mov rdx, [hPenBlue]
    mov rcx, r12
    call [SelectObject]
    mov rcx, r12
    lea edx, [ebx-7]
    mov eax, [rbp-5Ch]
    lea r8d, [eax-7]
    lea r9d, [ebx+7]
    lea eax, [eax+7]
    mov [rsp+20h], eax
    mov dword [rsp+28h], 3
    mov dword [rsp+30h], 3
    call [RoundRect]
    mov rcx, r12
    mov edx, TRANSPARENT
    call [SetBkMode]
    mov rcx, r12
    mov edx, 00FFFFFFh
    call [SetTextColor]
    mov rcx, r12
    mov rdx, [hFontBold]
    call [SelectObject]
    mov eax, ebx
    sub eax, 6
    mov [rbp-70h], eax
    mov eax, [rbp-5Ch]
    sub eax, 6
    mov [rbp-6Ch], eax
    mov eax, ebx
    add eax, 6
    mov [rbp-68h], eax
    mov eax, [rbp-5Ch]
    add eax, 6
    mov [rbp-64h], eax
    mov rcx, r12
    lea rdx, [szGlyphW]
    mov r8d, 1
    lea r9, [rbp-70h]
    mov dword [rsp+20h], DT_CENTER or DT_VCENTER or DT_SINGLELINE or DT_NOPREFIX
    call [DrawTextA]
    jmp .done_draw

; -----------------------------------------------------------------------------
; TEXT LABEL RENDERING
; -----------------------------------------------------------------------------
.render_label:
    mov rcx, r15
    lea rdx, [szBtnText]
    mov r8d, 120
    call [GetWindowTextA]

    mov rcx, r12
    mov edx, TRANSPARENT
    call [SetBkMode]

    mov rcx, r12
    mov edx, [rbp-38h]
    call [SetTextColor]

    mov rdx, [hFontSmall]
    cmp r13d, ID_BTN_PASTE
    je .use_bold_lbl
    cmp r13d, ID_BTN_INS_TABLE
    je .use_bold_lbl
    cmp r13d, ID_BTN_INS_EQUATION
    je .use_bold_lbl
    cmp r13d, ID_BTN_REV_WORDCNT
    je .use_bold_lbl
    cmp r13d, ID_BTN_HELP_ASM
    je .use_bold_lbl
    jmp .fnt_lbl_apply
.use_bold_lbl:
    mov rdx, [hFontBold]
.fnt_lbl_apply:
    mov rcx, r12
    call [SelectObject]

    cmp dword [rbp-54h], 45
    jl .lbl_small_btn

    ; Tall button text: [left+2, top+34, right-2, bottom-2]
    mov eax, [rbp-40h]
    add eax, 2
    mov [rbp-70h], eax
    mov eax, [rbp-44h]
    add eax, 34
    mov [rbp-6Ch], eax
    mov eax, [rbp-48h]
    sub eax, 2
    mov [rbp-68h], eax
    mov eax, [rbp-4Ch]
    sub eax, 2
    mov [rbp-64h], eax

    mov rcx, r12
    lea rdx, [szBtnText]
    mov r8d, -1
    lea r9, [rbp-70h]
    mov dword [rsp+20h], DT_CENTER or DT_WORDBREAK or DT_NOPREFIX
    call [DrawTextA]
    jmp .done_draw

.lbl_small_btn:
    ; Small button text: [left+20, top, right-2, bottom]
    mov eax, [rbp-40h]
    add eax, 20
    mov [rbp-70h], eax
    mov eax, [rbp-44h]
    mov [rbp-6Ch], eax
    mov eax, [rbp-48h]
    sub eax, 2
    mov [rbp-68h], eax
    mov eax, [rbp-4Ch]
    mov [rbp-64h], eax

    mov rcx, r12
    lea rdx, [szBtnText]
    mov r8d, -1
    lea r9, [rbp-70h]
    mov dword [rsp+20h], DT_LEFT or DT_VCENTER or DT_SINGLELINE or DT_NOPREFIX
    call [DrawTextA]
    jmp .done_draw


; -----------------------------------------------------------------------------
; Custom Owner-Draw Horizontal Ruler Bar (Word 365 Authentic Centimeter Ruler)
; Matches Python HorizontalRuler: Tab-Stop box, shaded left/right margins,
; white active zone, quarter/half/whole cm ticks, 1..17 cm numbers, and
; 4 polygon/rectangle indent markers.
; -----------------------------------------------------------------------------
.draw_ruler:
    mov eax, [rsi+40]
    mov [rcGlyphTemp], eax
    mov eax, [rsi+44]
    mov [rcGlyphTemp+4], eax
    mov eax, [rsi+48]
    mov [rcGlyphTemp+8], eax
    mov eax, [rsi+52]
    mov [rcGlyphTemp+12], eax

    ; 1. Fill outer ruler bar with desk background (#F0F2F5)
    mov rcx, r12
    lea rdx, [rcGlyphTemp]
    mov r8, [hBrDeskBg]
    call [FillRect]

    ; 2. Draw Top-Left Tab-Stop Selector Box (x = 0..22, y = 2..22)
    mov rcx, r12
    mov rdx, [hBrRulerMargin]
    call [SelectObject]
    mov rcx, r12
    mov rdx, [hPenBorder]
    call [SelectObject]

    mov rcx, r12
    xor edx, edx            ; left = 0
    mov r8d, 2              ; top = 2
    mov r9d, 22             ; right = 22
    mov dword [rsp+20h], 22 ; bottom = 22
    call [Rectangle]

    ; Draw Left-Tab L-glyph inside selector box
    mov rcx, r12
    mov rdx, [hPenDark2]
    call [SelectObject]
    mov rcx, r12
    mov edx, 8
    mov r8d, 7
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 8
    mov r8d, 16
    call [LineTo]
    mov rcx, r12
    mov edx, 8
    mov r8d, 16
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 15
    mov r8d, 16
    call [LineTo]

    ; 3. Compute paper bounds on ruler (client X = window X - 4)
    mov eax, [page_rect_left]
    sub eax, 4
    cmp eax, 26
    jge @f
    mov eax, 26
@@:
    mov [rbp-60h], eax      ; x0 (page left on ruler)

    mov edx, [page_rect_right]
    sub edx, 4
    mov ecx, eax
    add ecx, 200
    cmp edx, ecx
    jg @f
    mov edx, eax
    add edx, 820
@@:
    mov [rbp-64h], edx      ; x1 (page right on ruler)

    ; Margin boundaries: lm_end = x0 + cur_margin_px, rm_start = x1 - cur_margin_px
    mov ecx, [cur_margin_px]
    add eax, ecx
    mov [rbp-68h], eax      ; lm_end
    sub edx, ecx
    mov [rbp-6Ch], edx      ; rm_start

    ; 4. Draw Left Margin shaded zone, Right Margin shaded zone, and White Active Text Zone
    mov rcx, r12
    mov rdx, [hBrRulerMargin]
    call [SelectObject]
    mov rcx, r12
    mov rdx, [hPenBorder]
    call [SelectObject]

    ; Left margin shaded box (x0 .. lm_end + 1)
    mov rcx, r12
    mov edx, [rbp-60h]
    mov r8d, 2
    mov r9d, [rbp-68h]
    inc r9d
    mov dword [rsp+20h], 22
    call [Rectangle]

    ; Right margin shaded box (rm_start .. x1)
    mov rcx, r12
    mov edx, [rbp-6Ch]
    mov r8d, 2
    mov r9d, [rbp-64h]
    mov dword [rsp+20h], 22
    call [Rectangle]

    ; Active white text zone (lm_end .. rm_start + 1)
    mov rcx, r12
    mov rdx, [hBrWhite]
    call [SelectObject]
    mov rcx, r12
    mov edx, [rbp-68h]
    mov r8d, 2
    mov r9d, [rbp-6Ch]
    inc r9d
    mov dword [rsp+20h], 22
    call [Rectangle]

    ; 5. Compute scaled centimeter pixels: cm_px = max(20, (38 * cur_zoom_pct) / 100)
    mov eax, [cur_zoom_pct]
    imul eax, 38
    xor edx, edx
    mov ecx, 100
    div ecx
    cmp eax, 20
    jge @f
    mov eax, 20
@@:
    mov [rbp-70h], eax      ; cm_px
    mov ecx, eax
    shr ecx, 1
    mov [rbp-74h], ecx      ; half_px = cm_px / 2
    mov ecx, eax
    shr ecx, 2
    mov [rbp-7Ch], ecx      ; q3_px = cm_px / 4
    mov edx, eax
    sub edx, ecx
    mov [rbp-78h], edx      ; q1_px = cm_px - (cm_px / 4)

    ; Setup typography for ruler numbers
    mov rcx, r12
    mov edx, TRANSPARENT
    call [SetBkMode]
    mov rcx, r12
    mov rdx, [hFontRuler]
    call [SelectObject]

    ; 6. Left Margin negative cm ticks & muted numbers
    ; First half-cm tick inside left margin (lm_end - half_px)
    mov ebx, [rbp-68h]
    sub ebx, [rbp-74h]
    mov eax, [rbp-60h]
    add eax, 2
    cmp ebx, eax
    jle .left_mrg_cm_init
    mov rcx, r12
    mov rdx, [hPenPageShadow]
    call [SelectObject]
    mov rcx, r12
    mov edx, ebx
    mov r8d, 2
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, ebx
    mov r8d, 7
    call [LineTo]

.left_mrg_cm_init:
    mov r14d, 1             ; neg_cm = 1
.left_mrg_cm_loop:
    mov eax, r14d
    imul eax, [rbp-70h]
    mov ebx, [rbp-68h]
    sub ebx, eax            ; x_neg = lm_end - neg_cm * cm_px
    mov eax, [rbp-60h]
    add eax, 4
    cmp ebx, eax
    jle .text_zone_cm_init

    ; Whole negative cm tick
    mov rcx, r12
    mov rdx, [hPenPageShadow]
    call [SelectObject]
    mov rcx, r12
    mov edx, ebx
    mov r8d, 2
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, ebx
    mov r8d, 8
    call [LineTo]

    ; Muted negative cm number (#64748B)
    mov rcx, r12
    mov edx, 008B7464h
    call [SetTextColor]
    mov ecx, r14d
    call FormatRulerCmNumber
    mov eax, ebx
    sub eax, 10
    mov [rcGlyphTemp], eax
    mov dword [rcGlyphTemp+4], 8
    mov eax, ebx
    add eax, 11
    mov [rcGlyphTemp+8], eax
    mov dword [rcGlyphTemp+12], 20
    mov rcx, r12
    lea rdx, [szRulerNumBuf]
    mov r8d, -1
    lea r9, [rcGlyphTemp]
    mov dword [rsp+20h], DT_CENTER or DT_VCENTER or DT_SINGLELINE or DT_NOPREFIX
    call [DrawTextA]

    ; Additional half-cm tick to the left of x_neg if inside left margin
    mov eax, ebx
    sub eax, [rbp-74h]
    mov ecx, [rbp-60h]
    add ecx, 2
    cmp eax, ecx
    jle @f
    mov ebx, eax
    mov rcx, r12
    mov edx, ebx
    mov r8d, 2
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, ebx
    mov r8d, 7
    call [LineTo]
@@:
    inc r14d
    jmp .left_mrg_cm_loop

    ; 7. Active Text Zone & Right Margin ticks and centimeter numbers (1..17+)
.text_zone_cm_init:
    mov r14d, 1             ; cm = 1
.text_zone_cm_loop:
    mov eax, r14d
    dec eax
    imul eax, [rbp-70h]
    add eax, [rbp-68h]      ; start of current cm interval
    mov ecx, [rbp-64h]
    sub ecx, 3
    cmp eax, ecx
    jge .draw_indent_markers

    mov eax, r14d
    imul eax, [rbp-70h]
    add eax, [rbp-68h]
    mov r15d, eax           ; r15d = x_pos = lm_end + cm * cm_px

    ; Quarter-cm tick (q1 = x_pos - q1_px)
    mov ebx, r15d
    sub ebx, [rbp-78h]
    mov eax, [rbp-68h]
    add eax, 2
    cmp ebx, eax
    jle .check_half_tick
    mov eax, [rbp-64h]
    sub eax, 2
    cmp ebx, eax
    jge .check_half_tick
    mov rcx, r12
    mov rdx, [hPenPageShadow]
    call [SelectObject]
    mov rcx, r12
    mov edx, ebx
    mov r8d, 2
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, ebx
    mov r8d, 6
    call [LineTo]

.check_half_tick:
    ; Half-cm tick (half = x_pos - half_px)
    mov ebx, r15d
    sub ebx, [rbp-74h]
    mov eax, [rbp-68h]
    add eax, 2
    cmp ebx, eax
    jle .check_q3_tick
    mov eax, [rbp-64h]
    sub eax, 2
    cmp ebx, eax
    jge .check_q3_tick
    mov rcx, r12
    mov rdx, [hPenRulerTick]
    call [SelectObject]
    mov rcx, r12
    mov edx, ebx
    mov r8d, 2
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, ebx
    mov r8d, 8
    call [LineTo]

.check_q3_tick:
    ; Three-quarter-cm tick (q3 = x_pos - q3_px)
    mov ebx, r15d
    sub ebx, [rbp-7Ch]
    mov eax, [rbp-68h]
    add eax, 2
    cmp ebx, eax
    jle .check_whole_cm
    mov eax, [rbp-64h]
    sub eax, 2
    cmp ebx, eax
    jge .check_whole_cm
    mov rcx, r12
    mov rdx, [hPenPageShadow]
    call [SelectObject]
    mov rcx, r12
    mov edx, ebx
    mov r8d, 2
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, ebx
    mov r8d, 6
    call [LineTo]

.check_whole_cm:
    ; Whole-cm tick & number at r15d
    mov eax, [rbp-6Ch]
    sub eax, 5
    cmp r15d, eax
    jge .check_right_margin_cm

    ; Inside active white text zone: crisp dark tick & number 1..17
    mov rcx, r12
    mov rdx, [hPenDark]
    call [SelectObject]
    mov rcx, r12
    mov edx, r15d
    mov r8d, 2
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, r15d
    mov r8d, 9
    call [LineTo]

    mov rcx, r12
    mov edx, 003B291Eh      ; #1E293B crisp slate
    call [SetTextColor]
    mov ecx, r14d
    call FormatRulerCmNumber
    mov eax, r15d
    sub eax, 10
    mov [rcGlyphTemp], eax
    mov dword [rcGlyphTemp+4], 8
    mov eax, r15d
    add eax, 11
    mov [rcGlyphTemp+8], eax
    mov dword [rcGlyphTemp+12], 20
    mov rcx, r12
    lea rdx, [szRulerNumBuf]
    mov r8d, -1
    lea r9, [rcGlyphTemp]
    mov dword [rsp+20h], DT_CENTER or DT_VCENTER or DT_SINGLELINE or DT_NOPREFIX
    call [DrawTextA]
    jmp .next_cm_iter

.check_right_margin_cm:
    ; If inside right margin (rm_start + 6 .. x1 - 5), draw muted tick
    mov eax, [rbp-64h]
    sub eax, 4
    cmp r15d, eax
    jge .next_cm_iter
    mov rcx, r12
    mov rdx, [hPenPageShadow]
    call [SelectObject]
    mov rcx, r12
    mov edx, r15d
    mov r8d, 2
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, r15d
    mov r8d, 8
    call [LineTo]

.next_cm_iter:
    inc r14d
    jmp .text_zone_cm_loop

    ; 8. Authentic Word 365 Indent Markers (#FFFFFF fill, #475569 border)
.draw_indent_markers:
    mov rcx, r12
    mov rdx, [hBrWhite]
    call [SelectObject]
    mov rcx, r12
    mov rdx, [hPenRulerMarker]
    call [SelectObject]

    mov ebx, [rbp-68h]      ; ix = lm_end + ruler_hanging_indent + ruler_first_line
    add ebx, [ruler_hanging_indent]
    add ebx, [ruler_first_line]

    ; (a) First-Line Indent: downward triangle (ix-5, 2) -> (ix+5, 2) -> (ix, 8)
    mov eax, ebx
    sub eax, 5
    mov [ptRulerPoly], eax
    mov dword [ptRulerPoly+4], 2
    mov eax, ebx
    add eax, 5
    mov [ptRulerPoly+8], eax
    mov dword [ptRulerPoly+12], 2
    mov [ptRulerPoly+16], ebx
    mov dword [ptRulerPoly+20], 8
    mov rcx, r12
    lea rdx, [ptRulerPoly]
    mov r8d, 3
    call [Polygon]

    mov ebx, [rbp-68h]      ; ebx = lm_end + ruler_hanging_indent (hanging indent & base anchor)
    add ebx, [ruler_hanging_indent]

    ; (b) Hanging Indent: upward triangle (hx, 11) -> (hx-5, 17) -> (hx+5, 17)
    mov [ptRulerPoly], ebx
    mov dword [ptRulerPoly+4], 11
    mov eax, ebx
    sub eax, 5
    mov [ptRulerPoly+8], eax
    mov dword [ptRulerPoly+12], 17
    mov eax, ebx
    add eax, 5
    mov [ptRulerPoly+16], eax
    mov dword [ptRulerPoly+20], 17
    mov rcx, r12
    lea rdx, [ptRulerPoly]
    mov r8d, 3
    call [Polygon]

    ; (c) Left Indent Base: small rectangle (hx-5, 17) .. (hx+6, 21)
    mov rcx, r12
    mov edx, ebx
    sub edx, 5
    mov r8d, 17
    mov r9d, ebx
    add r9d, 6
    mov dword [rsp+20h], 21
    call [Rectangle]

    ; (d) Right Indent Marker: upward triangle at rx = rm_start
    mov ebx, [rbp-6Ch]      ; rx = rm_start
    mov [ptRulerPoly], ebx
    mov dword [ptRulerPoly+4], 11
    mov eax, ebx
    sub eax, 5
    mov [ptRulerPoly+8], eax
    mov dword [ptRulerPoly+12], 17
    mov eax, ebx
    add eax, 5
    mov [ptRulerPoly+16], eax
    mov dword [ptRulerPoly+20], 17
    mov rcx, r12
    lea rdx, [ptRulerPoly]
    mov r8d, 3
    call [Polygon]

.done_draw:
    mov rbx, [rbp-08h]
    mov r12, [rbp-10h]
    mov r13, [rbp-18h]
    mov r14, [rbp-20h]
    mov r15, [rbp-28h]
    mov rsi, [rbp-30h]
    leave
    ret


; =============================================================================
; FormatRulerCmNumber
; Formats a 1-or-2 digit centimeter number (ECX = 1..99) into szRulerNumBuf.
; =============================================================================
FormatRulerCmNumber:
    mov eax, ecx
    cmp eax, 10
    jb .single_digit
    xor edx, edx
    mov ecx, 10
    div ecx
    add al, '0'
    add dl, '0'
    mov [szRulerNumBuf], al
    mov [szRulerNumBuf+1], dl
    mov byte [szRulerNumBuf+2], 0
    mov eax, 2
    ret
.single_digit:
    add al, '0'
    mov [szRulerNumBuf], al
    mov byte [szRulerNumBuf+1], 0
    mov eax, 1
    ret


; =============================================================================
; DrawVerticalRuler
; Renders the Word 365 Vertical Centimeter Ruler along the left side of the
; document workspace (x = 4..26, y = 146 .. page_rect_bottom).
; Directly touches the horizontal ruler tab box (y = 146).
; Input: RCX = hDC
; =============================================================================
DrawVerticalRuler:
    push rbp
    mov rbp, rsp
    sub rsp, 80h
    mov [rbp-08h], rbx
    mov [rbp-10h], r12
    mov [rbp-18h], r13
    mov [rbp-20h], r14
    mov [rbp-28h], r15

    mov r12, rcx            ; r12 = hDC

    mov eax, 146
    mov [rbp-30h], eax      ; y0 = 146 (top of workspace right below hRulerBar)
    mov edx, [page_rect_bottom]
    mov [rbp-34h], edx      ; y1 = page_rect_bottom

    mov ecx, eax
    add ecx, 60
    cmp edx, ecx
    jle .vr_done

    ; Compute scaled top margin end: tm_end = page_rect_top + (cur_top_margin_px * cur_zoom_pct) / 100
    mov eax, [cur_zoom_pct]
    imul eax, [cur_top_margin_px]
    xor edx, edx
    mov ecx, 100
    div ecx
    cmp eax, 20
    jge @f
    mov eax, 20
@@:
    add eax, [page_rect_top]
    mov [rbp-38h], eax      ; tm_end = page_rect_top + tm_px

    ; Compute scaled cm_px = max(20, (38 * cur_zoom_pct) / 100)
    mov eax, [cur_zoom_pct]
    imul eax, 38
    xor edx, edx
    mov ecx, 100
    div ecx
    cmp eax, 20
    jge @f
    mov eax, 20
@@:
    mov [rbp-3Ch], eax      ; cm_px
    mov ecx, eax
    shr ecx, 1
    mov [rbp-40h], ecx      ; half_px
    mov ecx, eax
    shr ecx, 2
    mov [rbp-48h], ecx      ; q3_px
    mov edx, eax
    sub edx, ecx
    mov [rbp-44h], edx      ; q1_px

    ; 1. Draw Top Margin shaded band (x = 4..26, y = y0 .. tm_end + 1)
    mov rcx, r12
    mov rdx, [hBrRulerMargin]
    call [SelectObject]
    mov rcx, r12
    mov rdx, [hPenBorder]
    call [SelectObject]
    mov rcx, r12
    mov edx, 4
    mov r8d, [rbp-30h]
    mov r9d, 26
    mov eax, [rbp-38h]
    inc eax
    mov [rsp+20h], eax
    call [Rectangle]

    ; 2. Draw White Active Vertical Track (x = 4..26, y = tm_end .. y1)
    mov rcx, r12
    mov rdx, [hBrWhite]
    call [SelectObject]
    mov rcx, r12
    mov edx, 4
    mov r8d, [rbp-38h]
    mov r9d, 26
    mov eax, [rbp-34h]
    mov [rsp+20h], eax
    call [Rectangle]

    ; Setup typography
    mov rcx, r12
    mov edx, TRANSPARENT
    call [SetBkMode]
    mov rcx, r12
    mov rdx, [hFontRuler]
    call [SelectObject]

    ; 3. Top Margin minor ticks
    mov ebx, [rbp-38h]
    sub ebx, [rbp-40h]      ; tm_end - half_px
    mov eax, [rbp-30h]
    add eax, 2
    cmp ebx, eax
    jle .vr_top_cm1
    mov rcx, r12
    mov rdx, [hPenPageShadow]
    call [SelectObject]
    mov rcx, r12
    mov edx, 5
    mov r8d, ebx
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 9
    mov r8d, ebx
    call [LineTo]

.vr_top_cm1:
    mov ebx, [rbp-38h]
    sub ebx, [rbp-3Ch]      ; tm_end - cm_px
    mov eax, [rbp-30h]
    add eax, 4
    cmp ebx, eax
    jle .vr_body_init
    mov rcx, r12
    mov rdx, [hPenPageShadow]
    call [SelectObject]
    mov rcx, r12
    mov edx, 5
    mov r8d, ebx
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 10
    mov r8d, ebx
    call [LineTo]

    ; 4. Active Vertical Ruler body: ticks & centimeter numbers 1..17+
.vr_body_init:
    mov r14d, 1             ; cm = 1
.vr_body_loop:
    mov eax, r14d
    dec eax
    imul eax, [rbp-3Ch]
    add eax, [rbp-38h]
    mov ecx, [rbp-34h]
    sub ecx, 3
    cmp eax, ecx
    jge .vr_done

    mov eax, r14d
    imul eax, [rbp-3Ch]
    add eax, [rbp-38h]
    mov r15d, eax           ; y_pos = tm_end + cm * cm_px

    ; Quarter-cm tick (q1 = y_pos - q1_px)
    mov ebx, r15d
    sub ebx, [rbp-44h]
    mov eax, [rbp-38h]
    add eax, 2
    cmp ebx, eax
    jle .vr_check_half
    mov eax, [rbp-34h]
    sub eax, 2
    cmp ebx, eax
    jge .vr_check_half
    mov rcx, r12
    mov rdx, [hPenPageShadow]
    call [SelectObject]
    mov rcx, r12
    mov edx, 5
    mov r8d, ebx
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 8
    mov r8d, ebx
    call [LineTo]

.vr_check_half:
    ; Half-cm tick (half = y_pos - half_px)
    mov ebx, r15d
    sub ebx, [rbp-40h]
    mov eax, [rbp-38h]
    add eax, 2
    cmp ebx, eax
    jle .vr_check_q3
    mov eax, [rbp-34h]
    sub eax, 2
    cmp ebx, eax
    jge .vr_check_q3
    mov rcx, r12
    mov rdx, [hPenRulerTick]
    call [SelectObject]
    mov rcx, r12
    mov edx, 5
    mov r8d, ebx
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 10
    mov r8d, ebx
    call [LineTo]

.vr_check_q3:
    ; Three-quarter-cm tick (q3 = y_pos - q3_px)
    mov ebx, r15d
    sub ebx, [rbp-48h]
    mov eax, [rbp-38h]
    add eax, 2
    cmp ebx, eax
    jle .vr_check_whole
    mov eax, [rbp-34h]
    sub eax, 2
    cmp ebx, eax
    jge .vr_check_whole
    mov rcx, r12
    mov rdx, [hPenPageShadow]
    call [SelectObject]
    mov rcx, r12
    mov edx, 5
    mov r8d, ebx
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 8
    mov r8d, ebx
    call [LineTo]

.vr_check_whole:
    mov eax, [rbp-34h]
    sub eax, 6
    cmp r15d, eax
    jge .vr_next_cm

    ; Whole-cm tick & number
    mov rcx, r12
    mov rdx, [hPenDark]
    call [SelectObject]
    mov rcx, r12
    mov edx, 5
    mov r8d, r15d
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 11
    mov r8d, r15d
    call [LineTo]

    mov rcx, r12
    mov edx, 003B291Eh      ; #1E293B crisp slate
    call [SetTextColor]
    mov ecx, r14d
    call FormatRulerCmNumber
    mov dword [rcGlyphTemp], 10
    mov eax, r15d
    sub eax, 7
    mov [rcGlyphTemp+4], eax
    mov dword [rcGlyphTemp+8], 25
    mov eax, r15d
    add eax, 7
    mov [rcGlyphTemp+12], eax
    mov rcx, r12
    lea rdx, [szRulerNumBuf]
    mov r8d, -1
    lea r9, [rcGlyphTemp]
    mov dword [rsp+20h], DT_CENTER or DT_VCENTER or DT_SINGLELINE or DT_NOPREFIX
    call [DrawTextA]

.vr_next_cm:
    inc r14d
    jmp .vr_body_loop

.vr_done:
    mov rbx, [rbp-08h]
    mov r12, [rbp-10h]
    mov r13, [rbp-18h]
    mov r14, [rbp-20h]
    mov r15, [rbp-28h]
    leave
    ret


; =============================================================================
; Declarative Ribbon Control Table (24 bytes per entry)
; Format: dq lpText, dw x, y, w, h, dd id, dd flags
; flags: 1 = visible (Home tab), 2 = groupbox, 4 = bold font
; =============================================================================
section '.data' data readable writeable

align 8
ribbon_ctrl_table:
    ; --- TAB 0: HOME (visible = 1) ---
    ; Group 1: Undo (x=10, y=26, w=72, h=88)
    dq grp_undo_txt
    dw 10, 26, 72, 88
    dd ID_GRP_UNDO, 3

    dq btn_save_txt
    dw 16, 42, 60, 20
    dd ID_BTN_SAVE, 1

    dq btn_undo_txt
    dw 16, 64, 60, 20
    dd ID_BTN_UNDO, 1

    dq btn_redo_txt
    dw 16, 86, 60, 20
    dd ID_BTN_REDO, 1

    ; Group 2: Clipboard (x=88, y=26, w=122, h=88)
    dq grp_clip_txt
    dw 88, 26, 122, 88
    dd ID_GRP_CLIPBOARD, 3

    dq btn_paste_txt
    dw 94, 42, 48, 64
    dd ID_BTN_PASTE, 5

    dq btn_cut_txt
    dw 146, 42, 58, 20
    dd ID_BTN_CUT, 1

    dq btn_copy_txt
    dw 146, 64, 58, 20
    dd ID_BTN_COPY, 1

    dq btn_painter_txt
    dw 146, 86, 58, 20
    dd ID_BTN_PAINTER, 1

    ; Group 3: Font (x=214, y=26, w=274, h=88)
    dq grp_font_txt
    dw 214, 26, 274, 88
    dd ID_GRP_FONT, 3

    dq btn_inc_f_txt
    dw 398, 42, 26, 22
    dd ID_BTN_FONT_INC, 1

    dq btn_dec_f_txt
    dw 426, 42, 26, 22
    dd ID_BTN_FONT_DEC, 1

    dq btn_clear_f_txt
    dw 454, 42, 28, 22
    dd ID_BTN_CLEAR_FMT, 1

    dq btn_bold_txt
    dw 220, 74, 34, 28
    dd ID_BTN_BOLD, 5

    dq btn_italic_txt
    dw 258, 74, 34, 28
    dd ID_BTN_ITALIC, 1

    dq btn_under_txt
    dw 296, 74, 34, 28
    dd ID_BTN_UNDERLINE, 1

    dq btn_strike_txt
    dw 334, 74, 34, 28
    dd ID_BTN_STRIKE, 1

    dq btn_high_txt
    dw 376, 74, 48, 28
    dd ID_BTN_HIGHLIGHT, 1

    dq btn_fcol_txt
    dw 428, 74, 52, 28
    dd ID_BTN_FONT_COLOR, 5

    ; Group 4: Paragraph (x=492, y=26, w=234, h=88)
    dq grp_para_txt
    dw 492, 26, 234, 88
    dd ID_GRP_PARAGRAPH, 3

    dq btn_bullet_txt
    dw 498, 42, 48, 24
    dd ID_BTN_BULLETS, 1

    dq btn_num_txt
    dw 548, 42, 48, 24
    dd ID_BTN_NUMBERING, 1

    dq btn_outd_txt
    dw 598, 42, 42, 24
    dd ID_BTN_INDENT_DEC, 1

    dq btn_ind_txt
    dw 642, 42, 42, 24
    dd ID_BTN_INDENT_INC, 1

    dq btn_lspc_txt
    dw 686, 42, 34, 24
    dd ID_BTN_LINE_SPACE, 1

    dq btn_left_txt
    dw 498, 74, 52, 28
    dd ID_BTN_ALIGN_LEFT, 1

    dq btn_center_txt
    dw 554, 74, 52, 28
    dd ID_BTN_ALIGN_CENTER, 1

    dq btn_right_txt
    dw 610, 74, 52, 28
    dd ID_BTN_ALIGN_RIGHT, 1

    dq btn_just_txt
    dw 666, 74, 54, 28
    dd ID_BTN_ALIGN_JUST, 1

    ; Group 5: Styles Gallery (x=730, y=26, w=346, h=88)
    dq grp_styles_txt
    dw 730, 26, 346, 88
    dd ID_GRP_STYLES, 3

    dq btn_st_norm_txt
    dw 736, 44, 62, 58
    dd ID_BTN_STYLE_NORM, 1

    dq btn_st_nosp_txt
    dw 802, 44, 64, 58
    dd ID_BTN_STYLE_NOSP, 1

    dq btn_st_h1_txt
    dw 870, 44, 64, 58
    dd ID_BTN_STYLE_H1, 5

    dq btn_st_h2_txt
    dw 938, 44, 64, 58
    dd ID_BTN_STYLE_H2, 5

    dq btn_st_h3_txt
    dw 1006, 44, 64, 58
    dd ID_BTN_STYLE_H3, 1

    ; Group 6: Editing (x=1080, y=26, w=170, h=88)
    dq grp_edit_txt
    dw 1080, 26, 170, 88
    dd ID_GRP_EDITING, 3

    dq btn_find_txt
    dw 1086, 42, 76, 28
    dd ID_BTN_FIND, 1

    dq btn_replace_txt
    dw 1166, 42, 76, 28
    dd ID_BTN_REPLACE, 1

    dq btn_selall_txt
    dw 1086, 74, 156, 28
    dd ID_BTN_SELECT_ALL, 1

    ; --- TAB 1: INSERT (hidden initially, flags = 0 or 2) ---
    dq grp_ins_pg_txt
    dw 10, 26, 210, 88
    dd ID_GRP_INS_PAGES, 2

    dq btn_ins_cov_txt
    dw 16, 44, 62, 58
    dd ID_BTN_INS_COVER, 0

    dq btn_ins_blk_txt
    dw 82, 44, 62, 58
    dd ID_BTN_INS_BLANK, 0

    dq btn_ins_brk_txt
    dw 148, 44, 64, 58
    dd ID_BTN_INS_BREAK, 0

    dq grp_ins_tbl_txt
    dw 226, 26, 110, 88
    dd ID_GRP_INS_TABLES, 2

    dq btn_ins_tbl_txt
    dw 234, 44, 94, 58
    dd ID_BTN_INS_TABLE, 4

    dq grp_ins_ill_txt
    dw 342, 26, 166, 88
    dd ID_GRP_INS_ILLUST, 2

    dq btn_ins_pic_txt
    dw 350, 44, 72, 58
    dd ID_BTN_INS_PICTURE, 0

    dq btn_ins_shp_txt
    dw 428, 44, 72, 58
    dd ID_BTN_INS_SHAPES, 0

    dq grp_ins_lnk_txt
    dw 514, 26, 156, 88
    dd ID_GRP_INS_LINKS, 2

    dq btn_ins_lnk_txt
    dw 522, 44, 68, 58
    dd ID_BTN_INS_LINK, 0

    dq btn_ins_bmk_txt
    dw 594, 44, 68, 58
    dd ID_BTN_INS_BOOKMARK, 0

    dq grp_ins_hf_txt
    dw 676, 26, 224, 88
    dd ID_GRP_INS_HDRFTR, 2

    dq btn_ins_hdr_txt
    dw 684, 44, 64, 58
    dd ID_BTN_INS_HEADER, 0

    dq btn_ins_ftr_txt
    dw 752, 44, 64, 58
    dd ID_BTN_INS_FOOTER, 0

    dq btn_ins_pgn_txt
    dw 820, 44, 72, 58
    dd ID_BTN_INS_PAGENUM, 0

    dq grp_ins_txt_txt
    dw 906, 26, 330, 88
    dd ID_GRP_INS_TEXT, 2

    dq btn_ins_dat_txt
    dw 914, 44, 74, 58
    dd ID_BTN_INS_DATE, 0

    dq btn_ins_sym_txt
    dw 992, 44, 78, 58
    dd ID_BTN_INS_SYMBOL, 0

    dq btn_ins_hr_txt
    dw 1074, 44, 74, 58
    dd ID_BTN_INS_HRULE, 0

    dq btn_ins_equ_txt
    dw 1152, 44, 78, 58
    dd ID_BTN_INS_EQUATION, 4

    ; --- TAB 2: LAYOUT ---
    dq grp_lay_set_txt
    dw 10, 26, 330, 88
    dd ID_GRP_LAY_SETUP, 2

    dq btn_lay_mrg_txt
    dw 18, 44, 74, 58
    dd ID_BTN_LAY_MARGINS, 0

    dq btn_lay_ori_txt
    dw 96, 44, 74, 58
    dd ID_BTN_LAY_ORIENT, 0

    dq btn_lay_sz_txt
    dw 174, 44, 74, 58
    dd ID_BTN_LAY_SIZE, 0

    dq btn_lay_col_txt
    dw 252, 44, 78, 58
    dd ID_BTN_LAY_COLS, 0

    dq grp_lay_par_txt
    dw 348, 26, 330, 88
    dd ID_GRP_LAY_PARA, 2

    dq btn_lay_il_txt
    dw 356, 44, 74, 58
    dd ID_BTN_LAY_IND_L, 0

    dq btn_lay_ir_txt
    dw 434, 44, 74, 58
    dd ID_BTN_LAY_IND_R, 0

    dq btn_lay_sb_txt
    dw 512, 44, 74, 58
    dd ID_BTN_LAY_SPC_BEF, 0

    dq btn_lay_sa_txt
    dw 590, 44, 78, 58
    dd ID_BTN_LAY_SPC_AFT, 0

    dq grp_lay_bg_txt
    dw 686, 26, 260, 88
    dd ID_GRP_LAY_PAGEBG, 2

    dq btn_lay_wht_txt
    dw 694, 44, 78, 58
    dd ID_BTN_LAY_BG_WHITE, 0

    dq btn_lay_sep_txt
    dw 776, 44, 78, 58
    dd ID_BTN_LAY_BG_SEPIA, 0

    dq btn_lay_mnt_txt
    dw 858, 44, 78, 58
    dd ID_BTN_LAY_BG_MINT, 0

    ; --- TAB 3: REFERENCES ---
    dq grp_ref_toc_txt
    dw 10, 26, 264, 88
    dd ID_GRP_REF_TOC, 2

    dq btn_ref_toc_txt
    dw 18, 44, 80, 58
    dd ID_BTN_REF_TOC, 4

    dq btn_ref_add_txt
    dw 102, 44, 80, 58
    dd ID_BTN_REF_ADD_TXT, 0

    dq btn_ref_upd_txt
    dw 186, 44, 80, 58
    dd ID_BTN_REF_UPD_TOC, 0

    dq grp_ref_fnt_txt
    dw 282, 26, 196, 88
    dd ID_GRP_REF_FOOTNOTE, 2

    dq btn_ref_fn_txt
    dw 290, 44, 88, 58
    dd ID_BTN_REF_FOOTNOTE, 0

    dq btn_ref_en_txt
    dw 382, 44, 88, 58
    dd ID_BTN_REF_ENDNOTE, 0

    dq grp_ref_cit_txt
    dw 486, 26, 276, 88
    dd ID_GRP_REF_CIT, 2

    dq btn_ref_cit_txt
    dw 494, 44, 84, 58
    dd ID_BTN_REF_CITE, 0

    dq btn_ref_bib_txt
    dw 582, 44, 84, 58
    dd ID_BTN_REF_BIBLIO, 0

    dq btn_ref_cap_txt
    dw 670, 44, 84, 58
    dd ID_BTN_REF_CAPTION, 0

    ; --- TAB 4: REVIEW ---
    dq grp_rev_prf_txt
    dw 10, 26, 264, 88
    dd ID_GRP_REV_PROOF, 2

    dq btn_rev_spl_txt
    dw 18, 44, 80, 58
    dd ID_BTN_REV_SPELL, 0

    dq btn_rev_ths_txt
    dw 102, 44, 80, 58
    dd ID_BTN_REV_THESAUR, 0

    dq btn_rev_wc_txt
    dw 186, 44, 80, 58
    dd ID_BTN_REV_WORDCNT, 4

    dq grp_rev_spc_txt
    dw 282, 26, 188, 88
    dd ID_GRP_REV_SPEECH, 2

    dq btn_rev_rd_txt
    dw 290, 44, 84, 58
    dd ID_BTN_REV_READ, 0

    dq btn_rev_acc_txt
    dw 378, 44, 84, 58
    dd ID_BTN_REV_ACCESS, 0

    dq grp_rev_cmt_txt
    dw 478, 26, 188, 88
    dd ID_GRP_REV_COMMENTS, 2

    dq btn_rev_nc_txt
    dw 486, 44, 84, 58
    dd ID_BTN_REV_NEW_CMT, 0

    dq btn_rev_dc_txt
    dw 574, 44, 84, 58
    dd ID_BTN_REV_DEL_CMT, 0

    dq grp_rev_trk_txt
    dw 674, 26, 196, 88
    dd ID_GRP_REV_TRACK, 2

    dq btn_rev_trk_txt
    dw 682, 44, 88, 58
    dd ID_BTN_REV_TRACK, 0

    dq btn_rev_acp_txt
    dw 774, 44, 88, 58
    dd ID_BTN_REV_ACCEPT, 0

    ; --- TAB 5: VIEW ---
    dq grp_vw_vws_txt
    dw 10, 26, 264, 88
    dd ID_GRP_VIEW_VIEWS, 2

    dq btn_vw_rd_txt
    dw 18, 44, 80, 58
    dd ID_BTN_VIEW_READ, 0

    dq btn_vw_prt_txt
    dw 102, 44, 80, 58
    dd ID_BTN_VIEW_PRINT, 0

    dq btn_vw_web_txt
    dw 186, 44, 80, 58
    dd ID_BTN_VIEW_WEB, 0

    dq grp_vw_shw_txt
    dw 282, 26, 184, 88
    dd ID_GRP_VIEW_SHOW, 2

    dq btn_vw_rul_txt
    dw 290, 44, 80, 58
    dd ID_BTN_VIEW_RULER, 0

    dq btn_vw_nav_txt
    dw 374, 44, 84, 58
    dd ID_BTN_VIEW_NAVPANE, 0

    dq grp_vw_zm_txt
    dw 474, 26, 344, 88
    dd ID_GRP_VIEW_ZOOM, 2

    dq btn_vw_zin_txt
    dw 482, 44, 80, 58
    dd ID_BTN_VIEW_ZOOM_IN, 0

    dq btn_vw_zout_txt
    dw 566, 44, 80, 58
    dd ID_BTN_VIEW_ZOOM_OUT, 0

    dq btn_vw_z100_txt
    dw 650, 44, 76, 58
    dd ID_BTN_VIEW_ZOOM100, 0

    dq btn_vw_pgw_txt
    dw 730, 44, 80, 58
    dd ID_BTN_VIEW_PAGEW, 0

    ; --- TAB 6: HELP ---
    dq grp_hlp_inf_txt
    dw 10, 26, 470, 88
    dd ID_GRP_HELP_INFO, 2

    dq btn_hlp_gde_txt
    dw 18, 44, 84, 58
    dd ID_BTN_HELP_GUIDE, 0

    dq btn_hlp_key_txt
    dw 106, 44, 84, 58
    dd ID_BTN_HELP_KEYS, 0

    dq btn_hlp_asm_txt
    dw 194, 44, 96, 58
    dd ID_BTN_HELP_ASM, 4

    dq btn_hlp_dem_txt
    dw 294, 44, 88, 58
    dd ID_BTN_HELP_DEMO, 0

    dq btn_hlp_abt_txt
    dw 386, 44, 86, 58
    dd ID_BTN_HELP_ABOUT, 0

    ; End of table
    dq 0

section '.code' code readable executable
