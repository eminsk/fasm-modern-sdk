; =============================================================================
; Word Viewer Pro — 100% Pure Native 64-bit Assembly Document Suite
; Modular Architecture (FASM x64) — Word 365 Light Theme Edition
; =============================================================================

format PE64 GUI 5.0
entry start
stack 400000h, 40000h
heap 400000h, 40000h

include 'const.inc'
include 'data.inc'
include 'macro/proc64.inc'

section '.code' code readable executable

start:
    sub rsp, 28h

    ; Initialize Common Controls (Tabs + StatusBar)
    mov dword [icc], 8
    mov dword [icc+4], 0FFFFh
    lea rcx, [icc]
    call [InitCommonControlsEx]

    xor ecx, ecx
    call [GetModuleHandleA]
    mov [hInst], rax

    ; Initialize Ribbon & Desk GDI Brushes/Pens before registering class
    call InitRibbonGdiResources

    ; Set up WNDCLASSEX
    lea rdi, [wc]
    xor eax, eax
    mov ecx, 80
    rep stosb

    mov dword [wc], 80
    mov dword [wc+4], CS_HREDRAW or CS_VREDRAW or CS_DBLCLKS
    lea rax, [WndProc]
    mov qword [wc+8], rax
    mov rax, [hInst]
    mov qword [wc+24], rax

    ; Load Application Icons (PE embedded multi-resolution group 1)
    ; 1. Load Big Icon (32x32) for Taskbar & Alt+Tab
    mov rcx, [hInst]
    mov edx, 1
    mov r8d, 1              ; IMAGE_ICON
    mov r9d, 32             ; cx
    sub rsp, 30h
    mov dword [rsp+20h], 32 ; cy
    mov dword [rsp+28h], 0  ; LR_DEFAULTCOLOR
    call [LoadImageA]
    add rsp, 30h
    test rax, rax
    jnz @f
    mov rcx, [hInst]
    mov edx, 1
    call [LoadIconA]
@@:
    mov [hAppIcon], rax

    ; 2. Load Small Icon (16x16) for Title Bar & Dialogs
    mov rcx, [hInst]
    mov edx, 1
    mov r8d, 1              ; IMAGE_ICON
    mov r9d, 16             ; cx
    sub rsp, 30h
    mov dword [rsp+20h], 16 ; cy
    mov dword [rsp+28h], 0  ; LR_DEFAULTCOLOR
    call [LoadImageA]
    add rsp, 30h
    test rax, rax
    jnz @f
    mov rax, [hAppIcon]
@@:
    mov [hAppIconSm], rax

    ; File fallback if resource failed
    cmp qword [hAppIcon], 0
    jne .icon_ready

    xor ecx, ecx
    lea rdx, [szIconFile]
    mov r8d, 1
    xor r9d, r9d
    sub rsp, 30h
    mov dword [rsp+20h], 0
    mov dword [rsp+28h], 0050h
    call [LoadImageA]
    add rsp, 30h
    test rax, rax
    jz @f
    mov [hAppIcon], rax
    mov [hAppIconSm], rax
    jmp .icon_ready
@@:
    xor ecx, ecx
    mov edx, 32512          ; IDI_APPLICATION
    call [LoadIconA]
    mov [hAppIcon], rax
    mov [hAppIconSm], rax

.icon_ready:
    mov rax, [hAppIcon]
    mov qword [wc+32], rax
    mov rax, [hAppIconSm]
    mov qword [wc+72], rax

    xor ecx, ecx
    mov edx, 32512          ; IDC_ARROW
    call [LoadCursorA]
    mov qword [wc+40], rax

    ; Light Word 365 Desk Background brush (#F0F2F5)
    mov rax, [hBrDeskBg]
    mov qword [wc+48], rax
    lea rax, [class_name]
    mov qword [wc+64], rax

    lea rcx, [wc]
    call [RegisterClassExA]
    test eax, eax
    jz .exit

    ; Create System & Document Fonts
    call CreateAppFonts

    ; Create Main Window (1280 x 820) with WS_EX_APPWINDOW
    sub rsp, 60h
    mov ecx, 00040000h      ; WS_EX_APPWINDOW (forces taskbar representation)
    lea rdx, [class_name]
    lea r8, [wnd_title]
    mov r9d, WS_OVERLAPPEDWINDOW or WS_VISIBLE or WS_CLIPCHILDREN
    mov dword [rsp+20h], 60
    mov dword [rsp+28h], 40
    mov dword [rsp+30h], 1280
    mov dword [rsp+38h], 820
    mov qword [rsp+40h], 0
    mov qword [rsp+48h], 0
    mov rax, [hInst]
    mov qword [rsp+50h], rax
    mov qword [rsp+58h], 0
    call [CreateWindowExA]
    add rsp, 60h
    test rax, rax
    jz .exit
    mov [hWnd], rax

    ; Set Big & Small Window Icons
    mov rcx, [hWnd]
    mov edx, WM_SETICON
    mov r8d, 1              ; ICON_BIG (32x32)
    mov r9, [hAppIcon]
    call [SendMessageA]

    mov rcx, [hWnd]
    mov edx, WM_SETICON
    xor r8d, r8d            ; ICON_SMALL (16x16)
    mov r9, [hAppIconSm]
    call [SendMessageA]

    ; Build Menu, 7-Tab Word 365 Ribbon, Ruler, RichEdit A4 Canvas & StatusBar
    call BuildAppMenu
    call BuildRibbonBar
    call BuildDocumentEditor

    ; Trigger initial layout calculation so A4 sheet is centered on the desk
    mov rcx, [hWnd]
    lea rdx, [rcGlyphTemp]
    call [GetClientRect]
    mov eax, [rcGlyphTemp+12]
    shl eax, 16
    or eax, [rcGlyphTemp+8]
    mov rcx, [hWnd]
    mov edx, WM_SIZE
    xor r8d, r8d
    mov r9d, eax
    call [SendMessageA]

    mov rcx, [hWnd]
    mov edx, 1
    call [ShowWindow]
    mov rcx, [hWnd]
    call [UpdateWindow]
    mov rcx, [hWnd]
    xor edx, edx
    xor r8d, r8d
    mov r9d, 0585h          ; RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN | RDW_UPDATENOW | RDW_FRAME
    call [RedrawWindow]

    ; Check command-line argument for a document file to open on startup
    call [GetCommandLineA]
    test rax, rax
    jz .msg_loop

    mov rsi, rax
    cmp byte [rsi], '"'
    jne .skip_exe_no_q
    inc rsi
.skip_exe_q:
    lodsb
    test al, al
    jz .msg_loop
    cmp al, '"'
    jne .skip_exe_q
    jmp .skip_exe_ws
.skip_exe_no_q:
    lodsb
    test al, al
    jz .msg_loop
    cmp al, ' '
    jne .skip_exe_no_q
.skip_exe_ws:
    lodsb
    cmp al, ' '
    je .skip_exe_ws
    test al, al
    jz .msg_loop

    dec rsi
    cmp byte [rsi], '"'
    jne @f
    inc rsi
@@:
    lea rdi, [szFileName]
    mov ecx, 500
.copy_arg:
    lodsb
    cmp al, '"'
    je .arg_done
    test al, al
    jz .arg_done
    stosb
    dec ecx
    jnz .copy_arg
.arg_done:
    mov byte [rdi], 0
    cmp byte [szFileName], 0
    je .msg_loop
    call DoFileOpenDirect

.msg_loop:
    lea rcx, [msgbuf]
    xor edx, edx
    xor r8d, r8d
    xor r9d, r9d
    call [GetMessageA]
    cmp eax, 0
    jle .exit

    ; Modeless dialog message dispatch (Find & Replace dialog)
    mov rcx, [hWndFindDlg]
    test rcx, rcx
    jz .check_kbd_accel
    lea rdx, [msgbuf]
    call [IsDialogMessageA]
    test eax, eax
    jnz .msg_loop

.check_kbd_accel:
    ; Handle global keyboard accelerators (Ctrl+N/O/S/B/I/U/F/H/P/0, F1)
    cmp dword [msgbuf+8], WM_KEYDOWN
    jne .dispatch_msg

    mov ecx, 11h            ; VK_CONTROL
    call [GetKeyState]
    test ax, 8000h
    jz .check_f1_key

    mov eax, dword [msgbuf+16] ; wParam (virtual key)
    cmp eax, 'B'
    je .key_ctrl_b
    cmp eax, 'I'
    je .key_ctrl_i
    cmp eax, 'U'
    je .key_ctrl_u
    cmp eax, 'S'
    je .key_ctrl_s
    cmp eax, 'O'
    je .key_ctrl_o
    cmp eax, 'N'
    je .key_ctrl_n
    cmp eax, 'F'
    je .key_ctrl_f
    cmp eax, 'H'
    je .key_ctrl_h
    cmp eax, 'P'
    je .key_ctrl_p
    cmp eax, 'L'
    je .key_ctrl_l
    cmp eax, 'E'
    je .key_ctrl_e
    cmp eax, 'R'
    je .key_ctrl_r
    cmp eax, 'J'
    je .key_ctrl_j
    cmp eax, 'D'
    je .key_ctrl_d
    cmp eax, 'M'
    je .key_ctrl_m
    cmp eax, '1'
    je .key_ctrl_1
    cmp eax, '2'
    je .key_ctrl_2
    cmp eax, '5'
    je .key_ctrl_5
    cmp eax, '0'
    je .key_ctrl_0
    jmp .dispatch_msg

.key_ctrl_b:
    mov ecx, CFM_BOLD
    mov edx, CFE_BOLD
    call EditorToggleCharEffect
    jmp .msg_loop
.key_ctrl_i:
    mov ecx, CFM_ITALIC
    mov edx, CFE_ITALIC
    call EditorToggleCharEffect
    jmp .msg_loop
.key_ctrl_u:
    mov ecx, CFM_UNDERLINE
    mov edx, CFE_UNDERLINE
    call EditorToggleCharEffect
    jmp .msg_loop
.key_ctrl_s:
    mov ecx, 10h            ; VK_SHIFT
    call [GetKeyState]
    test ax, 8000h
    jnz .key_ctrl_shift_s
    call DoFileSave
    jmp .msg_loop
.key_ctrl_shift_s:
    call DoFileSaveAs
    jmp .msg_loop
.key_ctrl_o:
    call DoFileOpen
    jmp .msg_loop
.key_ctrl_n:
    call DoFileNew
    jmp .msg_loop
.key_ctrl_p:
    mov ecx, 10h            ; VK_SHIFT
    call [GetKeyState]
    test ax, 8000h
    jnz .key_ctrl_shift_p
    call ShowWordCountDialog
    jmp .msg_loop
.key_ctrl_shift_p:
    call DoExportPdf
    jmp .msg_loop
.key_ctrl_f:
    xor ecx, ecx            ; 0 = Find mode
    call ShowFindReplaceDialog
    jmp .msg_loop
.key_ctrl_h:
    mov ecx, 1              ; 1 = Replace mode
    call ShowFindReplaceDialog
    jmp .msg_loop
.key_ctrl_l:
    mov ecx, PFA_LEFT
    call EditorSetAlignment
    jmp .msg_loop
.key_ctrl_e:
    mov ecx, PFA_CENTER
    call EditorSetAlignment
    jmp .msg_loop
.key_ctrl_r:
    mov ecx, PFA_RIGHT
    call EditorSetAlignment
    jmp .msg_loop
.key_ctrl_j:
    mov ecx, PFA_JUSTIFY
    call EditorSetAlignment
    jmp .msg_loop
.key_ctrl_d:
    call ShowFontDialog
    jmp .msg_loop
.key_ctrl_m:
    call ShowParagraphDialog
    jmp .msg_loop
.key_ctrl_1:
    xor ecx, ecx
    call EditorSetLineSpacing
    jmp .msg_loop
.key_ctrl_2:
    mov ecx, 3
    call EditorSetLineSpacing
    jmp .msg_loop
.key_ctrl_5:
    mov ecx, 2
    call EditorSetLineSpacing
    jmp .msg_loop
.key_ctrl_0:
    call EditorToggleSpaceBefore12Pt
    jmp .msg_loop

.check_f1_key:
    cmp dword [msgbuf+16], 70h ; VK_F1
    jne .dispatch_msg
    call ShowShortcutsDialog
    jmp .msg_loop

.dispatch_msg:
    lea rcx, [msgbuf]
    call [TranslateMessage]
    lea rcx, [msgbuf]
    call [DispatchMessageA]
    jmp .msg_loop

.exit:
    xor ecx, ecx
    call [ExitProcess]


; =============================================================================
; CreateAppFonts
; Creates Segoe UI, Calibri, and Consolas fonts for the Word 365 UI & Canvas.
; =============================================================================
CreateAppFonts:
    push rbp
    mov rbp, rsp
    sub rsp, 80h

    ; UI Normal Font (Segoe UI 13px)
    mov ecx, 13
    xor edx, edx
    xor r8d, r8d
    xor r9d, r9d
    mov dword [rsp+20h], 400
    mov dword [rsp+28h], 0
    mov dword [rsp+30h], 0
    mov dword [rsp+38h], 0
    mov dword [rsp+40h], 1
    mov dword [rsp+48h], 0
    mov dword [rsp+50h], 0
    mov dword [rsp+58h], 0
    mov dword [rsp+60h], 0
    lea rax, [font_ui_name]
    mov qword [rsp+68h], rax
    call [CreateFontA]
    mov [hFontUI], rax

    ; UI Small Font (Segoe UI 12px)
    mov ecx, 12
    xor edx, edx
    xor r8d, r8d
    xor r9d, r9d
    mov dword [rsp+20h], 400
    mov dword [rsp+28h], 0
    mov dword [rsp+30h], 0
    mov dword [rsp+38h], 0
    mov dword [rsp+40h], 1
    mov dword [rsp+48h], 0
    mov dword [rsp+50h], 0
    mov dword [rsp+58h], 0
    mov dword [rsp+60h], 0
    lea rax, [font_ui_name]
    mov qword [rsp+68h], rax
    call [CreateFontA]
    mov [hFontSmall], rax

    ; UI Bold Font (Segoe UI 13px Bold)
    mov ecx, 13
    xor edx, edx
    xor r8d, r8d
    xor r9d, r9d
    mov dword [rsp+20h], 700
    mov dword [rsp+28h], 0
    mov dword [rsp+30h], 0
    mov dword [rsp+38h], 0
    mov dword [rsp+40h], 1
    mov dword [rsp+48h], 0
    mov dword [rsp+50h], 0
    mov dword [rsp+58h], 0
    mov dword [rsp+60h], 0
    lea rax, [font_ui_name]
    mov qword [rsp+68h], rax
    call [CreateFontA]
    mov [hFontBold], rax

    ; UI Italic Font (Segoe UI 13px Italic)
    mov ecx, 13
    xor edx, edx
    xor r8d, r8d
    xor r9d, r9d
    mov dword [rsp+20h], 600
    mov dword [rsp+28h], 1
    mov dword [rsp+30h], 0
    mov dword [rsp+38h], 0
    mov dword [rsp+40h], 1
    mov dword [rsp+48h], 0
    mov dword [rsp+50h], 0
    mov dword [rsp+58h], 0
    mov dword [rsp+60h], 0
    lea rax, [font_serif_name]
    mov qword [rsp+68h], rax
    call [CreateFontA]
    mov [hFontItalic], rax

    ; Document Default Font (Calibri 16px / 11pt)
    mov ecx, -16
    xor edx, edx
    xor r8d, r8d
    xor r9d, r9d
    mov dword [rsp+20h], 400
    mov dword [rsp+28h], 0
    mov dword [rsp+30h], 0
    mov dword [rsp+38h], 0
    mov dword [rsp+40h], 1
    mov dword [rsp+48h], 0
    mov dword [rsp+50h], 0
    mov dword [rsp+58h], 0
    mov dword [rsp+60h], 0
    lea rax, [font_doc_name]
    mov qword [rsp+68h], rax
    call [CreateFontA]
    mov [hFontDocDefault], rax

    leave
    ret


; =============================================================================
; Main Window Procedure (WndProc)
; =============================================================================
WndProc:
    push rbp
    mov rbp, rsp
    sub rsp, 90h
    mov [rbp-08h], rbx
    mov [rbp-10h], rsi
    mov [rbp-18h], rdi
    mov [rbp-20h], r12
    mov [rbp-28h], r13
    mov [rbp-30h], r14
    mov [rbp-38h], r15

    mov [rbp-40h], rcx      ; hWnd
    mov [rbp-48h], rdx      ; uMsg
    mov [rbp-50h], r8       ; wParam
    mov [rbp-58h], r9       ; lParam

    cmp edx, WM_COMMAND
    je .on_command
    cmp edx, WM_NOTIFY
    je .on_notify
    cmp edx, WM_DRAWITEM
    je .on_drawitem
    cmp edx, WM_PAINT
    je .on_paint
    cmp edx, WM_ERASEBKGND
    je .on_erasebkgnd
    cmp edx, WM_CTLCOLORSTATIC
    je .on_ctlcolorstatic
    cmp edx, WM_CONTEXTMENU
    je .on_contextmenu
    cmp edx, WM_VSCROLL
    je .on_vscroll
    cmp edx, WM_MOUSEWHEEL
    je .on_mousewheel
    cmp edx, WM_SIZE
    je .on_size
    cmp edx, WM_SETCURSOR
    je .on_setcursor
    cmp edx, WM_LBUTTONDOWN
    je .on_lbuttondown
    cmp edx, WM_MOUSEMOVE
    je .on_mousemove
    cmp edx, WM_LBUTTONUP
    je .on_lbuttonup
    cmp edx, WM_LBUTTONDBLCLK
    je .on_lbuttondblclk
    cmp edx, WM_CAPTURECHANGED
    je .on_capturechanged
    cmp edx, WM_DESTROY
    je .on_destroy

.def_proc:
    mov rcx, [rbp-40h]
    mov rdx, [rbp-48h]
    mov r8, [rbp-50h]
    mov r9, [rbp-58h]
    call [DefWindowProcA]
    jmp .wnd_done

.on_erasebkgnd:
    mov r12, r8             ; r8 = HDC
    sub rsp, 30h
    mov rcx, [hWnd]
    lea rdx, [rsp+20h]      ; RECT rcClient
    call [GetClientRect]
    mov rcx, r12            ; HDC
    lea rdx, [rsp+20h]      ; &rcClient
    mov r8, [hBrDeskBg]     ; Desk Brush (#F0F2F5)
    call [FillRect]
    add rsp, 30h
    mov eax, 1
    jmp .wnd_done

; -----------------------------------------------------------------------------
; WM_CTLCOLORSTATIC: Give Ribbon GroupBoxes a crisp light #F8FAFC background
; -----------------------------------------------------------------------------
.on_ctlcolorstatic:
    mov r12, r8             ; HDC
    mov rcx, r12
    mov edx, 2              ; OPAQUE
    call [SetBkMode]
    mov rcx, r12
    mov edx, 00FCFAF8h      ; #F8FAFC (BGR)
    call [SetBkColor]
    mov rcx, r12
    mov edx, 008B7464h      ; Muted slate group title color (#64748B -> BGR 0x008B7464)
    call [SetTextColor]
    mov rax, [hBrRulerBg]
    jmp .wnd_done

; -----------------------------------------------------------------------------
; WM_PAINT: Render the Word 365 Light Desk (#F0F2F5) and the centered A4
; Paper Sheet Card (#FFFFFF) with subtle border & drop shadow!
; -----------------------------------------------------------------------------
.on_paint:
    mov r12, rcx            ; hWnd
    lea rdx, [ps]
    call [BeginPaint]
    mov r13, rax            ; r13 = hDC

    ; 1. Clean Desk background (#F0F2F5) across the entire client area
    sub rsp, 30h
    mov rcx, r12            ; hWnd
    lea rdx, [rsp+20h]      ; &rcClient
    call [GetClientRect]
    mov rcx, r13            ; hDC
    lea rdx, [rsp+20h]      ; &rcClient
    mov r8, [hBrDeskBg]     ; Desk Brush (#F0F2F5)
    call [FillRect]
    add rsp, 30h

    ; 2. Draw A4 Page drop shadow (offset +3px right, +3px bottom)
    mov rcx, r13
    mov rdx, [hPenPageShadow]
    call [SelectObject]
    mov rcx, r13
    mov rdx, [hBrDeskBg]
    call [SelectObject]

    mov rcx, r13
    mov edx, [page_rect_left]
    add edx, 3
    mov r8d, [page_rect_top]
    add r8d, 3
    mov r9d, [page_rect_right]
    add r9d, 3
    mov eax, [page_rect_bottom]
    add eax, 3
    mov dword [rsp+20h], eax
    call [Rectangle]

    ; Draw crisp A4 Page Sheet (#FFFFFF with #CBD5E1 border)
    mov rcx, r13
    mov rdx, [hPenPageBorder]
    call [SelectObject]
    mov rcx, r13
    mov rdx, [hBrPageBg]
    call [SelectObject]

    mov rcx, r13
    mov edx, [page_rect_left]
    mov r8d, [page_rect_top]
    mov r9d, [page_rect_right]
    mov eax, [page_rect_bottom]
    mov dword [rsp+20h], eax
    call [Rectangle]

    ; If ruler enabled, draw the vertical Word 365 centimeter ruler
    cmp dword [show_ruler], 0
    jz @f
    mov rcx, r13            ; r13 = hDC
    call DrawVerticalRuler
@@:

    mov rcx, r12
    lea rdx, [ps]
    call [EndPaint]
    xor eax, eax
    jmp .wnd_done

; -----------------------------------------------------------------------------
; WM_DRAWITEM: Delegate to DrawRibbonOwnerItem (Ruler + Ribbon Buttons)
; -----------------------------------------------------------------------------
.on_drawitem:
    mov rsi, r9
    call DrawRibbonOwnerItem
    mov eax, 1
    jmp .wnd_done

; -----------------------------------------------------------------------------
; WM_CONTEXTMENU: Right-click menu on document canvas
; -----------------------------------------------------------------------------
.on_contextmenu:
    mov rcx, [hContextMenu]
    test rcx, rcx
    jz .ret_zero

    movsx r8d, r9w
    sar r9, 16
    movsx r9d, r9w

    mov rcx, [hContextMenu]
    xor edx, edx
    mov dword [rsp+20h], 0
    mov rax, [hWnd]
    mov qword [rsp+28h], rax
    mov qword [rsp+30h], 0
    call [TrackPopupMenu]
    xor eax, eax
    jmp .wnd_done

; -----------------------------------------------------------------------------
; WM_VSCROLL: Handle right-edge vertical scrollbar events (hVScrollBar)
; R8 = wParam, R9 = lParam (hVScrollBar handle)
; -----------------------------------------------------------------------------
.on_vscroll:
    mov r12, [hEditor]
    test r12, r12
    jz .ret_zero

    movzx eax, r8w          ; scroll request code (low word of wParam)
    cmp eax, 0              ; SB_LINEUP
    je .sb_line_up
    cmp eax, 1              ; SB_LINEDOWN
    je .sb_line_down
    cmp eax, 2              ; SB_PAGEUP
    je .sb_page_up
    cmp eax, 3              ; SB_PAGEDOWN
    je .sb_page_down
    cmp eax, 4              ; SB_THUMBPOSITION
    je .sb_thumb
    cmp eax, 5              ; SB_THUMBTRACK
    je .sb_thumb
    cmp eax, 6              ; SB_TOP
    je .sb_top
    cmp eax, 7              ; SB_BOTTOM
    je .sb_bottom
    jmp .sb_done

.sb_line_up:
    mov rcx, r12
    mov edx, EM_LINESCROLL
    xor r8d, r8d
    mov r9, -1
    call [SendMessageA]
    jmp .sb_done

.sb_line_down:
    mov rcx, r12
    mov edx, EM_LINESCROLL
    xor r8d, r8d
    mov r9, 1
    call [SendMessageA]
    jmp .sb_done

.sb_page_up:
    mov rcx, r12
    mov edx, EM_LINESCROLL
    xor r8d, r8d
    mov r9, -10
    call [SendMessageA]
    jmp .sb_done

.sb_page_down:
    mov rcx, r12
    mov edx, EM_LINESCROLL
    xor r8d, r8d
    mov r9, 10
    call [SendMessageA]
    jmp .sb_done

.sb_top:
    mov rcx, r12
    mov edx, EM_LINESCROLL
    xor r8d, r8d
    mov r9, -100000
    call [SendMessageA]
    jmp .sb_done

.sb_bottom:
    mov rcx, r12
    mov edx, EM_LINESCROLL
    xor r8d, r8d
    mov r9, 100000
    call [SendMessageA]
    jmp .sb_done

.sb_thumb:
    ; Get current track position via GetScrollInfo
    lea rdi, [siScroll]
    mov dword [rdi], 28     ; cbSize
    mov dword [rdi+4], 16   ; SIF_TRACKPOS (16)
    mov rcx, [hVScrollBar]
    mov edx, 2              ; SB_CTL
    mov r8, rdi
    call [GetScrollInfo]

    ; Target line is siScroll.nTrackPos
    mov r14d, [siScroll+24] ; nTrackPos

    ; Current visible line in hEditor
    mov rcx, r12
    mov edx, EM_GETFIRSTVISIBLELINE
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]

    sub r14d, eax           ; delta = target - current
    test r14d, r14d
    jz .sb_done

    mov rcx, r12
    mov edx, EM_LINESCROLL
    xor r8d, r8d
    movsxd r9, r14d
    call [SendMessageA]

.sb_done:
    call UpdateVScrollPos
    xor eax, eax
    jmp .wnd_done

; -----------------------------------------------------------------------------
; WM_MOUSEWHEEL: Route mouse wheel scrolling directly to hEditor
; -----------------------------------------------------------------------------
.on_mousewheel:
    mov r12, [hEditor]
    test r12, r12
    jz .ret_zero

    mov eax, r8d
    sar eax, 16             ; sign-extended delta
    test eax, eax
    jz .ret_zero

    mov ecx, -3
    test eax, eax
    jg @f
    mov ecx, 3
@@:
    movsxd r9, ecx
    mov rcx, r12
    mov edx, EM_LINESCROLL
    xor r8d, r8d
    call [SendMessageA]
    call UpdateVScrollPos
    xor eax, eax
    jmp .wnd_done

; -----------------------------------------------------------------------------
; WM_SIZE: Dynamically center the A4 Paper Sheet on the Word 365 Desk
; -----------------------------------------------------------------------------
.on_size:
    mov r12d, r9d
    and r12d, 0FFFFh        ; client width cx
    mov r13d, r9d
    shr r13d, 16
    and r13d, 0FFFFh        ; client height cy

    cmp r12d, 200
    jl .sz_status_only
    cmp r13d, 200
    jl .sz_status_only

    ; 1. Resize Ribbon Tab Control (x=4, y=2, w=cx-8, h=118) without bitblt drag
    mov rcx, [hRibbonTabs]
    test rcx, rcx
    jz .sz_search
    xor edx, edx            ; hWndInsertAfter = NULL
    mov r8d, 4              ; X = 4
    mov r9d, 2              ; Y = 2
    sub rsp, 30h
    mov eax, r12d
    sub eax, 8
    mov dword [rsp+20h], eax ; cx - 8
    mov dword [rsp+28h], 118 ; cy = 118
    mov dword [rsp+30h], 0114h ; SWP_NOZORDER (4) | SWP_NOACTIVATE (10h) | SWP_NOCOPYBITS (100h)
    call [SetWindowPos]
    add rsp, 30h

.sz_search:
    ; 2. Reposition top-right Search Box & Find button
    mov rcx, [hSearchEdit]
    test rcx, rcx
    jz .sz_ruler
    mov edx, r12d
    sub edx, 286
    mov r8d, 3
    mov r9d, 210
    sub rsp, 30h
    mov dword [rsp+20h], 21
    mov dword [rsp+28h], 1
    call [MoveWindow]
    add rsp, 30h

    mov rcx, [hBtnSearchGo]
    test rcx, rcx
    jz .sz_ruler
    mov edx, r12d
    sub edx, 72
    mov r8d, 3
    mov r9d, 62
    sub rsp, 30h
    mov dword [rsp+20h], 21
    mov dword [rsp+28h], 1
    call [MoveWindow]
    add rsp, 30h

.sz_ruler:
    ; 3. Resize Horizontal Ruler Bar (x=4, y=122, w=cx-8, h=24) without bitblt drag
    mov rcx, [hRulerBar]
    test rcx, rcx
    jz .sz_scrollbar
    xor edx, edx
    mov r8d, 4
    mov r9d, 122
    sub rsp, 30h
    mov eax, r12d
    sub eax, 8
    mov dword [rsp+20h], eax
    mov dword [rsp+28h], 24
    mov dword [rsp+30h], 0114h ; SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOCOPYBITS
    call [SetWindowPos]
    add rsp, 30h

.sz_scrollbar:
    ; Resize right-edge vertical scrollbar (x=cx-17, y=146, w=17, h=cy-146-22)
    mov rcx, [hVScrollBar]
    test rcx, rcx
    jz .sz_page
    mov edx, r12d
    sub edx, 17
    mov r8d, 146
    cmp dword [show_ruler], 0
    jne @f
    mov r8d, 122
@@:
    mov r9d, 17
    mov eax, r13d
    sub eax, r8d
    sub eax, 22             ; status bar height
    cmp eax, 50
    jge @f
    mov eax, 50
@@:
    sub rsp, 30h
    mov dword [rsp+20h], eax
    mov dword [rsp+28h], 1
    call [MoveWindow]
    add rsp, 30h
    call UpdateVScrollPos

.sz_page:
    ; 4. Compute centered A4 Page Sheet coordinates on the #F0F2F5 desk
    mov eax, [cur_page_width] ; default 820px (or wider in Web Layout)
    mov ebx, r12d
    sub ebx, 17 + 48        ; account for right scrollbar + padding
    cmp eax, ebx
    jle @f
    mov eax, ebx
@@:
    cmp eax, 320
    jge @f
    mov eax, 320
@@:
    mov r14d, eax           ; r14d = actual page width

    ; page_left = (cx - 17 - page_w) / 2
    mov eax, r12d
    sub eax, 17
    sub eax, r14d
    sar eax, 1
    cmp dword [show_ruler], 0
    jz @f
    cmp eax, 32
    jge .set_page_l
    mov eax, 32
    jmp .set_page_l
@@:
    cmp eax, 4
    jge .set_page_l
    mov eax, 4
.set_page_l:
    mov [page_rect_left], eax
    add eax, r14d
    mov [page_rect_right], eax

    ; page_top = 156 (or 128 if ruler hidden)
    mov eax, 156
    cmp dword [show_ruler], 0
    jne @f
    mov eax, 128
@@:
    mov [page_rect_top], eax

    ; page_bottom = cy - 34
    mov eax, r13d
    sub eax, 34
    cmp eax, 220
    jge @f
    mov eax, 220
@@:
    mov [page_rect_bottom], eax

    ; 5. Position RichEdit Canvas inside the A4 Page Sheet with page margins
    mov rcx, [hEditor]
    test rcx, rcx
    jz .sz_status_only

    mov edx, [page_rect_left]
    add edx, [cur_margin_px]
    mov r8d, [page_rect_top]
    add r8d, [cur_top_margin_px]    ; top margin inside A4 card (matches cur_top_margin_px on VerticalRuler!)
    mov r9d, r14d
    mov eax, [cur_margin_px]
    shl eax, 1
    sub r9d, eax            ; editor width = page_w - 2 * margin
    cmp r9d, 160
    jge @f
    mov r9d, 160
@@:
    mov eax, [page_rect_bottom]
    sub eax, r8d
    sub eax, 24             ; bottom margin inside A4 card
    cmp eax, 80
    jge @f
    mov eax, 80
@@:
    sub rsp, 30h
    mov dword [rsp+20h], eax
    mov dword [rsp+28h], 1
    call [MoveWindow]
    add rsp, 30h

    ; Re-assert active ribbon tab visibility & Z-order
    mov ecx, [cur_ribbon_tab]
    call SwitchRibbonTab

    ; Redraw entire window hierarchy (parent + all children + frame)
    mov rcx, [hWnd]
    xor edx, edx
    xor r8d, r8d
    mov r9d, 0585h          ; RDW_INVALIDATE (1) | RDW_ERASE (4) | RDW_ALLCHILDREN (80h) | RDW_UPDATENOW (100h) | RDW_FRAME (400h)
    call [RedrawWindow]

.sz_status_only:
    mov rcx, [hStatusBar]
    test rcx, rcx
    jz .ret_zero
    mov edx, WM_SIZE
    xor r8d, r8d
    mov r9d, r13d
    shl r9d, 16
    or r9d, r12d            ; (cy << 16) | cx
    call [SendMessageA]
    jmp .ret_zero

; -----------------------------------------------------------------------------
; WM_NOTIFY: Handle Ribbon Tab Switching (TCN_SELCHANGE) & Editor Changes
; -----------------------------------------------------------------------------
.on_notify:
    mov rax, r9
    test rax, rax
    jz .ret_zero
    mov rcx, [rax]          ; hwndFrom
    mov edx, [rax+16]       ; code

    cmp rcx, [hRibbonTabs]
    jne .check_editor_notify
    cmp edx, TCN_SELCHANGE
    jne .ret_zero

    mov rcx, [hRibbonTabs]
    mov edx, TCM_GETCURSEL
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]
    cmp eax, 0
    jl .ret_zero
    mov ecx, eax
    call SwitchRibbonTab
    jmp .ret_zero

.check_editor_notify:
    cmp rcx, [hEditor]
    jne .ret_zero
    cmp edx, EN_SELCHANGE
    jne .ret_zero
    call UpdateDocumentStats
    jmp .ret_zero

; -----------------------------------------------------------------------------
; WM_COMMAND: Route all 7-Tab Ribbon Buttons, Combos, and Menu Commands
; -----------------------------------------------------------------------------
.on_command:
    mov eax, r8d
    and eax, 0FFFFh         ; low word = command/control ID
    mov edx, r8d
    shr edx, 16             ; high word = notification code

    ; Check if editor content changed (EN_CHANGE)
    cmp eax, ID_EDITOR
    jne .check_combos
    cmp edx, EN_CHANGE
    jne .ret_zero
    call UpdateDocumentStats
    jmp .ret_zero

.check_combos:
    cmp eax, ID_COMBO_FONT
    je .cmd_combo_font
    cmp eax, ID_COMBO_SIZE
    je .cmd_combo_size

    ; File & Undo/Redo/Clipboard Commands
    cmp eax, ID_MENU_NEW
    je .cmd_new
    cmp eax, ID_BTN_INS_BLANK
    je .cmd_new
    cmp eax, ID_MENU_OPEN
    je .cmd_open
    cmp eax, ID_MENU_OPEN_DEMO
    je .cmd_open_demo
    cmp eax, ID_BTN_HELP_DEMO
    je .cmd_open_demo
    cmp eax, ID_MENU_SAVE
    je .cmd_save
    cmp eax, ID_BTN_SAVE
    je .cmd_save
    cmp eax, ID_MENU_SAVEAS
    je .cmd_saveas
    cmp eax, ID_MENU_EXPORT_PDF
    je .cmd_export_pdf
    cmp eax, ID_MENU_PRINT
    je .cmd_word_count
    cmp eax, ID_MENU_EXIT
    je .cmd_exit

    cmp eax, ID_BTN_UNDO
    je .cmd_undo
    cmp eax, ID_MENU_UNDO
    je .cmd_undo
    cmp eax, ID_BTN_REDO
    je .cmd_redo
    cmp eax, ID_MENU_REDO
    je .cmd_redo
    cmp eax, ID_BTN_CUT
    je .cmd_cut
    cmp eax, ID_MENU_CUT
    je .cmd_cut
    cmp eax, ID_BTN_COPY
    je .cmd_copy
    cmp eax, ID_MENU_COPY
    je .cmd_copy
    cmp eax, ID_BTN_PASTE
    je .cmd_paste
    cmp eax, ID_MENU_PASTE
    je .cmd_paste
    cmp eax, ID_BTN_PAINTER
    je .cmd_painter
    cmp eax, ID_BTN_CLEAR_FMT
    je .cmd_clear_fmt
    cmp eax, ID_MENU_CLEAR
    je .cmd_clear_fmt
    cmp eax, ID_BTN_SELECT_ALL
    je .cmd_select_all
    cmp eax, ID_MENU_SELECT_ALL
    je .cmd_select_all

    ; Font Formatting Commands
    cmp eax, ID_BTN_BOLD
    je .cmd_bold
    cmp eax, ID_MENU_FMT_BOLD
    je .cmd_bold
    cmp eax, ID_BTN_ITALIC
    je .cmd_italic
    cmp eax, ID_MENU_FMT_ITALIC
    je .cmd_italic
    cmp eax, ID_BTN_UNDERLINE
    je .cmd_under
    cmp eax, ID_MENU_FMT_UNDER
    je .cmd_under
    cmp eax, ID_BTN_STRIKE
    je .cmd_strike
    cmp eax, ID_MENU_FMT_STRIKE
    je .cmd_strike
    cmp eax, ID_BTN_FONT_INC
    je .cmd_font_inc
    cmp eax, ID_MENU_FMT_INC
    je .cmd_font_inc
    cmp eax, ID_BTN_FONT_DEC
    je .cmd_font_dec
    cmp eax, ID_MENU_FMT_DEC
    je .cmd_font_dec
    cmp eax, ID_BTN_FONT_COLOR
    je .cmd_font_color
    cmp eax, ID_MENU_FONT_COLOR
    je .cmd_font_color
    cmp eax, ID_BTN_HIGHLIGHT
    je .cmd_highlight
    cmp eax, ID_MENU_HIGHLIGHT
    je .cmd_highlight

    ; Paragraph Alignment, Lists & Indents
    cmp eax, ID_BTN_ALIGN_LEFT
    je .cmd_align_l
    cmp eax, ID_MENU_ALIGN_L
    je .cmd_align_l
    cmp eax, ID_BTN_ALIGN_CENTER
    je .cmd_align_c
    cmp eax, ID_MENU_ALIGN_C
    je .cmd_align_c
    cmp eax, ID_BTN_ALIGN_RIGHT
    je .cmd_align_r
    cmp eax, ID_MENU_ALIGN_R
    je .cmd_align_r
    cmp eax, ID_BTN_ALIGN_JUST
    je .cmd_align_j
    cmp eax, ID_MENU_ALIGN_J
    je .cmd_align_j
    cmp eax, ID_BTN_BULLETS
    je .cmd_bullets
    cmp eax, ID_BTN_NUMBERING
    je .cmd_numbering
    cmp eax, ID_MENU_BULLETS
    je .cmd_bullets
    cmp eax, ID_BTN_INDENT_INC
    je .cmd_indent_inc
    cmp eax, ID_BTN_LAY_IND_L
    je .cmd_indent_inc
    cmp eax, ID_BTN_INDENT_DEC
    je .cmd_indent_dec
    cmp eax, ID_BTN_LAY_IND_R
    je .cmd_lay_ind_r
    cmp eax, ID_BTN_LINE_SPACE
    je .cmd_line_space
    cmp eax, ID_BTN_LAY_SPC_BEF
    je .cmd_spc_bef
    cmp eax, ID_BTN_LAY_SPC_AFT
    je .cmd_spc_aft
    cmp eax, ID_MENU_FONT_DLG
    je .cmd_font_dialog
    cmp eax, ID_MENU_PARA_DLG
    je .cmd_para_dialog
    cmp eax, ID_MENU_LSPC_10
    je .cmd_lspc_10
    cmp eax, ID_MENU_LSPC_115
    je .cmd_lspc_115
    cmp eax, ID_MENU_LSPC_15
    je .cmd_lspc_15
    cmp eax, ID_MENU_LSPC_20
    je .cmd_lspc_20
    cmp eax, ID_MENU_SPC_BEF
    je .cmd_spc_bef_tog
    cmp eax, ID_MENU_SPC_AFT
    je .cmd_spc_aft

    ; Styles Gallery (Normal, No Space, H1, H2, H3)
    cmp eax, ID_BTN_STYLE_NORM
    je .cmd_style_preset
    cmp eax, ID_BTN_STYLE_NOSP
    je .cmd_style_preset
    cmp eax, ID_BTN_STYLE_H1
    je .cmd_style_preset
    cmp eax, ID_BTN_STYLE_H2
    je .cmd_style_preset
    cmp eax, ID_BTN_STYLE_H3
    je .cmd_style_preset

    ; Search & Editing
    cmp eax, ID_BTN_SEARCH_GO
    je .cmd_search_go
    cmp eax, ID_BTN_FIND
    je .cmd_find_dialog
    cmp eax, ID_MENU_FIND
    je .cmd_find_dialog
    cmp eax, ID_BTN_REPLACE
    je .cmd_replace_dialog
    cmp eax, ID_MENU_REPLACE
    je .cmd_replace_dialog

    ; Insert Tab Actions
    cmp eax, ID_BTN_INS_COVER
    je .cmd_ins_cover
    cmp eax, ID_BTN_INS_BREAK
    je .cmd_ins_break
    cmp eax, ID_MENU_INS_BREAK
    je .cmd_ins_break
    cmp eax, ID_BTN_INS_TABLE
    je .cmd_ins_table
    cmp eax, ID_MENU_INS_TABLE
    je .cmd_ins_table
    cmp eax, ID_MENU_TBL_DIALOG
    je .cmd_tbl_dialog
    cmp eax, ID_MENU_TBL_STANDARD
    je .cmd_tbl_standard
    cmp eax, ID_MENU_TBL_NO_BORDERS
    je .cmd_tbl_no_borders
    cmp eax, ID_MENU_TBL_MERGED_HDR
    je .cmd_tbl_merged_hdr
    cmp eax, ID_MENU_TBL_ASYM_FORM
    je .cmd_tbl_asym_form
    cmp eax, ID_MENU_TBL_HORIZONTAL
    je .cmd_tbl_horizontal
    cmp eax, ID_MENU_TBL_OUTLINE
    je .cmd_tbl_outline
    cmp eax, ID_MENU_TBL_MERGED_ROWS
    je .cmd_tbl_merged_rows
    cmp eax, ID_MENU_TBL_COMPLEX
    je .cmd_tbl_complex
    cmp eax, ID_MENU_TBL_DOUBLE
    je .cmd_tbl_double
    cmp eax, ID_MENU_TBL_DOTTED
    je .cmd_tbl_dotted
    cmp eax, ID_MENU_TBL_DASHED
    je .cmd_tbl_dashed
    cmp eax, ID_MENU_TBL_THICK
    je .cmd_tbl_thick
    cmp eax, ID_MENU_TBL_WAVY
    je .cmd_tbl_wavy
    cmp eax, ID_MENU_HIGHLIGHT_CUSTOM
    je .cmd_highlight_custom
    cmp eax, ID_BTN_INS_PICTURE
    je .cmd_ins_pic
    cmp eax, ID_MENU_INS_PICTURE
    je .cmd_ins_pic
    cmp eax, ID_BTN_INS_SHAPES
    je .cmd_ins_shape
    cmp eax, ID_BTN_INS_LINK
    je .cmd_ins_link
    cmp eax, ID_BTN_INS_BOOKMARK
    je .cmd_ins_bmk
    cmp eax, ID_BTN_INS_HEADER
    je .cmd_ins_hdr
    cmp eax, ID_BTN_INS_FOOTER
    je .cmd_ins_ftr
    cmp eax, ID_BTN_INS_PAGENUM
    je .cmd_ins_pgn
    cmp eax, ID_BTN_INS_DATE
    je .cmd_ins_date
    cmp eax, ID_MENU_INS_DATE
    je .cmd_ins_date
    cmp eax, ID_BTN_INS_SYMBOL
    je .cmd_ins_sym
    cmp eax, ID_MENU_INS_SYMBOL
    je .cmd_ins_sym
    cmp eax, ID_BTN_INS_HRULE
    je .cmd_ins_hrule
    cmp eax, ID_BTN_INS_EQUATION
    je .cmd_ins_equation
    cmp eax, ID_MENU_INS_EQUATION
    je .cmd_ins_equation
    cmp eax, ID_MENU_EDIT_EQUATION
    je .cmd_edit_equation
    cmp eax, ID_MENU_EQ_DIALOG
    je .cmd_eq_dialog
    cmp eax, ID_MENU_EQ_QUADRATIC
    je .cmd_eq_quadratic
    cmp eax, ID_MENU_EQ_EULER
    je .cmd_eq_euler
    cmp eax, ID_MENU_EQ_CIRCLE
    je .cmd_eq_circle
    cmp eax, ID_MENU_EQ_PYTHAGORAS
    je .cmd_eq_pythagoras
    cmp eax, ID_MENU_EQ_ENERGY
    je .cmd_eq_energy
    cmp eax, ID_MENU_EQ_INTEGRAL
    je .cmd_eq_integral
    cmp eax, ID_MENU_EQ_SUM
    je .cmd_eq_sum
    cmp eax, ID_MENU_EQ_FRACTION
    je .cmd_eq_fraction
    cmp eax, ID_MENU_EQ_RADICAL
    je .cmd_eq_radical
    cmp eax, ID_BTN_INS_FORMULA
    je .cmd_edit_equation
    cmp eax, ID_MENU_INS_FORMULA
    je .cmd_ins_formula

    ; Layout Tab Actions
    cmp eax, ID_BTN_LAY_MARGINS
    je .cmd_lay_margins
    cmp eax, ID_BTN_LAY_ORIENT
    je .cmd_lay_orient
    cmp eax, ID_MENU_ORIENT_PORTRAIT
    je .cmd_orient_portrait
    cmp eax, ID_MENU_ORIENT_LANDSCAPE
    je .cmd_orient_landscape
    cmp eax, ID_MENU_MRG_NORMAL
    je .cmd_mrg_norm
    cmp eax, ID_MENU_MRG_NARROW
    je .mrg_narrow
    cmp eax, ID_MENU_MRG_WIDE
    je .mrg_wide
    cmp eax, ID_BTN_LAY_SIZE
    je .cmd_lay_size
    cmp eax, ID_BTN_LAY_COLS
    je .cmd_lay_cols
    cmp eax, ID_BTN_LAY_BG_WHITE
    je .cmd_bg_white
    cmp eax, ID_BTN_LAY_BG_SEPIA
    je .cmd_bg_sepia
    cmp eax, ID_BTN_LAY_BG_MINT
    je .cmd_bg_mint

    ; References Tab Actions
    cmp eax, ID_BTN_REF_TOC
    je .cmd_ins_toc
    cmp eax, ID_MENU_INS_TOC
    je .cmd_ins_toc
    cmp eax, ID_BTN_REF_UPD_TOC
    je .cmd_ins_toc
    cmp eax, ID_BTN_REF_ADD_TXT
    je .cmd_ref_add_h1
    cmp eax, ID_BTN_REF_FOOTNOTE
    je .cmd_ref_footnote
    cmp eax, ID_BTN_REF_ENDNOTE
    je .cmd_ref_endnote
    cmp eax, ID_BTN_REF_CITE
    je .cmd_ref_cite
    cmp eax, ID_BTN_REF_BIBLIO
    je .cmd_ref_biblio
    cmp eax, ID_BTN_REF_CAPTION
    je .cmd_ref_caption

    ; Review Tab Actions
    cmp eax, ID_BTN_REV_SPELL
    je .cmd_rev_spell
    cmp eax, ID_BTN_REV_THESAUR
    je .cmd_word_count
    cmp eax, ID_BTN_REV_WORDCNT
    je .cmd_word_count
    cmp eax, ID_MENU_WORD_COUNT
    je .cmd_word_count
    cmp eax, ID_BTN_REV_READ
    je .cmd_word_count
    cmp eax, ID_BTN_REV_ACCESS
    je .cmd_rev_spell
    cmp eax, ID_BTN_REV_NEW_CMT
    je .cmd_ins_comment
    cmp eax, ID_MENU_INS_COMMENT
    je .cmd_ins_comment
    cmp eax, ID_BTN_REV_DEL_CMT
    je .cmd_clear_fmt
    cmp eax, ID_BTN_REV_TRACK
    je .cmd_rev_track
    cmp eax, ID_BTN_REV_ACCEPT
    je .cmd_rev_accept

    ; View Tab Actions
    cmp eax, ID_BTN_VIEW_READ
    je .cmd_lay_size
    cmp eax, ID_BTN_VIEW_PRINT
    je .cmd_lay_size
    cmp eax, ID_BTN_VIEW_WEB
    je .cmd_lay_orient
    cmp eax, ID_BTN_VIEW_RULER
    je .cmd_toggle_ruler
    cmp eax, ID_MENU_VIEW_RULER
    je .cmd_toggle_ruler
    cmp eax, ID_BTN_VIEW_NAVPANE
    je .cmd_word_count
    cmp eax, ID_BTN_VIEW_ZOOM_IN
    je .cmd_zoom_in
    cmp eax, ID_MENU_ZOOM_IN
    je .cmd_zoom_in
    cmp eax, ID_BTN_VIEW_ZOOM_OUT
    je .cmd_zoom_out
    cmp eax, ID_MENU_ZOOM_OUT
    je .cmd_zoom_out
    cmp eax, ID_BTN_VIEW_ZOOM100
    je .cmd_zoom_100
    cmp eax, ID_MENU_ZOOM_100
    je .cmd_zoom_100
    cmp eax, ID_BTN_VIEW_PAGEW
    je .cmd_lay_orient

    ; Help Tab Actions
    cmp eax, ID_BTN_HELP_GUIDE
    je .cmd_asm_info
    cmp eax, ID_MENU_ASM_INFO
    je .cmd_asm_info
    cmp eax, ID_BTN_HELP_KEYS
    je .cmd_shortcuts
    cmp eax, ID_MENU_SHORTCUTS
    je .cmd_shortcuts
    cmp eax, ID_BTN_HELP_ASM
    je .cmd_asm_bench
    cmp eax, ID_MENU_ASM_BENCH
    je .cmd_asm_bench
    cmp eax, ID_BTN_HELP_ABOUT
    je .cmd_about
    cmp eax, ID_MENU_ABOUT
    je .cmd_about

    jmp .ret_zero

; --- Command Handlers ---
.cmd_combo_font:
    cmp edx, CBN_SELCHANGE
    jne .ret_zero
    mov rcx, [hComboFont]
    mov edx, CB_GETCURSEL
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]
    cmp eax, 0
    jl .ret_zero
    mov r8d, eax
    mov rcx, [hComboFont]
    mov edx, CB_GETLBTEXT
    lea r9, [szTemp]
    call [SendMessageA]
    lea rcx, [szTemp]
    call EditorSetFontFamily
    jmp .ret_zero

.cmd_combo_size:
    cmp edx, CBN_SELCHANGE
    jne .check_size_edit
    mov rcx, [hComboSize]
    mov edx, CB_GETCURSEL
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]
    cmp eax, 0
    jl .ret_zero
    cmp eax, 15
    jg .ret_zero
    lea rdx, [font_size_vals]
    mov ecx, [rdx + rax*4]
    call EditorSetFontSizePt
    jmp .ret_zero

.check_size_edit:
    cmp edx, CBN_KILLFOCUS
    je .read_typed_size
    cmp edx, CBN_EDITCHANGE
    jne .ret_zero
.read_typed_size:
    mov rcx, [hComboSize]
    lea rdx, [szTemp]
    mov r8d, 16
    call [GetWindowTextA]
    lea rcx, [szTemp]
    call [atoi]
    cmp eax, 4
    jl .ret_zero
    cmp eax, 144
    jg .ret_zero
    mov ecx, eax
    call EditorSetFontSizePt
    jmp .ret_zero

.cmd_new:
    call DoFileNew
    jmp .ret_zero
.cmd_open:
    call DoFileOpen
    jmp .ret_zero
.cmd_open_demo:
    call LoadDemoDocument
    jmp .ret_zero
.cmd_save:
    call DoFileSave
    jmp .ret_zero
.cmd_saveas:
    call DoFileSaveAs
    jmp .ret_zero
.cmd_export_pdf:
    call DoExportPdf
    jmp .ret_zero
.cmd_exit:
    mov rcx, [hWnd]
    mov edx, WM_CLOSE
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]
    jmp .ret_zero

.cmd_undo:
    mov rcx, [hEditor]
    mov edx, EM_UNDO
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]
    call UpdateDocumentStats
    jmp .ret_zero
.cmd_redo:
    mov rcx, [hEditor]
    mov edx, EM_REDO
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]
    call UpdateDocumentStats
    jmp .ret_zero
.cmd_cut:
    mov rcx, [hEditor]
    mov edx, WM_CUT
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]
    call UpdateDocumentStats
    jmp .ret_zero
.cmd_copy:
    mov rcx, [hEditor]
    mov edx, WM_COPY
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]
    jmp .ret_zero
.cmd_paste:
    mov rcx, [hEditor]
    mov edx, WM_PASTE
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]
    call UpdateDocumentStats
    jmp .ret_zero
.cmd_painter:
    call EditorFormatPainter
    jmp .ret_zero
.cmd_clear_fmt:
    call EditorClearFormatting
    jmp .ret_zero
.cmd_select_all:
    mov rcx, [hEditor]
    mov edx, EM_SETSEL
    xor r8d, r8d
    mov r9d, -1
    call [SendMessageA]
    mov rcx, [hEditor]
    call [SetFocus]
    jmp .ret_zero

.cmd_bold:
    mov ecx, CFM_BOLD
    mov edx, CFE_BOLD
    call EditorToggleCharEffect
    jmp .ret_zero
.cmd_italic:
    mov ecx, CFM_ITALIC
    mov edx, CFE_ITALIC
    call EditorToggleCharEffect
    jmp .ret_zero
.cmd_under:
    mov ecx, CFM_UNDERLINE
    mov edx, CFE_UNDERLINE
    call EditorToggleCharEffect
    jmp .ret_zero
.cmd_strike:
    mov ecx, CFM_STRIKEOUT
    mov edx, CFE_STRIKEOUT
    call EditorToggleCharEffect
    jmp .ret_zero
.cmd_font_inc:
    mov ecx, [cur_font_size_pt]
    add ecx, 2
    call EditorSetFontSizePt
    jmp .ret_zero
.cmd_font_dec:
    mov ecx, [cur_font_size_pt]
    sub ecx, 2
    call EditorSetFontSizePt
    jmp .ret_zero
.cmd_font_color:
    call EditorChooseFontColor
    jmp .ret_zero
.cmd_highlight:
    call EditorCycleHighlight
    jmp .ret_zero

.cmd_align_l:
    mov ecx, PFA_LEFT
    call EditorSetAlignment
    jmp .ret_zero
.cmd_align_c:
    mov ecx, PFA_CENTER
    call EditorSetAlignment
    jmp .ret_zero
.cmd_align_r:
    mov ecx, PFA_RIGHT
    call EditorSetAlignment
    jmp .ret_zero
.cmd_align_j:
    mov ecx, PFA_JUSTIFY
    call EditorSetAlignment
    jmp .ret_zero
.cmd_bullets:
    call EditorToggleBullets
    jmp .ret_zero
.cmd_indent_inc:
    mov ecx, 360
    call EditorAdjustIndent
    jmp .ret_zero
.cmd_indent_dec:
    mov ecx, -360
    call EditorAdjustIndent
    jmp .ret_zero
.cmd_numbering:
    call EditorToggleNumbering
    jmp .ret_zero

.cmd_lay_ind_r:
    mov ecx, 360
    call EditorAdjustRightIndent
    jmp .ret_zero

.cmd_line_space:
    call EditorCycleLineSpacing
    jmp .ret_zero

.cmd_spc_bef:
    call EditorAdjustSpaceBefore
    jmp .ret_zero

.cmd_spc_bef_tog:
    call EditorToggleSpaceBefore12Pt
    jmp .ret_zero

.cmd_spc_aft:
    call EditorAdjustSpaceAfter
    jmp .ret_zero

.cmd_font_dialog:
    call ShowFontDialog
    jmp .ret_zero

.cmd_para_dialog:
    call ShowParagraphDialog
    jmp .ret_zero

.cmd_lspc_10:
    xor ecx, ecx
    call EditorSetLineSpacing
    jmp .ret_zero

.cmd_lspc_115:
    mov ecx, 1
    call EditorSetLineSpacing
    jmp .ret_zero

.cmd_lspc_15:
    mov ecx, 2
    call EditorSetLineSpacing
    jmp .ret_zero

.cmd_lspc_20:
    mov ecx, 3
    call EditorSetLineSpacing
    jmp .ret_zero

.cmd_style_preset:
    mov ecx, eax
    call EditorApplyStylePreset
    jmp .ret_zero

.cmd_search_go:
    call DoFindFromSearchBox
    jmp .ret_zero

.cmd_find_dialog:
    xor ecx, ecx            ; 0 = Find mode
    call ShowFindReplaceDialog
    jmp .ret_zero

.cmd_replace_dialog:
    mov ecx, 1              ; 1 = Replace mode
    call ShowFindReplaceDialog
    jmp .ret_zero

.cmd_ins_cover:
    lea rcx, [snip_cover_page]
    call EditorInsertSnippet
    jmp .ret_zero
.cmd_ins_break:
    lea rcx, [snip_page_break]
    call EditorInsertSnippet
    jmp .ret_zero
.cmd_ins_table:
    call ShowInsertTableDialog
    jmp .ret_zero

.cmd_tbl_dialog:
    call ShowInsertTableDialog
    jmp .ret_zero

.cmd_tbl_standard:
    lea rcx, [snip_table_4x3]
    call EditorInsertSnippet
    jmp .ret_zero

.cmd_tbl_no_borders:
    lea rcx, [snip_table_no_borders]
    call EditorInsertSnippet
    jmp .ret_zero

.cmd_tbl_merged_hdr:
    lea rcx, [snip_table_merged_hdr]
    call EditorInsertSnippet
    jmp .ret_zero

.cmd_tbl_asym_form:
    lea rcx, [snip_table_asym_form]
    call EditorInsertSnippet
    jmp .ret_zero

.cmd_tbl_horizontal:
    lea rcx, [snip_table_horiz]
    call EditorInsertSnippet
    jmp .ret_zero

.cmd_tbl_outline:
    lea rcx, [snip_table_outline]
    call EditorInsertSnippet
    jmp .ret_zero

.cmd_tbl_merged_rows:
    lea rcx, [snip_table_merged_rows]
    call EditorInsertSnippet
    jmp .ret_zero

.cmd_tbl_complex:
    lea rcx, [snip_table_complex_matrix]
    call EditorInsertSnippet
    jmp .ret_zero

.cmd_tbl_double:
    lea rcx, [snip_table_double]
    call EditorInsertSnippet
    jmp .ret_zero

.cmd_tbl_dotted:
    lea rcx, [snip_table_dotted]
    call EditorInsertSnippet
    jmp .ret_zero

.cmd_tbl_dashed:
    lea rcx, [snip_table_dashed]
    call EditorInsertSnippet
    jmp .ret_zero

.cmd_tbl_thick:
    lea rcx, [snip_table_thick]
    call EditorInsertSnippet
    jmp .ret_zero

.cmd_tbl_wavy:
    lea rcx, [snip_table_wavy]
    call EditorInsertSnippet
    jmp .ret_zero

.cmd_highlight_custom:
    call EditorChooseHighlightColor
    jmp .ret_zero
.cmd_ins_pic:
    call DoInsertPicture
    jmp .ret_zero
.cmd_ins_shape:
    lea rcx, [snip_callout_box]
    call EditorInsertSnippet
    jmp .ret_zero
.cmd_ins_link:
    lea rcx, [snip_hyperlink]
    call EditorInsertSnippet
    jmp .ret_zero
.cmd_ins_bmk:
    lea rcx, [snip_bookmark]
    call EditorInsertSnippet
    jmp .ret_zero
.cmd_ins_hdr:
    lea rcx, [snip_header]
    call EditorInsertSnippet
    jmp .ret_zero
.cmd_ins_ftr:
    lea rcx, [snip_footer]
    call EditorInsertSnippet
    jmp .ret_zero
.cmd_ins_pgn:
    lea rcx, [snip_pagenum]
    call EditorInsertSnippet
    jmp .ret_zero
.cmd_ins_date:
    call DoInsertDateTime
    jmp .ret_zero
.cmd_ins_sym:
    lea rcx, [snip_symbols]
    call EditorInsertSnippet
    jmp .ret_zero
.cmd_ins_hrule:
    lea rcx, [snip_hrule]
    call EditorInsertSnippet
    jmp .ret_zero
.cmd_ins_equation:
    call EditorEditSelectedEquation
    jmp .ret_zero

.cmd_eq_dialog:
    call ShowEquationDialog
    jmp .ret_zero

.cmd_eq_quadratic:
    lea rcx, [snip_eq_quadratic]
    call EditorInsertSnippet
    jmp .ret_zero

.cmd_eq_euler:
    lea rcx, [snip_eq_euler]
    call EditorInsertSnippet
    jmp .ret_zero

.cmd_eq_circle:
    lea rcx, [snip_eq_circle]
    call EditorInsertSnippet
    jmp .ret_zero

.cmd_eq_pythagoras:
    lea rcx, [snip_eq_pythagoras]
    call EditorInsertSnippet
    jmp .ret_zero

.cmd_eq_energy:
    lea rcx, [snip_eq_energy]
    call EditorInsertSnippet
    jmp .ret_zero

.cmd_eq_integral:
    lea rcx, [snip_eq_integral]
    call EditorInsertSnippet
    jmp .ret_zero

.cmd_eq_sum:
    lea rcx, [snip_eq_sum]
    call EditorInsertSnippet
    jmp .ret_zero

.cmd_eq_fraction:
    lea rcx, [snip_eq_fraction]
    call EditorInsertSnippet
    jmp .ret_zero

.cmd_eq_radical:
    lea rcx, [snip_eq_radical]
    call EditorInsertSnippet
    jmp .ret_zero

.cmd_edit_equation:
    call EditorEditSelectedEquation
    jmp .ret_zero

.cmd_ins_formula:
    lea rcx, [snip_table_formula]
    call EditorInsertSnippet
    jmp .ret_zero

.cmd_lay_margins:
    ; Toggle between Normal (72px), Narrow (38px), and Wide (108px) page margins
    mov eax, [cur_margin_px]
    cmp eax, 72
    je .mrg_narrow
    cmp eax, 38
    je .mrg_wide
    mov dword [cur_margin_px], 72
    jmp .relayout_page
.mrg_narrow:
    mov dword [cur_margin_px], 38
    jmp .relayout_page
.mrg_wide:
    mov dword [cur_margin_px], 108
    jmp .relayout_page

.cmd_lay_orient:
    ; Toggle Portrait (820px) vs Landscape (1060px) A4 page width
    cmp dword [cur_page_width], 820
    jne .set_portrait
    mov dword [cur_page_width], 1060
    jmp .relayout_page
.set_portrait:
    mov dword [cur_page_width], 820
    jmp .relayout_page

.cmd_orient_portrait:
    mov dword [cur_page_width], 820
    jmp .relayout_page

.cmd_orient_landscape:
    mov dword [cur_page_width], 1060
    jmp .relayout_page

.cmd_mrg_norm:
    mov dword [cur_margin_px], 72
    jmp .relayout_page

.cmd_lay_size:
    mov dword [cur_page_width], 820
    mov dword [cur_margin_px], 72
    jmp .relayout_page

.cmd_lay_cols:
    mov dword [cur_margin_px], 48
.relayout_page:
    mov rcx, [hWnd]
    lea rdx, [rcGlyphTemp]
    call [GetClientRect]
    mov eax, [rcGlyphTemp+12]
    shl eax, 16
    or eax, [rcGlyphTemp+8]
    mov rcx, [hWnd]
    mov edx, WM_SIZE
    xor r8d, r8d
    mov r9d, eax
    call [SendMessageA]
    call UpdateStatusZoom
    jmp .ret_zero

.cmd_bg_white:
    mov ecx, 00FFFFFFh      ; Pure White (#FFFFFF)
    call EditorSetPageBgColor
    jmp .ret_zero
.cmd_bg_sepia:
    mov ecx, 00E7F6FDh      ; Warm Sepia (#FDF6E7 -> BGR 0x00E7F6FD)
    call EditorSetPageBgColor
    jmp .ret_zero
.cmd_bg_mint:
    mov ecx, 00F4FAF0h      ; Soft Mint (#F0FAF4 -> BGR 0x00F4FAF0)
    call EditorSetPageBgColor
    jmp .ret_zero

.cmd_ins_toc:
    lea rcx, [snip_toc]
    call EditorInsertSnippet
    jmp .ret_zero
.cmd_ref_add_h1:
    mov ecx, ID_BTN_STYLE_H1
    call EditorApplyStylePreset
    jmp .ret_zero
.cmd_ref_footnote:
    lea rcx, [snip_footnote]
    call EditorInsertSnippet
    lea rcx, [snip_footnote_body]
    call EditorInsertSnippet
    jmp .ret_zero
.cmd_ref_endnote:
    lea rcx, [snip_endnote]
    call EditorInsertSnippet
    jmp .ret_zero
.cmd_ref_cite:
    lea rcx, [snip_citation]
    call EditorInsertSnippet
    jmp .ret_zero
.cmd_ref_biblio:
    lea rcx, [snip_biblio]
    call EditorInsertSnippet
    jmp .ret_zero
.cmd_ref_caption:
    lea rcx, [snip_caption]
    call EditorInsertSnippet
    jmp .ret_zero

.cmd_rev_spell:
    lea rcx, [msg_spell_ok]
    call ShowInfoStatus
    mov rcx, [hWnd]
    lea rdx, [msg_spell_ok]
    lea r8, [dlg_wc_title]
    mov r9d, MB_OK or MB_ICONINFORMATION
    call ShowAppMessageBox
    jmp .ret_zero
.cmd_ins_comment:
    lea rcx, [snip_comment]
    call EditorInsertSnippet
    jmp .ret_zero
.cmd_rev_track:
    xor dword [track_changes], 1
    cmp dword [track_changes], 1
    je .trk_on
    lea rcx, [msg_track_off]
    call ShowInfoStatus
    jmp .ret_zero
.trk_on:
    lea rcx, [msg_track_on]
    call ShowInfoStatus
    jmp .ret_zero
.cmd_rev_accept:
    mov dword [track_changes], 0
    lea rcx, [sb_ready_txt]
    call ShowInfoStatus
    jmp .ret_zero

.cmd_toggle_ruler:
    xor dword [show_ruler], 1
    mov rcx, [hRulerBar]
    mov edx, [show_ruler]
    test edx, edx
    jz @f
    mov edx, 5              ; SW_SHOW
@@:
    call [ShowWindow]
    jmp .relayout_page

.cmd_zoom_in:
    mov ecx, [cur_zoom_pct]
    add ecx, 10
    call EditorSetZoom
    jmp .ret_zero
.cmd_zoom_out:
    mov ecx, [cur_zoom_pct]
    sub ecx, 10
    call EditorSetZoom
    jmp .ret_zero
.cmd_zoom_100:
    mov ecx, 100
    call EditorSetZoom
    jmp .ret_zero

.cmd_word_count:
    call ShowWordCountDialog
    jmp .ret_zero
.cmd_asm_bench:
    call RunAsmBenchmarkDialog
    jmp .ret_zero
.cmd_shortcuts:
    call ShowShortcutsDialog
    jmp .ret_zero
.cmd_asm_info:
    call ShowAsmArchitectureDialog
    jmp .ret_zero
.cmd_about:
    call ShowAboutDialog
    jmp .ret_zero
; -----------------------------------------------------------------------------
; Vertical Ruler Dragging & Cursor Interaction (x = 4..26)
; -----------------------------------------------------------------------------
.on_setcursor:
    cmp dword [v_ruler_dragging], 0
    jne .v_ruler_cursor_ns

    cmp dword [show_ruler], 0
    jz .def_proc

    lea rcx, [rbp-70h]
    call [GetCursorPos]
    mov rcx, [hWnd]
    lea rdx, [rbp-70h]
    call [ScreenToClient]
    movsx eax, word [rbp-70h]       ; client x
    movsx edx, word [rbp-6Eh]       ; client y

    cmp eax, 4
    jl .def_proc
    cmp eax, 26
    jg .def_proc

    mov ecx, [page_rect_top]
    add ecx, [cur_top_margin_px]    ; tm_y
    sub edx, ecx
    cmp edx, -6
    jl .def_proc
    cmp edx, 6
    jg .def_proc

.v_ruler_cursor_ns:
    mov rcx, [hCursorSizeNS]
    test rcx, rcx
    jz .def_proc
    call [SetCursor]
    mov eax, 1
    jmp .wnd_done

.on_lbuttondown:
    cmp dword [show_ruler], 0
    jz .def_proc

    movsx eax, r9w                 ; client x (lParam)
    mov edx, r9d
    shr edx, 16
    movsx edx, dx                  ; client y (lParam)

    cmp eax, 4
    jl .def_proc
    cmp eax, 26
    jg .def_proc

    mov ecx, [page_rect_top]
    add ecx, [cur_top_margin_px]    ; tm_y
    sub edx, ecx
    cmp edx, -8
    jl .def_proc
    cmp edx, 8
    jg .def_proc

    ; Start vertical ruler dragging
    mov dword [v_ruler_dragging], 1
    mov rcx, [hWnd]
    call [SetCapture]
    mov rcx, [hCursorSizeNS]
    test rcx, rcx
    jz @f
    call [SetCursor]
@@:
    xor eax, eax
    jmp .wnd_done

.on_mousemove:
    cmp dword [v_ruler_dragging], 0
    jz .def_proc

    mov edx, r9d
    shr edx, 16
    movsx edx, dx                  ; client y
    sub edx, [page_rect_top]       ; new_tm = y - page_rect_top
    cmp edx, 20
    jge @f
    mov edx, 20
@@:
    cmp edx, 160
    jle @f
    mov edx, 160
@@:
    cmp edx, [cur_top_margin_px]
    je .v_drag_set_cur
    mov [cur_top_margin_px], edx
    call RelayoutCanvasAfterRulerDrag

.v_drag_set_cur:
    mov rcx, [hCursorSizeNS]
    test rcx, rcx
    jz @f
    call [SetCursor]
@@:
    xor eax, eax
    jmp .wnd_done

.on_lbuttonup:
.on_capturechanged:
    cmp dword [v_ruler_dragging], 0
    jz .def_proc
    mov dword [v_ruler_dragging], 0
    xor ecx, ecx
    call [ReleaseCapture]
    call RelayoutCanvasAfterRulerDrag
    xor eax, eax
    jmp .wnd_done

.on_lbuttondblclk:
    ; Check if double click on vertical ruler (x <= 32)
    movsx eax, word [rbp-58h]       ; LOWORD(lParam) = client x
    cmp eax, 32
    jg .def_proc
    call ShowParagraphDialog
    xor eax, eax
    jmp .wnd_done

.on_destroy:
    mov rcx, [hContextMenu]
    test rcx, rcx
    jz @f
    call [DestroyMenu]
@@:
    call CleanupRibbonGdiResources
    xor ecx, ecx
    call [PostQuitMessage]
    xor eax, eax
    jmp .wnd_done

.ret_zero:
    xor eax, eax

.wnd_done:
    mov rbx, [rbp-08h]
    mov rsi, [rbp-10h]
    mov rdi, [rbp-18h]
    mov r12, [rbp-20h]
    mov r13, [rbp-28h]
    mov r14, [rbp-30h]
    mov r15, [rbp-38h]
    leave
    ret


; =============================================================================
; Include Modular Subsystems & Shared x86-64 Assembly Parsing Kernel
; =============================================================================
include 'zlib_fast.inc'
include 'zip_ooxml.inc'
include 'xml_fast.inc'
include 'docx_parse.inc'
include 'menu.inc'
include 'ribbon.inc'
include 'editor.inc'
include 'file_io.inc'
include 'dialogs.inc'
include 'import.inc'
include 'rsrc.inc'
