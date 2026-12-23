; ==============================================================================
; FASM Modern SDK - Win32/GDI32 Software Framebuffer & Game Loop (x86-64)
; File: include/pygame_win64.inc
; Pure Win32/GDI32 pygame-style window, events, input, and 32-bit BGRA surface
; ==============================================================================

proc FasmGfxFill uses rdi, pPixels, pixelCount, colorBgra
        test    rcx, rcx
        jz      .f_done
        test    rdx, rdx
        jle     .f_done
        mov     rdi, rcx
        mov     rcx, rdx
        mov     eax, r8d
        rep     stosd
.f_done:
        ret
endp


proc FasmGfxSetPixel, pPixels, width, height, x, y, colorBgra
        ; RCX=pPixels, RDX=width, R8=height, R9=x, [rbp+48]=y, [rbp+56]=color
        test    r9, r9
        jl      .sp_ret
        cmp     r9, rdx
        jge     .sp_ret
        mov     r10, [rbp + 48]
        test    r10, r10
        jl      .sp_ret
        cmp     r10, r8
        jge     .sp_ret
        imul    r10, rdx
        add     r10, r9
        mov     eax, dword [rbp + 56]
        mov     [rcx + r10 * 4], eax
.sp_ret:
        ret
endp


proc FasmGfxGetPixel, pPixels, width, height, x, y
        test    r9, r9
        jl      .gp_zero
        cmp     r9, rdx
        jge     .gp_zero
        mov     r10, [rbp + 48]
        test    r10, r10
        jl      .gp_zero
        cmp     r10, r8
        jge     .gp_zero
        imul    r10, rdx
        add     r10, r9
        mov     eax, [rcx + r10 * 4]
        ret
.gp_zero:
        xor     eax, eax
        ret
endp


proc FasmGfxDrawRect uses rbx rsi rdi r12 r13 r14 r15, pPixels, width, height, rx, ry, rw, rh, colorBgra
        mov     r12, rcx                ; pPixels
        mov     r13, rdx                ; width
        mov     r14, r8                 ; height
        mov     rbx, r9                 ; x0
        mov     rsi, [rbp + 48]         ; y0
        mov     rdi, [rbp + 56]         ; rw
        add     rdi, rbx                ; x1
        mov     r15, [rbp + 64]         ; rh
        add     r15, rsi                ; y1
        mov     r10d, dword [rbp + 72]  ; color
        ; Clamp to [0, width) x [0, height)
        test    rbx, rbx
        jge     @f
        xor     rbx, rbx
@@:
        cmp     rdi, r13
        jle     @f
        mov     rdi, r13
@@:
        test    rsi, rsi
        jge     @f
        xor     rsi, rsi
@@:
        cmp     r15, r14
        jle     @f
        mov     r15, r14
@@:
        cmp     rbx, rdi
        jge     .dr_done
        cmp     rsi, r15
        jge     .dr_done
        sub     rdi, rbx                ; clipped span width
.dr_row:
        cmp     rsi, r15
        jge     .dr_done
        mov     rax, rsi
        imul    rax, r13
        add     rax, rbx
        lea     r11, [r12 + rax * 4]
        xor     ecx, ecx
.dr_col:
        cmp     rcx, rdi
        jge     .dr_next
        mov     [r11 + rcx * 4], r10d
        inc     rcx
        jmp     .dr_col
.dr_next:
        inc     rsi
        jmp     .dr_row
.dr_done:
        ret
endp


proc FasmGfxDrawCircle uses rbx rsi rdi r12 r13 r14 r15, pPixels, width, height, ccx, ccy, rad, colorBgra
        mov     r12, rcx                ; pPixels
        mov     r13, rdx                ; width
        mov     r14, r8                 ; height
        mov     r15, [rbp + 56]         ; rad
        test    r15, r15
        jl      .dc_done
        mov     rbx, r15
        imul    rbx, r15                ; rad^2
        mov     rsi, r15
        neg     rsi                     ; dy = -rad
.dc_y:
        cmp     rsi, r15
        jg      .dc_done
        mov     r10, [rbp + 48]
        add     r10, rsi                ; py = cy + dy
        test    r10, r10
        jl      .dc_y_next
        cmp     r10, r14
        jge     .dc_y_next
        mov     rdi, r15
        neg     rdi                     ; dx = -rad
.dc_x:
        cmp     rdi, r15
        jg      .dc_y_next
        mov     rax, rdi
        imul    rax, rdi
        mov     r11, rsi
        imul    r11, rsi
        add     rax, r11
        cmp     rax, rbx
        jg      .dc_x_next
        mov     r11, r9
        add     r11, rdi                ; px = cx + dx
        test    r11, r11
        jl      .dc_x_next
        cmp     r11, r13
        jge     .dc_x_next
        mov     rax, r10
        imul    rax, r13
        add     rax, r11
        mov     ecx, dword [rbp + 64]
        mov     [r12 + rax * 4], ecx
.dc_x_next:
        inc     rdi
        jmp     .dc_x
.dc_y_next:
        inc     rsi
        jmp     .dc_y
.dc_done:
        ret
endp


proc FasmGfxDrawLine uses rbx rsi rdi r12 r13 r14 r15, pPixels, width, height, x0, y0, x1, y1, colorBgra
        local   ldx:QWORD, ldy:QWORD, sx:QWORD, sy:QWORD, err:QWORD, e2:QWORD
        mov     r12, rcx                ; pPixels
        mov     r13, rdx                ; width
        mov     r14, r8                 ; height
        mov     rbx, r9                 ; x0
        mov     rsi, [rbp + 48]         ; y0
        mov     rdi, [rbp + 56]         ; x1
        mov     r15, [rbp + 64]         ; y1

        mov     rax, rdi
        sub     rax, rbx
        mov     rcx, 1
        jge     @f
        neg     rax
        mov     rcx, -1
@@:
        mov     [ldx], rax
        mov     [sx], rcx

        mov     rax, r15
        sub     rax, rsi
        mov     rcx, 1
        jge     @f
        neg     rax
        mov     rcx, -1
@@:
        neg     rax
        mov     [ldy], rax
        mov     [sy], rcx

        mov     rax, [ldx]
        add     rax, [ldy]
        mov     [err], rax
.dl_loop:
        test    rbx, rbx
        jl      .dl_skip
        cmp     rbx, r13
        jge     .dl_skip
        test    rsi, rsi
        jl      .dl_skip
        cmp     rsi, r14
        jge     .dl_skip
        mov     rax, rsi
        imul    rax, r13
        add     rax, rbx
        mov     ecx, dword [rbp + 72]
        mov     [r12 + rax * 4], ecx
.dl_skip:
        cmp     rbx, rdi
        jne     .dl_step
        cmp     rsi, r15
        je      .dl_done
.dl_step:
        mov     rax, [err]
        add     rax, rax
        mov     [e2], rax
        cmp     rax, [ldy]
        jl      .dl_chk_y
        mov     rcx, [ldy]
        add     [err], rcx
        add     rbx, [sx]
.dl_chk_y:
        mov     rax, [e2]
        cmp     rax, [ldx]
        jg      .dl_loop
        mov     rcx, [ldx]
        add     [err], rcx
        add     rsi, [sy]
        jmp     .dl_loop
.dl_done:
        ret
endp


; ==============================================================================
; Event ring buffer helper (pure leaf, clobbers rax, r10, r11 only)
; RCX=type, RDX=a, R8=b, R9=c
; ==============================================================================
FasmPgEventPush:
        mov     rax, [_pg_ev_head]
        mov     r10, rax
        inc     r10
        and     r10, 63
        cmp     r10, [_pg_ev_tail]
        je      .ep_full
        mov     r11, rax
        shl     r11, 5
        lea     rax, [_pg_ev_q]
        add     rax, r11
        mov     [rax], rcx
        mov     [rax + 8], rdx
        mov     [rax + 16], r8
        mov     [rax + 24], r9
        mov     [_pg_ev_head], r10
.ep_full:
        ret


proc FasmPgWndProc uses rbx, hwnd, umsg, wparam, lparam
        cmp     edx, 5                  ; WM_SIZE
        je      .wp_size
        cmp     edx, 16                 ; WM_CLOSE
        je      .wp_close
        cmp     edx, 2                  ; WM_DESTROY
        je      .wp_destroy
        cmp     edx, 256                ; WM_KEYDOWN
        je      .wp_keydown
        cmp     edx, 257                ; WM_KEYUP
        je      .wp_keyup
        cmp     edx, 258                ; WM_CHAR
        je      .wp_char
        cmp     edx, 513                ; WM_LBUTTONDOWN
        je      .wp_lbutton
        cmp     edx, 514                ; WM_LBUTTONUP
        je      .wp_lbuttonup
        cmp     edx, 516                ; WM_RBUTTONDOWN
        je      .wp_rbutton
        cmp     edx, 517                ; WM_RBUTTONUP
        je      .wp_rbuttonup
        cmp     edx, 519                ; WM_MBUTTONDOWN
        je      .wp_mbutton
        cmp     edx, 520                ; WM_MBUTTONUP
        je      .wp_mbuttonup
        cmp     edx, 522                ; WM_MOUSEWHEEL
        je      .wp_wheel
        cmp     edx, 512                ; WM_MOUSEMOTION
        je      .wp_mouse
        invoke  DefWindowProcW, rcx, rdx, r8, r9
        ret
.wp_size:
        mov     [hwnd], rcx
        mov     [umsg], rdx
        mov     [wparam], r8
        mov     [lparam], r9
        movzx   rdx, r9w                ; new width
        mov     eax, r9d
        shr     eax, 16
        movzx   r8, ax                  ; new height
        mov     rcx, 32769              ; pygame.VIDEORESIZE
        xor     r9d, r9d
        call    FasmPgEventPush
        invoke  DefWindowProcW, [hwnd], [umsg], [wparam], [lparam]
        ret
.wp_keydown:
        mov     [hwnd], rcx
        mov     [umsg], rdx
        mov     [wparam], r8
        mov     [lparam], r9
        mov     rcx, 768                ; pygame.KEYDOWN
        mov     rdx, r8                 ; vk
        xor     r8d, r8d
        xor     r9d, r9d
        call    FasmPgEventPush
        invoke  DefWindowProcW, [hwnd], [umsg], [wparam], [lparam]
        ret
.wp_keyup:
        mov     [hwnd], rcx
        mov     [umsg], rdx
        mov     [wparam], r8
        mov     [lparam], r9
        mov     rcx, 769                ; pygame.KEYUP
        mov     rdx, r8                 ; vk
        xor     r8d, r8d
        xor     r9d, r9d
        call    FasmPgEventPush
        invoke  DefWindowProcW, [hwnd], [umsg], [wparam], [lparam]
        ret
.wp_char:
        mov     [hwnd], rcx
        mov     [umsg], rdx
        mov     [wparam], r8
        mov     [lparam], r9
        mov     rcx, 1027               ; CHAR event (Unicode/ASCII codepoint)
        mov     rdx, r8
        xor     r8d, r8d
        xor     r9d, r9d
        call    FasmPgEventPush
        invoke  DefWindowProcW, [hwnd], [umsg], [wparam], [lparam]
        ret
.wp_lbutton:
        mov     [hwnd], rcx
        mov     [umsg], rdx
        mov     [wparam], r8
        mov     [lparam], r9
        movsx   rdx, r9w
        mov     eax, r9d
        sar     eax, 16
        movsx   r8, ax
        mov     rcx, 1025               ; pygame.MOUSEBUTTONDOWN
        mov     r9, 1
        call    FasmPgEventPush
        invoke  DefWindowProcW, [hwnd], [umsg], [wparam], [lparam]
        ret
.wp_rbutton:
        mov     [hwnd], rcx
        mov     [umsg], rdx
        mov     [wparam], r8
        mov     [lparam], r9
        movsx   rdx, r9w
        mov     eax, r9d
        sar     eax, 16
        movsx   r8, ax
        mov     rcx, 1025               ; pygame.MOUSEBUTTONDOWN
        mov     r9, 3
        call    FasmPgEventPush
        invoke  DefWindowProcW, [hwnd], [umsg], [wparam], [lparam]
        ret
.wp_lbuttonup:
        mov     [hwnd], rcx
        mov     [umsg], rdx
        mov     [wparam], r8
        mov     [lparam], r9
        movsx   rdx, r9w
        mov     eax, r9d
        sar     eax, 16
        movsx   r8, ax
        mov     rcx, 1026               ; pygame.MOUSEBUTTONUP
        mov     r9, 1
        call    FasmPgEventPush
        invoke  DefWindowProcW, [hwnd], [umsg], [wparam], [lparam]
        ret
.wp_rbuttonup:
        mov     [hwnd], rcx
        mov     [umsg], rdx
        mov     [wparam], r8
        mov     [lparam], r9
        movsx   rdx, r9w
        mov     eax, r9d
        sar     eax, 16
        movsx   r8, ax
        mov     rcx, 1026               ; pygame.MOUSEBUTTONUP
        mov     r9, 3
        call    FasmPgEventPush
        invoke  DefWindowProcW, [hwnd], [umsg], [wparam], [lparam]
        ret
.wp_mbutton:
        mov     [hwnd], rcx
        mov     [umsg], rdx
        mov     [wparam], r8
        mov     [lparam], r9
        movsx   rdx, r9w
        mov     eax, r9d
        sar     eax, 16
        movsx   r8, ax
        mov     rcx, 1025               ; pygame.MOUSEBUTTONDOWN
        mov     r9, 2
        call    FasmPgEventPush
        invoke  DefWindowProcW, [hwnd], [umsg], [wparam], [lparam]
        ret
.wp_mbuttonup:
        mov     [hwnd], rcx
        mov     [umsg], rdx
        mov     [wparam], r8
        mov     [lparam], r9
        movsx   rdx, r9w
        mov     eax, r9d
        sar     eax, 16
        movsx   r8, ax
        mov     rcx, 1026               ; pygame.MOUSEBUTTONUP
        mov     r9, 2
        call    FasmPgEventPush
        invoke  DefWindowProcW, [hwnd], [umsg], [wparam], [lparam]
        ret
.wp_wheel:
        mov     [hwnd], rcx
        mov     [umsg], rdx
        mov     [wparam], r8
        mov     [lparam], r9
        mov     eax, r8d
        sar     eax, 16                 ; wheel delta (signed, multiples of 120)
        cdq
        mov     ecx, 120
        idiv    ecx
        movsxd  rdx, eax                ; arg1 = signed notches
        movsx   r8, r9w                 ; arg2 = screen x
        mov     eax, r9d
        sar     eax, 16
        movsx   r9, ax                  ; arg3 = screen y
        mov     rcx, 1028               ; pygame.MOUSEWHEEL
        call    FasmPgEventPush
        invoke  DefWindowProcW, [hwnd], [umsg], [wparam], [lparam]
        ret
.wp_mouse:
        mov     [hwnd], rcx
        mov     [umsg], rdx
        mov     [wparam], r8
        mov     [lparam], r9
        movsx   rdx, r9w
        mov     eax, r9d
        sar     eax, 16
        movsx   r8, ax
        mov     rcx, 1024               ; pygame.MOUSEMOTION
        xor     r9d, r9d
        call    FasmPgEventPush
        invoke  DefWindowProcW, [hwnd], [umsg], [wparam], [lparam]
        ret
.wp_close:
        mov     [hwnd], rcx
        mov     rcx, 256                ; pygame.QUIT
        xor     edx, edx
        xor     r8d, r8d
        xor     r9d, r9d
        call    FasmPgEventPush
        invoke  DestroyWindow, [hwnd]
        xor     eax, eax
        ret
.wp_destroy:
        invoke  PostQuitMessage, 0
        xor     eax, eax
        ret
endp


proc FasmPgOpenWindow uses rbx rsi rdi r12 r13 r14 r15, pClassName, pTitle, width, height
        local   wc:WNDCLASSEX, rc[4]:DWORD, wcls[64]:WORD, wtitle[256]:WORD
        mov     r12, rcx                ; pClassName
        mov     rsi, rdx                ; pTitle
        mov     rbx, r8                 ; width
        mov     rdi, r9                 ; height
        mov     word [wcls], 0
        lea     rax, [wcls]
        invoke  MultiByteToWideChar, 65001, 0, r12, -1, rax, 63
        mov     word [wtitle], 0
        lea     rax, [wtitle]
        invoke  MultiByteToWideChar, 65001, 0, rsi, -1, rax, 255
        invoke  GetModuleHandleA, 0
        mov     r13, rax                ; hInstance
        ; Load embedded PE icon resource ID=1 (big & small) if present
        invoke  GetSystemMetrics, 11    ; SM_CXICON
        mov     r14, rax
        invoke  GetSystemMetrics, 12    ; SM_CYICON
        test    r14, r14
        jg      @f
        mov     r14, 32
@@:
        test    rax, rax
        jg      @f
        mov     rax, 32
@@:
        invoke  LoadImageA, r13, 1, 1, r14d, eax, 8000h ; IMAGE_ICON, LR_SHARED
        mov     r14, rax                ; hIconBig
        invoke  GetSystemMetrics, 49    ; SM_CXSMICON
        mov     r15, rax
        invoke  GetSystemMetrics, 50    ; SM_CYSMICON
        test    r15, r15
        jg      @f
        mov     r15, 16
@@:
        test    rax, rax
        jg      @f
        mov     rax, 16
@@:
        invoke  LoadImageA, r13, 1, 1, r15d, eax, 8000h
        mov     r15, rax                ; hIconSm
        test    r15, r15
        jnz     @f
        mov     r15, r14
@@:
        test    r14, r14
        jnz     @f
        mov     r14, r15
@@:
        lea     rcx, [wc]
        xor     eax, eax
        mov     dword [rcx], 80         ; cbSize
        mov     dword [rcx + 4], 3      ; CS_HREDRAW | CS_VREDRAW
        lea     rdx, [FasmPgWndProc]
        mov     [rcx + 8], rdx          ; lpfnWndProc
        mov     [rcx + 16], rax
        mov     [wc.hInstance], r13
        mov     [wc.hIcon], r14
        invoke  LoadCursorA, 0, 32512   ; IDC_ARROW
        mov     [wc.hCursor], rax
        xor     eax, eax
        mov     [wc.hbrBackground], rax
        mov     [wc.lpszMenuName], rax
        lea     rax, [wcls]
        mov     [wc.lpszClassName], rax
        mov     [wc.hIconSm], r15
        invoke  RegisterClassExW, addr wc
        ; Compute outer window dimensions so client area matches width x height
        mov     dword [rc], 0
        mov     dword [rc + 4], 0
        mov     dword [rc + 8], ebx
        mov     dword [rc + 12], edi
        invoke  AdjustWindowRect, addr rc, 00CF0000h, 0
        mov     ebx, [rc + 8]
        sub     ebx, [rc]
        mov     edi, [rc + 12]
        sub     edi, [rc + 4]
        ; WS_OVERLAPPEDWINDOW | WS_VISIBLE = 0x10CF0000
        lea     r10, [wcls]
        lea     r11, [wtitle]
        invoke  CreateWindowExW, 0, r10, r11, 10CF0000h, 100, 60, rbx, rdi, 0, 0, r13, 0
        test    rax, rax
        jz      .ow_done
        mov     rbx, rax
        test    r14, r14
        jz      @f
        invoke  SendMessageA, rbx, 0080h, 1, r14        ; WM_SETICON, ICON_BIG
@@:
        test    r15, r15
        jz      @f
        invoke  SendMessageA, rbx, 0080h, 0, r15        ; WM_SETICON, ICON_SMALL
@@:
        mov     rcx, rbx
        mov     rdx, rsi
        call    FasmPgSetCaption
        invoke  ShowWindow, rbx, 5      ; SW_SHOW
        invoke  UpdateWindow, rbx
        mov     rax, rbx
.ow_done:
        ret
endp


proc FasmPgSetIcon uses rbx rsi rdi r12 r13 r14 r15, hwnd, pPixels, width, height
        local   bmi[40]:BYTE, ii[32]:BYTE, pBits:QWORD, hdc:QWORD, hbmColor:QWORD, hbmMask:QWORD, hicon:QWORD
        mov     r12, rcx                ; hwnd
        mov     rsi, rdx                ; pPixels
        mov     r13, r8                 ; width
        mov     r14, r9                 ; height
        test    r12, r12
        jz      .si_done
        test    rsi, rsi
        jz      .si_done
        test    r13, r13
        jle     .si_done
        test    r14, r14
        jle     .si_done
        invoke  CreateCompatibleDC, 0
        test    rax, rax
        jz      .si_done
        mov     [hdc], rax
        lea     rdx, [bmi]
        xor     eax, eax
        mov     rcx, 5
.si_clr:
        mov     [rdx + rcx * 8 - 8], rax
        dec     rcx
        jnz     .si_clr
        mov     dword [rdx], 40
        mov     dword [rdx + 4], r13d
        mov     eax, r14d
        neg     eax
        mov     dword [rdx + 8], eax
        mov     word [rdx + 12], 1
        mov     word [rdx + 14], 32
        invoke  CreateDIBSection, [hdc], addr bmi, 0, addr pBits, 0, 0
        test    rax, rax
        jz      .si_deldc
        mov     [hbmColor], rax
        mov     rdi, [pBits]
        mov     rcx, r13
        imul    rcx, r14
        rep     movsd
        invoke  CreateBitmap, r13d, r14d, 1, 1, 0
        test    rax, rax
        jz      .si_delcol
        mov     [hbmMask], rax
        lea     rdx, [ii]
        mov     dword [rdx], 1          ; fIcon = TRUE
        mov     dword [rdx + 4], 0
        mov     dword [rdx + 8], 0
        mov     dword [rdx + 12], 0
        mov     rax, [hbmMask]
        mov     [rdx + 16], rax         ; hbmMask
        mov     rax, [hbmColor]
        mov     [rdx + 24], rax         ; hbmColor
        invoke  CreateIconIndirect, rdx
        mov     [hicon], rax
        invoke  DeleteObject, [hbmMask]
        invoke  DeleteObject, [hbmColor]
        invoke  DeleteDC, [hdc]
        mov     rbx, [hicon]
        test    rbx, rbx
        jz      .si_done
        invoke  SendMessageA, r12, 0080h, 0, rbx        ; ICON_SMALL
        invoke  SendMessageA, r12, 0080h, 1, rbx        ; ICON_BIG
        invoke  SetClassLongPtrA, r12, -14, rbx         ; GCLP_HICON
        invoke  SetClassLongPtrA, r12, -34, rbx         ; GCLP_HICONSM
        ret
.si_delcol:
        invoke  DeleteObject, [hbmColor]
.si_deldc:
        invoke  DeleteDC, [hdc]
.si_done:
        ret
endp


proc FasmPgFlip uses rbx rsi rdi r12 r13, hwnd, pPixels, width, height
        local   bmi[40]:BYTE
        mov     r12, rcx                ; hwnd
        mov     rsi, rdx                ; pPixels
        mov     rbx, r8                 ; width
        mov     rdi, r9                 ; height
        test    r12, r12
        jz      .fl_done
        invoke  GetDC, r12
        test    rax, rax
        jz      .fl_done
        mov     r13, rax                ; hdc
        lea     rdx, [bmi]
        xor     eax, eax
        mov     rcx, 5
.fl_clr:
        mov     [rdx + rcx * 8 - 8], rax
        dec     rcx
        jnz     .fl_clr
        mov     dword [rdx], 40         ; biSize
        mov     dword [rdx + 4], ebx    ; biWidth
        mov     eax, edi
        neg     eax
        mov     dword [rdx + 8], eax    ; -biHeight (top-down DIB)
        mov     word [rdx + 12], 1      ; biPlanes
        mov     word [rdx + 14], 32     ; biBitCount
        invoke  StretchDIBits, r13, 0, 0, rbx, rdi, 0, 0, rbx, rdi, rsi, addr bmi, 0, 00CC0020h
        invoke  ReleaseDC, r12, r13
.fl_done:
        ret
endp


proc FasmPgPollEvents uses rbx, hwnd
        local   msg:MSG
        mov     rbx, rcx
.pe_loop:
        invoke  PeekMessageW, addr msg, 0, 0, 0, 1  ; PM_REMOVE
        test    eax, eax
        jz      .pe_check
        cmp     dword [msg.message], 18             ; WM_QUIT
        je      .pe_quit
        invoke  TranslateMessage, addr msg
        invoke  DispatchMessageW, addr msg
        jmp     .pe_loop
.pe_check:
        test    rbx, rbx
        jz      .pe_quit
        invoke  IsWindow, rbx
        test    eax, eax
        jz      .pe_quit
        mov     eax, 1
        ret
.pe_quit:
        xor     eax, eax
        ret
endp


; ==============================================================================
; Stage 12b: Alpha blending, rounded rect, stroked circle, Unicode GDI32 fonts,
;            event queue pop, caption/cursor/mouse helpers, and WINMM WAV audio.
; ==============================================================================

; Blend helper logic contract: dst ptr in r11, src color in r10d (BGRA), effA in eax (0..255)
; Leaves dst pixel updated in memory. Preserves rbx..r15.

proc FasmGfxBlitAlpha uses rbx rsi rdi r12 r13 r14 r15, pDst, dw, dh, pSrc, sw, sh, dxPos, dyPos, surfAlpha
        local   sy:QWORD, sx:QWORD, dx0:QWORD, dy0:QWORD, copyW:QWORD, copyH:QWORD, effAlpha:QWORD
        mov     r12, rcx                ; pDst
        mov     r13, rdx                ; dw
        mov     r14, r8                 ; dh
        mov     r15, r9                 ; pSrc
        mov     rax, [rbp + 48]         ; sw
        mov     rbx, [rbp + 56]         ; sh
        mov     rsi, [rbp + 64]         ; dxPos
        mov     rdi, [rbp + 72]         ; dyPos
        mov     rcx, [rbp + 80]         ; surfAlpha
        and     rcx, 255
        mov     [effAlpha], rcx
        test    rcx, rcx
        jz      .ba_done
        test    rax, rax
        jle     .ba_done
        test    rbx, rbx
        jle     .ba_done

        ; Compute source & dest clipped bounds
        xor     r10d, r10d              ; sx0
        test    rsi, rsi
        jge     @f
        mov     r10, rsi
        neg     r10
        xor     esi, esi
@@:
        xor     r11d, r11d              ; sy0
        test    rdi, rdi
        jge     @f
        mov     r11, rdi
        neg     r11
        xor     edi, edi
@@:
        sub     rax, r10                ; avail sw
        jle     .ba_done
        sub     rbx, r11                ; avail sh
        jle     .ba_done
        mov     rcx, r13
        sub     rcx, rsi                ; avail dw
        jle     .ba_done
        cmp     rax, rcx
        jle     @f
        mov     rax, rcx
@@:
        mov     rcx, r14
        sub     rcx, rdi                ; avail dh
        jle     .ba_done
        cmp     rbx, rcx
        jle     @f
        mov     rbx, rcx
@@:
        mov     [sx], r10
        mov     [sy], r11
        mov     [dx0], rsi
        mov     [dy0], rdi
        mov     [copyW], rax
        mov     [copyH], rbx
        mov     r14, [rbp + 48]         ; sw

        xor     esi, esi                ; row y
.ba_row:
        cmp     rsi, [copyH]
        jge     .ba_done
        mov     rax, [dy0]
        add     rax, rsi
        imul    rax, r13
        add     rax, [dx0]
        lea     rdi, [r12 + rax * 4]    ; dst row ptr
        mov     rax, [sy]
        add     rax, rsi
        imul    rax, r14
        add     rax, [sx]
        lea     rbx, [r15 + rax * 4]    ; src row ptr
        xor     ecx, ecx                ; col x
.ba_col:
        cmp     rcx, [copyW]
        jge     .ba_next
        mov     r10d, [rbx + rcx * 4]   ; src BGRA
        mov     eax, r10d
        shr     eax, 24                 ; srcA
        imul    rax, [effAlpha]
        mov     rdx, rax
        shr     rdx, 8
        lea     eax, [eax + edx + 1]
        shr     eax, 8                  ; effA = 0..255
        test    eax, eax
        jz      .ba_skip
        cmp     eax, 255
        jne     .ba_blend
        or      r10d, 0FF000000h
        mov     [rdi + rcx * 4], r10d
        jmp     .ba_skip
.ba_blend:
        push    rcx
        push    rsi
        push    rdi
        mov     r8d, eax                ; effA (1..254)
        mov     r9d, 255
        sub     r9d, eax                ; invA
        mov     esi, [rdi + rcx * 4]    ; dst BGRA
        mov     edi, esi
        shr     edi, 24                 ; dstA
        test    edi, edi
        jnz     .ba_blend_chk
        ; dstA == 0: write straight source color with effA
        and     r10d, 00FFFFFFh
        shl     r8d, 24
        or      r10d, r8d
        mov     edx, r10d
        jmp     .ba_blend_store
.ba_blend_chk:
        cmp     edi, 255
        jne     .ba_blend_gen
        ; dstA == 255: fast opaque-dest blend
        ; B
        movzx   eax, r10b
        imul    eax, r8d
        movzx   edx, sil
        imul    edx, r9d
        add     eax, edx
        mov     edx, eax
        shr     edx, 8
        lea     eax, [eax + edx + 1]
        shr     eax, 8
        mov     ecx, eax
        ; G
        mov     eax, r10d
        shr     eax, 8
        and     eax, 255
        imul    eax, r8d
        mov     edx, esi
        shr     edx, 8
        and     edx, 255
        imul    edx, r9d
        add     eax, edx
        mov     edx, eax
        shr     edx, 8
        lea     eax, [eax + edx + 1]
        shr     eax, 8
        shl     eax, 8
        or      ecx, eax
        ; R
        mov     eax, r10d
        shr     eax, 16
        and     eax, 255
        imul    eax, r8d
        mov     edx, esi
        shr     edx, 16
        and     edx, 255
        imul    edx, r9d
        add     eax, edx
        mov     edx, eax
        shr     edx, 8
        lea     eax, [eax + edx + 1]
        shr     eax, 8
        shl     eax, 16
        or      ecx, eax
        or      ecx, 0FF000000h
        mov     edx, ecx
        jmp     .ba_blend_store
.ba_blend_gen:
        ; 0 < dstA < 255: straight-alpha Porter-Duff source-over
        push    r12
        push    r13
        mov     eax, edi
        imul    eax, r9d
        mov     edx, eax
        shr     edx, 8
        lea     eax, [eax + edx + 1]
        shr     eax, 8
        mov     r12d, eax               ; daEff
        lea     r13d, [r8d + r12d]      ; outA
        cmp     r13d, 255
        jle     @f
        mov     r13d, 255
@@:
        ; B
        movzx   eax, r10b
        imul    eax, r8d
        movzx   edx, sil
        imul    edx, r12d
        add     eax, edx
        mov     edx, r13d
        shr     edx, 1
        add     eax, edx
        xor     edx, edx
        div     r13d
        cmp     eax, 255
        jle     @f
        mov     eax, 255
@@:
        mov     ecx, eax
        ; G
        mov     eax, r10d
        shr     eax, 8
        and     eax, 255
        imul    eax, r8d
        mov     edx, esi
        shr     edx, 8
        and     edx, 255
        imul    edx, r12d
        add     eax, edx
        mov     edx, r13d
        shr     edx, 1
        add     eax, edx
        xor     edx, edx
        div     r13d
        cmp     eax, 255
        jle     @f
        mov     eax, 255
@@:
        shl     eax, 8
        or      ecx, eax
        ; R
        mov     eax, r10d
        shr     eax, 16
        and     eax, 255
        imul    eax, r8d
        mov     edx, esi
        shr     edx, 16
        and     edx, 255
        imul    edx, r12d
        add     eax, edx
        mov     edx, r13d
        shr     edx, 1
        add     eax, edx
        xor     edx, edx
        div     r13d
        cmp     eax, 255
        jle     @f
        mov     eax, 255
@@:
        shl     eax, 16
        or      ecx, eax
        mov     eax, r13d
        shl     eax, 24
        or      ecx, eax
        mov     edx, ecx
        pop     r13
        pop     r12
.ba_blend_store:
        pop     rdi
        pop     rsi
        pop     rcx
        mov     [rdi + rcx * 4], edx
.ba_skip:
        inc     rcx
        jmp     .ba_col
.ba_next:
        inc     rsi
        jmp     .ba_row
.ba_done:
        ret
endp


proc FasmGfxDrawRectAlpha uses rbx rsi rdi r12 r13 r14 r15, pPixels, width, height, rx, ry, rw, rh, colorBgra, borderW, borderR
        local   x0:QWORD, y0:QWORD, x1:QWORD, y1:QWORD, rad:QWORD, rad2:QWORD, irad2:QWORD, bw:QWORD, col:DWORD, srcA:DWORD, invA:DWORD
        mov     r12, rcx                ; pPixels
        mov     r13, rdx                ; width
        mov     r14, r8                 ; height
        mov     rax, [rbp + 56]         ; rw
        test    rax, rax
        jle     .ra_done
        mov     rbx, [rbp + 64]         ; rh
        test    rbx, rbx
        jle     .ra_done
        mov     ecx, dword [rbp + 72]   ; colorBgra
        mov     [col], ecx
        shr     ecx, 24
        mov     [srcA], ecx
        test    ecx, ecx
        jz      .ra_done
        mov     edx, 255
        sub     edx, ecx
        mov     [invA], edx
        mov     rcx, [rbp + 80]         ; borderW
        mov     [bw], rcx
        ; Clamp border radius to min(rw, rh) / 2
        mov     rcx, [rbp + 88]         ; borderR
        test    rcx, rcx
        jge     @f
        xor     ecx, ecx
@@:
        mov     rdx, rax
        cmp     rdx, rbx
        jle     @f
        mov     rdx, rbx
@@:
        shr     rdx, 1
        cmp     rcx, rdx
        jle     @f
        mov     rcx, rdx
@@:
        mov     [rad], rcx
        mov     rdx, rcx
        imul    rdx, rcx
        mov     [rad2], rdx
        mov     rdx, -1
        cmp     qword [bw], 0
        jle     @f
        mov     rsi, rcx
        sub     rsi, [bw]
        jle     @f
        mov     rdx, rsi
        imul    rdx, rsi
@@:
        mov     [irad2], rdx

        mov     [x0], r9
        add     rax, r9
        mov     [x1], rax
        mov     rsi, [rbp + 48]
        mov     [y0], rsi
        add     rbx, rsi
        mov     [y1], rbx
        ; Clipped loop bounds
        mov     rdi, r9
        test    rdi, rdi
        jge     @f
        xor     rdi, rdi
@@:
        cmp     rax, r13
        jle     @f
        mov     rax, r13
@@:
        mov     [x0], rdi               ; reuse? keep orig rx/ry in [rbp+...]!
        mov     r15, rax                ; cx1
        mov     rsi, [rbp + 48]
        test    rsi, rsi
        jge     @f
        xor     rsi, rsi
@@:
        cmp     rbx, r14
        jle     @f
        mov     rbx, r14
@@:
        cmp     rdi, r15
        jge     .ra_done
        cmp     rsi, rbx
        jge     .ra_done
.ra_y:
        cmp     rsi, rbx
        jge     .ra_done
        mov     rdi, [x0]
.ra_x:
        cmp     rdi, r15
        jge     .ra_ynext
        ; Local coords lx = px - rx, ly = py - ry
        mov     rax, rdi
        sub     rax, r9                 ; lx
        mov     rcx, rsi
        sub     rcx, [rbp + 48]         ; ly
        ; Rounded corner check
        mov     rdx, [rad]
        test    rdx, rdx
        jz      .ra_chk_bw
        ; dx corner dist
        xor     r8d, r8d
        cmp     rax, rdx
        jge     .ra_crx
        mov     r8, rdx
        sub     r8, rax
        jmp     .ra_cry
.ra_crx:
        mov     r10, [rbp + 56]
        sub     r10, rdx
        cmp     rax, r10
        jl      .ra_chk_bw
        mov     r8, rax
        sub     r8, r10
        inc     r8
.ra_cry:
        xor     r11d, r11d
        cmp     rcx, rdx
        jge     .ra_cry2
        mov     r11, rdx
        sub     r11, rcx
        jmp     .ra_cdist
.ra_cry2:
        mov     r10, [rbp + 64]
        sub     r10, rdx
        cmp     rcx, r10
        jl      .ra_chk_bw
        mov     r11, rcx
        sub     r11, r10
        inc     r11
.ra_cdist:
        mov     r10, r8
        imul    r10, r8
        imul    r11, r11
        add     r10, r11
        cmp     r10, [rad2]
        jg      .ra_xnext
        cmp     qword [bw], 0
        jle     .ra_plot
        cmp     qword [irad2], 0
        jl      .ra_plot
        cmp     r10, [irad2]
        jl      .ra_xnext
        jmp     .ra_plot
.ra_chk_bw:
        mov     rdx, [bw]
        test    rdx, rdx
        jle     .ra_plot
        cmp     rax, rdx
        jl      .ra_plot
        cmp     rcx, rdx
        jl      .ra_plot
        mov     r10, [rbp + 56]
        sub     r10, rdx
        cmp     rax, r10
        jge     .ra_plot
        mov     r10, [rbp + 64]
        sub     r10, rdx
        cmp     rcx, r10
        jl      .ra_xnext
.ra_plot:
        mov     rax, rsi
        imul    rax, r13
        add     rax, rdi
        lea     r10, [r12 + rax * 4]
        mov     r8d, [srcA]
        mov     r11d, [col]
        cmp     r8d, 255
        jne     .ra_blend
        mov     [r10], r11d
        jmp     .ra_xnext
.ra_blend:
        push    r9
        push    rbx
        push    rsi
        push    rdi
        mov     r9d, [invA]
        mov     ebx, [r10]
        mov     esi, ebx
        shr     esi, 24                 ; dstA
        test    esi, esi
        jnz     .ra_blend_chk
        ; dstA == 0: write straight source BGRA (preserves alpha for SRCALPHA surfaces)
        mov     [r10], r11d
        jmp     .ra_blend_done
.ra_blend_chk:
        cmp     esi, 255
        jne     .ra_blend_gen
        ; dstA == 255: fast opaque-dest blend
        ; B
        movzx   eax, r11b
        imul    eax, r8d
        movzx   edx, bl
        imul    edx, r9d
        add     eax, edx
        mov     edx, eax
        shr     edx, 8
        lea     eax, [eax + edx + 1]
        shr     eax, 8
        mov     ecx, eax
        ; G
        mov     eax, r11d
        shr     eax, 8
        and     eax, 255
        imul    eax, r8d
        mov     edx, ebx
        shr     edx, 8
        and     edx, 255
        imul    edx, r9d
        add     eax, edx
        mov     edx, eax
        shr     edx, 8
        lea     eax, [eax + edx + 1]
        shr     eax, 8
        shl     eax, 8
        or      ecx, eax
        ; R
        mov     eax, r11d
        shr     eax, 16
        and     eax, 255
        imul    eax, r8d
        mov     edx, ebx
        shr     edx, 16
        and     edx, 255
        imul    edx, r9d
        add     eax, edx
        mov     edx, eax
        shr     edx, 8
        lea     eax, [eax + edx + 1]
        shr     eax, 8
        shl     eax, 16
        or      ecx, eax
        or      ecx, 0FF000000h
        mov     [r10], ecx
        jmp     .ra_blend_done
.ra_blend_gen:
        ; 0 < dstA < 255: straight-alpha Porter-Duff source-over
        mov     eax, esi
        imul    eax, r9d
        mov     edx, eax
        shr     edx, 8
        lea     eax, [eax + edx + 1]
        shr     eax, 8
        mov     edi, eax                ; daEff
        lea     esi, [r8d + edi]        ; outA
        cmp     esi, 255
        jle     @f
        mov     esi, 255
@@:
        ; B
        movzx   eax, r11b
        imul    eax, r8d
        movzx   edx, bl
        imul    edx, edi
        add     eax, edx
        mov     edx, esi
        shr     edx, 1
        add     eax, edx
        xor     edx, edx
        div     esi
        cmp     eax, 255
        jle     @f
        mov     eax, 255
@@:
        mov     ecx, eax
        ; G
        mov     eax, r11d
        shr     eax, 8
        and     eax, 255
        imul    eax, r8d
        mov     edx, ebx
        shr     edx, 8
        and     edx, 255
        imul    edx, edi
        add     eax, edx
        mov     edx, esi
        shr     edx, 1
        add     eax, edx
        xor     edx, edx
        div     esi
        cmp     eax, 255
        jle     @f
        mov     eax, 255
@@:
        shl     eax, 8
        or      ecx, eax
        ; R
        mov     eax, r11d
        shr     eax, 16
        and     eax, 255
        imul    eax, r8d
        mov     edx, ebx
        shr     edx, 16
        and     edx, 255
        imul    edx, edi
        add     eax, edx
        mov     edx, esi
        shr     edx, 1
        add     eax, edx
        xor     edx, edx
        div     esi
        cmp     eax, 255
        jle     @f
        mov     eax, 255
@@:
        shl     eax, 16
        or      ecx, eax
        shl     esi, 24
        or      ecx, esi
        mov     [r10], ecx
.ra_blend_done:
        pop     rdi
        pop     rsi
        pop     rbx
        pop     r9
.ra_xnext:
        inc     rdi
        jmp     .ra_x
.ra_ynext:
        inc     rsi
        jmp     .ra_y
.ra_done:
        ret
endp


proc FasmGfxDrawCircleAlpha uses rbx rsi rdi r12 r13 r14 r15, pPixels, width, height, ccx, ccy, rad, colorBgra, borderW
        local   outer2:QWORD, inner2:QWORD, col:DWORD, srcA:DWORD, invA:DWORD
        mov     r12, rcx
        mov     r13, rdx
        mov     r14, r8
        mov     r15, [rbp + 56]         ; rad
        test    r15, r15
        jl      .ca_done
        mov     ecx, dword [rbp + 64]
        mov     [col], ecx
        shr     ecx, 24
        mov     [srcA], ecx
        test    ecx, ecx
        jz      .ca_done
        mov     edx, 255
        sub     edx, ecx
        mov     [invA], edx
        mov     rax, r15
        imul    rax, r15
        mov     [outer2], rax
        mov     rax, -1
        mov     rcx, [rbp + 72]         ; borderW
        test    rcx, rcx
        jle     @f
        mov     rdx, r15
        sub     rdx, rcx
        jle     @f
        mov     rax, rdx
        imul    rax, rdx
@@:
        mov     [inner2], rax
        mov     rsi, r15
        neg     rsi
.ca_y:
        cmp     rsi, r15
        jg      .ca_done
        mov     r10, [rbp + 48]
        add     r10, rsi
        test    r10, r10
        jl      .ca_ynext
        cmp     r10, r14
        jge     .ca_ynext
        mov     rdi, r15
        neg     rdi
.ca_x:
        cmp     rdi, r15
        jg      .ca_ynext
        mov     rax, rdi
        imul    rax, rdi
        mov     rbx, rsi
        imul    rbx, rsi
        add     rax, rbx
        cmp     rax, [outer2]
        jg      .ca_xnext
        cmp     qword [inner2], 0
        jl      .ca_plot
        cmp     rax, [inner2]
        jl      .ca_xnext
.ca_plot:
        mov     r11, r9
        add     r11, rdi
        test    r11, r11
        jl      .ca_xnext
        cmp     r11, r13
        jge     .ca_xnext
        mov     rax, r10
        imul    rax, r13
        add     rax, r11
        lea     rbx, [r12 + rax * 4]
        mov     r8d, [srcA]
        mov     r11d, [col]
        cmp     r8d, 255
        jne     .ca_blend
        mov     [rbx], r11d
        jmp     .ca_xnext
.ca_blend:
        push    r9
        push    r10
        push    rsi
        push    rdi
        mov     r9d, [invA]
        mov     r10d, [rbx]
        mov     esi, r10d
        shr     esi, 24                 ; dstA
        test    esi, esi
        jnz     .ca_blend_chk
        ; dstA == 0: write straight source BGRA (preserves alpha for SRCALPHA surfaces)
        mov     [rbx], r11d
        jmp     .ca_blend_done
.ca_blend_chk:
        cmp     esi, 255
        jne     .ca_blend_gen
        ; dstA == 255: fast opaque-dest blend
        ; B
        movzx   eax, r11b
        imul    eax, r8d
        movzx   edx, r10b
        imul    edx, r9d
        add     eax, edx
        mov     edx, eax
        shr     edx, 8
        lea     eax, [eax + edx + 1]
        shr     eax, 8
        mov     ecx, eax
        ; G
        mov     eax, r11d
        shr     eax, 8
        and     eax, 255
        imul    eax, r8d
        mov     edx, r10d
        shr     edx, 8
        and     edx, 255
        imul    edx, r9d
        add     eax, edx
        mov     edx, eax
        shr     edx, 8
        lea     eax, [eax + edx + 1]
        shr     eax, 8
        shl     eax, 8
        or      ecx, eax
        ; R
        mov     eax, r11d
        shr     eax, 16
        and     eax, 255
        imul    eax, r8d
        mov     edx, r10d
        shr     edx, 16
        and     edx, 255
        imul    edx, r9d
        add     eax, edx
        mov     edx, eax
        shr     edx, 8
        lea     eax, [eax + edx + 1]
        shr     eax, 8
        shl     eax, 16
        or      ecx, eax
        or      ecx, 0FF000000h
        mov     [rbx], ecx
        jmp     .ca_blend_done
.ca_blend_gen:
        ; 0 < dstA < 255: straight-alpha Porter-Duff source-over
        mov     eax, esi
        imul    eax, r9d
        mov     edx, eax
        shr     edx, 8
        lea     eax, [eax + edx + 1]
        shr     eax, 8
        mov     edi, eax                ; daEff
        lea     esi, [r8d + edi]        ; outA
        cmp     esi, 255
        jle     @f
        mov     esi, 255
@@:
        ; B
        movzx   eax, r11b
        imul    eax, r8d
        movzx   edx, r10b
        imul    edx, edi
        add     eax, edx
        mov     edx, esi
        shr     edx, 1
        add     eax, edx
        xor     edx, edx
        div     esi
        cmp     eax, 255
        jle     @f
        mov     eax, 255
@@:
        mov     ecx, eax
        ; G
        mov     eax, r11d
        shr     eax, 8
        and     eax, 255
        imul    eax, r8d
        mov     edx, r10d
        shr     edx, 8
        and     edx, 255
        imul    edx, edi
        add     eax, edx
        mov     edx, esi
        shr     edx, 1
        add     eax, edx
        xor     edx, edx
        div     esi
        cmp     eax, 255
        jle     @f
        mov     eax, 255
@@:
        shl     eax, 8
        or      ecx, eax
        ; R
        mov     eax, r11d
        shr     eax, 16
        and     eax, 255
        imul    eax, r8d
        mov     edx, r10d
        shr     edx, 16
        and     edx, 255
        imul    edx, edi
        add     eax, edx
        mov     edx, esi
        shr     edx, 1
        add     eax, edx
        xor     edx, edx
        div     esi
        cmp     eax, 255
        jle     @f
        mov     eax, 255
@@:
        shl     eax, 16
        or      ecx, eax
        shl     esi, 24
        or      ecx, esi
        mov     [rbx], ecx
.ca_blend_done:
        pop     rdi
        pop     rsi
        pop     r10
        pop     r9
.ca_xnext:
        inc     rdi
        jmp     .ca_x
.ca_ynext:
        inc     rsi
        jmp     .ca_y
.ca_done:
        ret
endp


proc FasmGfxMeasureTextW uses rbx rsi rdi r12 r13 r14, pUtf8, pFontUtf8, fontSize, bold, pOutW, pOutH
        local   wtext[512]:WORD, wfont[128]:WORD, sz[2]:DWORD, hdc:QWORD, hfont:QWORD, hold:QWORD, wlen:QWORD
        mov     r12, rcx
        mov     r13, rdx
        mov     rbx, r8
        mov     r14, r9
        invoke  MultiByteToWideChar, 65001, 0, r12, -1, addr wtext, 512
        dec     rax
        test    rax, rax
        jle     .mt_zero
        mov     [wlen], rax
        mov     word [wfont], 0
        invoke  MultiByteToWideChar, 65001, 0, r13, -1, addr wfont, 128
        invoke  CreateCompatibleDC, 0
        test    rax, rax
        jz      .mt_zero
        mov     [hdc], rax
        mov     rdx, rbx
        neg     rdx
        mov     r8, 400
        test    r14, r14
        jz      @f
        mov     r8, 700
@@:
        invoke  CreateFontW, rdx, 0, 0, 0, r8, 0, 0, 0, 1, 0, 0, 4, 0, addr wfont
        mov     [hfont], rax
        invoke  SelectObject, [hdc], [hfont]
        mov     [hold], rax
        invoke  GetTextExtentPoint32W, [hdc], addr wtext, [wlen], addr sz
        mov     rax, [rbp + 48]         ; pOutW
        mov     ecx, [sz]
        mov     [rax], rcx
        mov     rax, [rbp + 56]         ; pOutH
        mov     ecx, [sz + 4]
        mov     [rax], rcx
        invoke  SelectObject, [hdc], [hold]
        invoke  DeleteObject, [hfont]
        invoke  DeleteDC, [hdc]
        ret
.mt_zero:
        mov     rax, [rbp + 48]
        mov     qword [rax], 0
        mov     rax, [rbp + 56]
        mov     qword [rax], 0
        ret
endp


proc FasmGfxRenderTextToBufW uses rbx rsi rdi r12 r13 r14 r15, pUtf8, pFontUtf8, fontSize, bold, colorBgra, pOutBuf, tw, th
        local   wtext[512]:WORD, wfont[128]:WORD, bmi[40]:BYTE, pBits:QWORD, hdc:QWORD, hfont:QWORD, holdF:QWORD, hbmp:QWORD, holdB:QWORD, wlen:QWORD
        mov     r12, rcx
        mov     r13, rdx
        mov     rbx, r8
        mov     r14, r9
        invoke  MultiByteToWideChar, 65001, 0, r12, -1, addr wtext, 512
        dec     rax
        test    rax, rax
        jle     .rt_done
        mov     [wlen], rax
        mov     word [wfont], 0
        invoke  MultiByteToWideChar, 65001, 0, r13, -1, addr wfont, 128
        invoke  CreateCompatibleDC, 0
        test    rax, rax
        jz      .rt_done
        mov     [hdc], rax
        ; Zero BITMAPINFO
        lea     rdx, [bmi]
        xor     eax, eax
        mov     rcx, 5
.rt_clr:
        mov     [rdx + rcx * 8 - 8], rax
        dec     rcx
        jnz     .rt_clr
        mov     dword [rdx], 40
        mov     eax, dword [rbp + 64]   ; tw
        mov     dword [rdx + 4], eax
        mov     eax, dword [rbp + 72]   ; th
        neg     eax
        mov     dword [rdx + 8], eax
        mov     word [rdx + 12], 1
        mov     word [rdx + 14], 32
        invoke  CreateDIBSection, [hdc], addr bmi, 0, addr pBits, 0, 0
        test    rax, rax
        jz      .rt_deldc
        mov     [hbmp], rax
        invoke  SelectObject, [hdc], [hbmp]
        mov     [holdB], rax
        mov     rdx, rbx
        neg     rdx
        mov     r8, 400
        test    r14, r14
        jz      @f
        mov     r8, 700
@@:
        invoke  CreateFontW, rdx, 0, 0, 0, r8, 0, 0, 0, 1, 0, 0, 4, 0, addr wfont
        mov     [hfont], rax
        invoke  SelectObject, [hdc], [hfont]
        mov     [holdF], rax
        invoke  SetBkMode, [hdc], 1     ; TRANSPARENT
        invoke  SetTextColor, [hdc], 00FFFFFFh
        invoke  TextOutW, [hdc], 0, 0, addr wtext, [wlen]
        invoke  GdiFlush
        ; Convert white-on-black DIB into colored BGRA with alpha = max(r, g, b)
        mov     rsi, [pBits]
        mov     rdi, [rbp + 56]         ; pOutBuf
        mov     rcx, [rbp + 64]         ; tw
        imul    rcx, [rbp + 72]         ; * th
        mov     r8d, dword [rbp + 48]   ; colorBgra
        and     r8d, 00FFFFFFh
.rt_px:
        test    rcx, rcx
        jz      .rt_clean
        mov     eax, [rsi]
        movzx   edx, al
        mov     r9d, eax
        shr     r9d, 8
        and     r9d, 255
        cmp     r9d, edx
        cmovg   edx, r9d
        mov     r9d, eax
        shr     r9d, 16
        and     r9d, 255
        cmp     r9d, edx
        cmovg   edx, r9d
        shl     edx, 24
        or      edx, r8d
        mov     [rdi], edx
        add     rsi, 4
        add     rdi, 4
        dec     rcx
        jmp     .rt_px
.rt_clean:
        invoke  SelectObject, [hdc], [holdF]
        invoke  DeleteObject, [hfont]
        invoke  SelectObject, [hdc], [holdB]
        invoke  DeleteObject, [hbmp]
.rt_deldc:
        invoke  DeleteDC, [hdc]
.rt_done:
        ret
endp


proc FasmPgPopEvent, pOut4Qwords
        ; Returns 1 if an event was popped into [rcx..rcx+24], 0 if queue empty.
        mov     rax, [_pg_ev_tail]
        cmp     rax, [_pg_ev_head]
        je      .pe_empty
        mov     r10, rax
        shl     r10, 5
        lea     rdx, [_pg_ev_q]
        add     rdx, r10
        mov     r8, [rdx]
        mov     [rcx], r8
        mov     r8, [rdx + 8]
        mov     [rcx + 8], r8
        mov     r8, [rdx + 16]
        mov     [rcx + 16], r8
        mov     r8, [rdx + 24]
        mov     [rcx + 24], r8
        inc     rax
        and     rax, 63
        mov     [_pg_ev_tail], rax
        mov     eax, 1
        ret
.pe_empty:
        xor     eax, eax
        ret
endp


proc FasmPgSetCaption uses rbx rsi, hwnd, pTitle
        local   wtitle[256]:WORD
        test    rdx, rdx
        jz      .sc_done
        mov     rbx, rcx
        mov     rsi, rdx
        invoke  MultiByteToWideChar, 65001, 0, rsi, -1, addr wtitle, 256
        invoke  SetWindowTextW, rbx, addr wtitle
.sc_done:
        ret
endp


proc FasmPgSetCursorVisible, visible
        test    rcx, rcx
        jz      .cv_hide
        invoke  ShowCursor, 1
        ret
.cv_hide:
        invoke  ShowCursor, 0
        ret
endp


proc FasmPgGetMousePos uses rbx r12, hwnd, pOut2Qwords
        local   pt[2]:DWORD
        mov     r12, rcx
        mov     rbx, rdx
        invoke  GetCursorPos, addr pt
        invoke  ScreenToClient, r12, addr pt
        movsxd  rax, dword [pt]
        mov     [rbx], rax
        movsxd  rax, dword [pt + 4]
        mov     [rbx + 8], rax
        ret
endp


proc FasmPgGetMouseButtons uses rbx
        xor     ebx, ebx
        invoke  GetAsyncKeyState, 1     ; VK_LBUTTON
        test    ax, 8000h
        jz      @f
        or      ebx, 1
@@:
        invoke  GetAsyncKeyState, 4     ; VK_MBUTTON
        test    ax, 8000h
        jz      @f
        or      ebx, 2
@@:
        invoke  GetAsyncKeyState, 2     ; VK_RBUTTON
        test    ax, 8000h
        jz      @f
        or      ebx, 4
@@:
        mov     eax, ebx
        ret
endp


proc FasmPgPlayWavMem, pWav
        test    rcx, rcx
        jz      .stop
        invoke  PlaySoundA, rcx, 0, 7   ; SND_ASYNC | SND_NODEFAULT | SND_MEMORY
        ret
.stop:
        invoke  PlaySoundA, 0, 0, 0
        ret
endp
