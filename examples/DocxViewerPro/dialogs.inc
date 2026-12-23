; ============================================================================
; Word Viewer Pro — Dialogs, Search, Word Count & x64 ASM Benchmark
; ============================================================================

; =============================================================================
; DialogCbtHookProc
; WH_CBT hook callback: intercept HCBT_ACTIVATE to attach big/small icons to dialogs
; =============================================================================
DialogCbtHookProc:
    push rbp
    mov rbp, rsp
    sub rsp, 40h
    mov [rbp-08h], rbx
    mov [rbp-10h], r12
    mov [rbp-18h], r13
    mov [rbp-20h], r14

    mov ebx, ecx            ; ebx = nCode
    mov r12, rdx            ; r12 = wParam (HWND)
    mov r13, r8             ; r13 = lParam

    cmp ebx, 5              ; HCBT_ACTIVATE
    jne .call_next

    test r12, r12
    jz .call_next

    ; Send WM_SETICON (ICON_BIG = 1)
    mov rcx, r12
    mov edx, WM_SETICON
    mov r8d, 1
    mov r9, [hAppIcon]
    call [SendMessageA]

    ; Send WM_SETICON (ICON_SMALL = 0)
    mov rcx, r12
    mov edx, WM_SETICON
    xor r8d, r8d
    mov r9, [hAppIconSm]
    call [SendMessageA]

.call_next:
    mov rcx, [hDialogHook]
    mov edx, ebx
    mov r8, r12
    mov r9, r13
    call [CallNextHookEx]

    mov rbx, [rbp-08h]
    mov r12, [rbp-10h]
    mov r13, [rbp-18h]
    mov r14, [rbp-20h]
    leave
    ret


; =============================================================================
; ShowAppMessageBox
; Wrapper for MessageBoxA that ensures the dialog window displays the app icon
; Parameters: RCX = hWnd, RDX = lpText, R8 = lpCaption, R9D = uType
; =============================================================================
ShowAppMessageBox:
    push rbp
    mov rbp, rsp
    sub rsp, 50h
    mov [rbp-08h], rbx
    mov [rbp-10h], r12
    mov [rbp-18h], r13
    mov [rbp-20h], r14
    mov [rbp-28h], r15

    mov r12, rcx            ; hWnd
    mov r13, rdx            ; lpText
    mov r14, r8             ; lpCaption
    mov r15d, r9d           ; uType

    ; 1. Get current thread ID
    call [GetCurrentThreadId]
    mov r9d, eax            ; threadId

    ; 2. Install WH_CBT hook for this thread
    mov ecx, 5              ; WH_CBT
    lea rdx, [DialogCbtHookProc]
    xor r8, r8              ; hMod = NULL
    call [SetWindowsHookExA]
    mov [hDialogHook], rax

    ; 3. Invoke standard MessageBoxA
    mov rcx, r12
    mov rdx, r13
    mov r8, r14
    mov r9d, r15d
    call [MessageBoxA]
    mov ebx, eax            ; save result

    ; 4. Uninstall hook
    mov rcx, [hDialogHook]
    test rcx, rcx
    jz .unhook_done
    call [UnhookWindowsHookEx]
    mov qword [hDialogHook], 0

.unhook_done:
    mov eax, ebx
    mov rbx, [rbp-08h]
    mov r12, [rbp-10h]
    mov r13, [rbp-18h]
    mov r14, [rbp-20h]
    mov r15, [rbp-28h]
    leave
    ret


; =============================================================================
; ShowWordCountDialog
; Displays detailed Word Count, Readability Statistics, Reading Time, and
; 64-bit FNV-1a Integrity Hash computed by the x86-64 assembly kernel.
; =============================================================================
ShowWordCountDialog:
    push rbp
    mov rbp, rsp
    sub rsp, 70h
    mov [rbp-08h], rbx
    mov [rbp-10h], r12
    mov [rbp-18h], r13

    call UpdateDocumentStats

    ; Pages = 1 + (words / 250)
    mov rax, [stats_out]      ; out[0] = words
    xor edx, edx
    mov ecx, 250
    div ecx
    inc eax
    mov ebx, eax            ; ebx = pages

    ; Reading time at 200 wpm: total_sec = (words * 60) / 200
    mov rax, [stats_out]
    imul rax, 60
    xor edx, edx
    mov ecx, 200
    div ecx
    xor edx, edx
    mov ecx, 60
    div ecx
    mov r12d, eax           ; r12d = minutes
    mov r13d, edx           ; r13d = seconds

    ; Format dialog message
    lea rcx, [szTemp]
    lea rdx, [dlg_wc_fmt]
    mov r8d, ebx                    ; arg 1: pages
    mov r9, [stats_out]             ; arg 2: words
    mov rax, [stats_out + 8]        ; arg 3: chars
    mov qword [rsp+20h], rax
    mov rax, [stats_out + 8]        ; arg 4: chars (no line breaks)
    mov qword [rsp+28h], rax
    mov rax, [stats_out + 16]       ; arg 5: paragraphs
    mov qword [rsp+30h], rax
    mov rax, [stats_out + 16]       ; arg 6: lines/paragraphs
    mov qword [rsp+38h], rax
    mov dword [rsp+40h], r12d       ; arg 7: read_min
    mov dword [rsp+48h], r13d       ; arg 8: read_sec
    mov rax, [doc_hash_val]
    mov ecx, eax                    ; low 32
    shr rax, 32
    mov dword [rsp+50h], eax        ; arg 9: hash_hi
    mov dword [rsp+58h], ecx        ; arg 10: hash_lo
    lea rcx, [szTemp]
    lea rdx, [dlg_wc_fmt]
    call [sprintf]

    mov rcx, [hWnd]
    lea rdx, [szTemp]
    lea r8, [dlg_wc_title]
    mov r9d, MB_OK or MB_ICONINFORMATION
    call ShowAppMessageBox

    mov rbx, [rbp-08h]
    mov r12, [rbp-10h]
    mov r13, [rbp-18h]
    leave
    ret


; =============================================================================
; RunAsmBenchmarkDialog
; Executes 10,000 full-document passes of x64 Assembly TextStats + Fnv1a64
; timed with high-resolution QueryPerformanceCounter.
; =============================================================================
RunAsmBenchmarkDialog:
    push rbp
    mov rbp, rsp
    sub rsp, 70h
    mov [rbp-08h], rbx
    mov [rbp-10h], r12
    mov [rbp-18h], r13
    mov [rbp-20h], r14

    mov rcx, [hEditor]
    call [GetWindowTextLengthA]
    mov r12d, eax

    mov ecx, GMEM_ZEROINIT
    mov edx, r12d
    add edx, 16
    call [GlobalAlloc]
    test rax, rax
    jz .bench_done
    mov r13, rax

    mov rcx, [hEditor]
    mov rdx, r13
    mov r8d, r12d
    add r8d, 4
    call [GetWindowTextA]

    mov rcx, r13
    call [strlen]
    mov r12, rax

    lea rcx, [bench_freq]
    call [QueryPerformanceFrequency]

    lea rcx, [bench_start]
    call [QueryPerformanceCounter]

    mov ebx, 10000
.bench_loop:
    mov rcx, r13
    mov rdx, r12
    lea r8, [stats_out]
    call TextStats

    mov rcx, r13
    mov rdx, r12
    call Fnv1a64
    mov [doc_hash_val], rax

    dec ebx
    jnz .bench_loop

    lea rcx, [bench_end]
    call [QueryPerformanceCounter]

    mov rcx, r13
    call [GlobalFree]

    ; Compute elapsed milliseconds = (bench_end - bench_start) * 1000 / bench_freq
    mov rax, [bench_end]
    sub rax, [bench_start]
    imul rax, 1000
    xor edx, edx
    mov rcx, [bench_freq]
    test rcx, rcx
    jz @f
    div rcx
@@:
    mov r14d, eax           ; elapsed ms

    ; Total characters scanned across 10,000 passes
    mov rax, r12
    imul rax, 10000
    mov r8, rax             ; arg 1: total chars scanned
    mov r9d, r14d           ; arg 2: elapsed ms
    mov rax, [stats_out]
    mov qword [rsp+20h], rax ; arg 3: words per pass
    mov rax, [doc_hash_val]
    mov ecx, eax
    shr rax, 32
    mov dword [rsp+28h], eax ; arg 4: hash_hi
    mov dword [rsp+30h], ecx ; arg 5: hash_lo
    lea rcx, [szTemp]
    lea rdx, [dlg_bench_fmt]
    call [sprintf]

    mov rcx, [hWnd]
    lea rdx, [szTemp]
    lea r8, [dlg_bench_title]
    mov r9d, MB_OK or MB_ICONINFORMATION
    call ShowAppMessageBox

.bench_done:
    mov rbx, [rbp-08h]
    mov r12, [rbp-10h]
    mov r13, [rbp-18h]
    mov r14, [rbp-20h]
    leave
    ret


; =============================================================================
; DoFindFromSearchBox
; Reads query from the top-right Search Edit (hSearchEdit) and finds the next
; occurrence in the document editor, wrapping around to the top if needed.
; =============================================================================
DoFindFromSearchBox:
    push rbp
    mov rbp, rsp
    sub rsp, 60h
    mov [rbp-08h], rbx
    mov [rbp-10h], r12
    mov [rbp-18h], r13
    mov [rbp-20h], r14

    mov rcx, [hSearchEdit]
    lea rdx, [szFindQuery]
    mov r8d, 250
    call [GetWindowTextA]

    cmp byte [szFindQuery], 0
    jne .have_query

    ; Focus search box if empty
    mov rcx, [hSearchEdit]
    call [SetFocus]
    jmp .find_done

.have_query:
    mov rcx, [hEditor]
    call [GetWindowTextLengthA]
    mov r12d, eax
    test r12d, r12d
    jz .find_done

    mov ecx, GMEM_ZEROINIT
    mov edx, r12d
    add edx, 16
    call [GlobalAlloc]
    test rax, rax
    jz .find_done
    mov r13, rax            ; r13 = document buffer

    mov rcx, [hEditor]
    mov rdx, r13
    mov r8d, r12d
    add r8d, 4
    call [GetWindowTextA]

    ; Search starting from find_last_pos
    mov eax, [find_last_pos]
    cmp eax, r12d
    jl @f
    xor eax, eax
@@:
    mov rcx, r13
    add rcx, rax
    lea rdx, [szFindQuery]
    call [strstr]
    test rax, rax
    jnz .match_found

    ; Wrap around to beginning of document
    mov rcx, r13
    lea rdx, [szFindQuery]
    call [strstr]
    test rax, rax
    jz .no_match

.match_found:
    sub rax, r13
    mov r14d, eax           ; match start index

    lea rcx, [szFindQuery]
    call [strlen]
    mov ebx, eax            ; query length
    add ebx, r14d           ; match end index
    mov [find_last_pos], ebx

    ; Select match in hEditor via EM_SETSEL and scroll into view
    mov rcx, [hEditor]
    mov edx, EM_SETSEL
    mov r8d, r14d
    mov r9d, ebx
    call [SendMessageA]

    mov rcx, [hEditor]
    mov edx, EM_SCROLLCARET
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]

    mov rcx, [hEditor]
    call [SetFocus]

    lea rcx, [msg_find_found]
    call ShowInfoStatus
    jmp .free_find_buf

.no_match:
    mov dword [find_last_pos], 0
    lea rcx, [msg_find_not_found]
    call ShowInfoStatus

.free_find_buf:
    mov rcx, r13
    call [GlobalFree]

.find_done:
    mov rbx, [rbp-08h]
    mov r12, [rbp-10h]
    mov r13, [rbp-18h]
    mov r14, [rbp-20h]
    leave
    ret


; =============================================================================
; Find and Replace Dialog Subsystem
; Supports Word 365 Find, Replace, Replace All, Match Case, and Whole Word.
; =============================================================================

FindReplaceDialogProc:
    push rbp
    mov rbp, rsp
    sub rsp, 40h

    cmp edx, WM_COMMAND
    je .fr_command
    cmp edx, WM_CTLCOLORSTATIC
    je .fr_ctlcolor
    cmp edx, WM_CLOSE
    je .fr_close
    cmp edx, WM_DESTROY
    je .fr_destroy

    call [DefWindowProcA]
    leave
    ret

.fr_ctlcolor:
    mov rcx, r8             ; HDC
    mov edx, 1              ; TRANSPARENT
    call [SetBkMode]
    mov rcx, r8
    mov edx, 003B291Eh      ; text color #1E293B
    call [SetTextColor]
    mov rax, [hBrDeskBg]
    leave
    ret

.fr_command:
    mov eax, r8d            ; wParam (loword = control ID)
    cmp eax, ID_FIND_BTN_NEXT
    je .cmd_next
    cmp eax, ID_FIND_BTN_REPLACE
    je .cmd_rep
    cmp eax, ID_FIND_BTN_REPLACEALL
    je .cmd_repall
    cmp eax, ID_FIND_BTN_CLOSE
    je .cmd_close
    cmp eax, 2              ; IDCANCEL (Esc)
    je .cmd_close
    jmp .def_fr

.cmd_next:
    call DoFindNextAction
    xor eax, eax
    leave
    ret

.cmd_rep:
    call DoReplaceAction
    xor eax, eax
    leave
    ret

.cmd_repall:
    call DoReplaceAllAction
    xor eax, eax
    leave
    ret

.cmd_close:
    mov rcx, [hWndFindDlg]
    test rcx, rcx
    jz @f
    call [DestroyWindow]
@@:
    xor eax, eax
    leave
    ret

.def_fr:
    call [DefWindowProcA]
    leave
    ret

.fr_close:
    mov rcx, [hWndFindDlg]
    test rcx, rcx
    jz @f
    call [DestroyWindow]
@@:
    xor eax, eax
    leave
    ret

.fr_destroy:
    mov qword [hWndFindDlg], 0
    mov qword [hFindEditQuery], 0
    mov qword [hFindEditReplace], 0
    mov qword [hFindChkCase], 0
    mov qword [hFindChkWord], 0
    mov qword [hFindStaticStatus], 0
    mov rcx, [hEditor]
    test rcx, rcx
    jz @f
    call [SetFocus]
@@:
    xor eax, eax
    leave
    ret


; =============================================================================
; DoFindNextAction
; =============================================================================
DoFindNextAction:
    push rbp
    mov rbp, rsp
    sub rsp, 70h
    mov [rbp-08h], rbx
    mov [rbp-10h], r12
    mov [rbp-18h], r13
    mov [rbp-20h], r14

    mov rcx, [hFindEditQuery]
    test rcx, rcx
    jz .fnext_ret_zero
    lea rdx, [szFindQuery]
    mov r8d, 255
    call [GetWindowTextA]

    cmp byte [szFindQuery], 0
    jne @f
    mov rcx, [hFindStaticStatus]
    lea rdx, [msg_find_enter]
    call [SetWindowTextA]
    mov rcx, [hFindEditQuery]
    call [SetFocus]
    xor eax, eax
    jmp .fnext_done
@@:

    mov r12d, FR_DOWN
    mov rcx, [hFindChkCase]
    mov edx, BM_GETCHECK
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]
    cmp eax, 1
    jne @f
    or r12d, FR_MATCHCASE
@@:
    mov rcx, [hFindChkWord]
    mov edx, BM_GETCHECK
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]
    cmp eax, 1
    jne @f
    or r12d, FR_WHOLEWORD
@@:

    ; Get current selection: [rbp-30h] = CHARRANGE
    mov rcx, [hEditor]
    mov edx, EM_EXGETSEL
    xor r8d, r8d
    lea r9, [rbp-30h]
    call [SendMessageA]

    lea rcx, [szFindQuery]
    call Utf8ToWide
    mov qword [findTextEx+8], rax

    mov eax, [rbp-2Ch]              ; cpMax
    mov dword [findTextEx], eax     ; chrg.cpMin = cr.cpMax
    mov dword [findTextEx+4], -1    ; chrg.cpMax = -1
    mov dword [findTextEx+16], 0
    mov dword [findTextEx+20], 0

    mov rcx, [hEditor]
    mov edx, EM_FINDTEXTEXW
    mov r8d, r12d                   ; flags
    lea r9, [findTextEx]
    call [SendMessageA]

    cmp eax, -1
    jne .fnext_found

    ; Wrap around from beginning of document
    mov dword [findTextEx], 0       ; chrg.cpMin = 0
    mov eax, [rbp-2Ch]
    mov dword [findTextEx+4], eax   ; chrg.cpMax = cr.cpMax
    mov rcx, [hEditor]
    mov edx, EM_FINDTEXTEXW
    mov r8d, r12d
    lea r9, [findTextEx]
    call [SendMessageA]

    cmp eax, -1
    jne .fnext_found

    mov rcx, [hFindStaticStatus]
    lea rdx, [msg_find_nomatch]
    call [SetWindowTextA]
    xor eax, eax
    jmp .fnext_done

.fnext_found:
    mov rcx, [hEditor]
    mov edx, EM_EXSETSEL
    xor r8d, r8d
    lea r9, [findTextEx+16]         ; &chrgText
    call [SendMessageA]

    mov rcx, [hEditor]
    mov edx, EM_SCROLLCARET
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]

    mov rcx, [hFindStaticStatus]
    lea rdx, [msg_find_match]
    call [SetWindowTextA]
    mov eax, 1
    jmp .fnext_done

.fnext_ret_zero:
    xor eax, eax

.fnext_done:
    mov rbx, [rbp-08h]
    mov r12, [rbp-10h]
    mov r13, [rbp-18h]
    mov r14, [rbp-20h]
    leave
    ret


; =============================================================================
; DoReplaceAction
; =============================================================================
DoReplaceAction:
    push rbp
    mov rbp, rsp
    sub rsp, 70h
    mov [rbp-08h], rbx
    mov [rbp-10h], r12
    mov [rbp-18h], r13
    mov [rbp-20h], r14

    mov rcx, [hFindEditQuery]
    test rcx, rcx
    jz .dorep_done
    lea rdx, [szFindQuery]
    mov r8d, 255
    call [GetWindowTextA]

    cmp byte [szFindQuery], 0
    jne @f
    mov rcx, [hFindStaticStatus]
    lea rdx, [msg_find_enter]
    call [SetWindowTextA]
    jmp .dorep_done
@@:

    mov rcx, [hFindEditReplace]
    lea rdx, [szReplaceWith]
    mov r8d, 255
    call [GetWindowTextA]

    ; Check if current selection matches query
    mov rcx, [hEditor]
    mov edx, EM_EXGETSEL
    xor r8d, r8d
    lea r9, [rbp-30h]
    call [SendMessageA]

    mov eax, [rbp-30h]              ; cpMin
    cmp eax, [rbp-2Ch]              ; cpMax
    je .dorep_find_next

    ; Test if selection text is match
    mov dword [findTextEx], eax
    mov edx, [rbp-2Ch]
    mov dword [findTextEx+4], edx
    lea rcx, [szFindQuery]
    call Utf8ToWide
    mov qword [findTextEx+8], rax
    mov rcx, [hEditor]
    mov edx, EM_FINDTEXTEXW
    mov r8d, FR_DOWN
    lea r9, [findTextEx]
    call [SendMessageA]

    cmp eax, [rbp-30h]
    jne .dorep_find_next

    ; Current selection matches! Replace it
    mov rcx, [hEditor]
    mov edx, EM_REPLACESEL
    mov r8d, 1                      ; fCanUndo = TRUE
    lea r9, [szReplaceWith]
    call [SendMessageA]

    mov rcx, [hFindStaticStatus]
    lea rdx, [msg_find_one_rep]
    call [SetWindowTextA]

.dorep_find_next:
    call DoFindNextAction

.dorep_done:
    mov rbx, [rbp-08h]
    mov r12, [rbp-10h]
    mov r13, [rbp-18h]
    mov r14, [rbp-20h]
    leave
    ret


; =============================================================================
; DoReplaceAllAction
; =============================================================================
DoReplaceAllAction:
    push rbp
    mov rbp, rsp
    sub rsp, 80h
    mov [rbp-08h], rbx
    mov [rbp-10h], r12
    mov [rbp-18h], r13
    mov [rbp-20h], r14

    mov rcx, [hFindEditQuery]
    test rcx, rcx
    jz .dorepall_done
    lea rdx, [szFindQuery]
    mov r8d, 255
    call [GetWindowTextA]

    cmp byte [szFindQuery], 0
    jne @f
    mov rcx, [hFindStaticStatus]
    lea rdx, [msg_find_enter]
    call [SetWindowTextA]
    jmp .dorepall_done
@@:

    mov rcx, [hFindEditReplace]
    lea rdx, [szReplaceWith]
    mov r8d, 255
    call [GetWindowTextA]

    lea rcx, [szReplaceWith]
    call [strlen]
    mov r14d, eax                   ; r14d = replacement length

    mov r12d, FR_DOWN
    mov rcx, [hFindChkCase]
    mov edx, BM_GETCHECK
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]
    cmp eax, 1
    jne @f
    or r12d, FR_MATCHCASE
@@:
    mov rcx, [hFindChkWord]
    mov edx, BM_GETCHECK
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]
    cmp eax, 1
    jne @f
    or r12d, FR_WHOLEWORD
@@:

    ; Lock redraw
    mov rcx, [hEditor]
    mov edx, WM_SETREDRAW
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]

    lea rcx, [szFindQuery]
    call Utf8ToWide
    mov [rbp-40h], rax

    xor ebx, ebx                    ; count = 0
    xor r13d, r13d                  ; search start = 0

.repall_loop:
    mov dword [findTextEx], r13d    ; cpMin
    mov dword [findTextEx+4], -1    ; cpMax
    mov rax, [rbp-40h]
    mov qword [findTextEx+8], rax
    mov dword [findTextEx+16], 0
    mov dword [findTextEx+20], 0

    mov rcx, [hEditor]
    mov edx, EM_FINDTEXTEXW
    mov r8d, r12d
    lea r9, [findTextEx]
    call [SendMessageA]

    cmp eax, -1
    je .repall_finish

    mov rcx, [hEditor]
    mov edx, EM_EXSETSEL
    xor r8d, r8d
    lea r9, [findTextEx+16]
    call [SendMessageA]

    mov rcx, [hEditor]
    mov edx, EM_REPLACESEL
    mov r8d, 1
    lea r9, [szReplaceWith]
    call [SendMessageA]

    inc ebx
    mov r13d, dword [findTextEx+16]
    add r13d, r14d
    jmp .repall_loop

.repall_finish:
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

    lea rcx, [szFindStatusBuf]
    lea rdx, [msg_find_replaced]
    mov r8d, ebx
    call [sprintf]

    mov rcx, [hFindStaticStatus]
    lea rdx, [szFindStatusBuf]
    call [SetWindowTextA]

.dorepall_done:
    mov rbx, [rbp-08h]
    mov r12, [rbp-10h]
    mov r13, [rbp-18h]
    mov r14, [rbp-20h]
    leave
    ret


; =============================================================================
; ShowFindReplaceDialog
; Opens the Microsoft Word 365 Find and Replace Dialog (modeless).
; Input: ECX = mode (0 = Find, 1 = Replace)
; =============================================================================
ShowFindReplaceDialog:
    push rbp
    mov rbp, rsp
    sub rsp, 80h
    mov [rbp-08h], rbx
    mov [rbp-10h], r12
    mov [rbp-18h], r13
    mov [rbp-20h], r14

    mov ebx, ecx            ; mode (0 = find, 1 = replace)

    ; If window already exists, restore and focus
    mov rcx, [hWndFindDlg]
    test rcx, rcx
    jz .create_find_dlg

    mov rcx, [hWndFindDlg]
    mov edx, 1              ; SW_SHOWNORMAL
    call [ShowWindow]
    mov rcx, [hWndFindDlg]
    call [SetForegroundWindow]

    test ebx, ebx
    jnz .focus_rep
    mov rcx, [hFindEditQuery]
    call [SetFocus]
    jmp .find_show_done
.focus_rep:
    mov rcx, [hFindEditReplace]
    call [SetFocus]
    jmp .find_show_done

.create_find_dlg:
    ; Register window class if not already registered
    lea rdi, [wc]
    xor eax, eax
    mov ecx, 80
    rep stosb

    mov dword [wc], 80
    mov dword [wc+4], 0003h         ; CS_HREDRAW | CS_VREDRAW
    lea rax, [FindReplaceDialogProc]
    mov qword [wc+8], rax
    mov rax, [hInst]
    mov qword [wc+24], rax
    mov rax, [hAppIconSm]
    mov qword [wc+32], rax
    mov rax, [hCursorArrow]
    mov qword [wc+40], rax
    mov rax, [hBrDeskBg]
    mov qword [wc+48], rax
    lea rax, [dlg_find_class]
    mov qword [wc+64], rax

    lea rcx, [wc]
    call [RegisterClassExA]

    ; Compute centered position relative to hWnd
    lea rdx, [rbp-40h]              ; RECT
    mov rcx, [hWnd]
    call [GetWindowRect]

    mov eax, [rbp-38h]              ; rc.right
    sub eax, [rbp-40h]              ; w = rc.right - rc.left
    sub eax, 490                    ; dialog w = 490
    sar eax, 1
    add eax, [rbp-40h]              ; x
    mov r12d, eax

    mov eax, [rbp-34h]              ; rc.bottom
    sub eax, [rbp-3Ch]              ; h = rc.bottom - rc.top
    sub eax, 220                    ; dialog h = 220
    sar eax, 1
    add eax, [rbp-3Ch]              ; y
    mov r13d, eax

    ; Create modeless dialog window (490 x 220)
    sub rsp, 60h
    mov ecx, 00010000h              ; WS_EX_CONTROLPARENT
    lea rdx, [dlg_find_class]
    lea r8, [dlg_find_title]
    mov r9d, 90C80000h              ; WS_POPUP | WS_CAPTION | WS_SYSMENU | WS_VISIBLE
    movsxd rax, r12d
    mov [rsp+20h], rax              ; x
    movsxd rax, r13d
    mov [rsp+28h], rax              ; y
    mov qword [rsp+30h], 490        ; width
    mov qword [rsp+38h], 220        ; height
    mov rax, [hWnd]
    mov [rsp+40h], rax              ; hWndParent
    mov qword [rsp+48h], 0          ; hMenu
    mov rax, [hInst]
    mov [rsp+50h], rax
    mov qword [rsp+58h], 0
    call [CreateWindowExA]
    add rsp, 60h
    mov [hWndFindDlg], rax

    ; Set icons
    mov rcx, [hWndFindDlg]
    mov edx, WM_SETICON
    mov r8d, 1
    mov r9, [hAppIcon]
    call [SendMessageA]

    mov rcx, [hWndFindDlg]
    mov edx, WM_SETICON
    xor r8d, r8d
    mov r9, [hAppIconSm]
    call [SendMessageA]

    ; 1. "Find what:" label (x=16, y=18, w=100, h=20)
    sub rsp, 60h
    xor ecx, ecx
    lea rdx, [szStaticClass]
    lea r8, [lbl_find_what]
    mov r9d, 50000000h              ; WS_CHILD | WS_VISIBLE
    mov qword [rsp+20h], 16
    mov qword [rsp+28h], 18
    mov qword [rsp+30h], 100
    mov qword [rsp+38h], 20
    mov rax, [hWndFindDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], 0
    mov rax, [hInst]
    mov [rsp+50h], rax
    mov qword [rsp+58h], 0
    call [CreateWindowExA]
    add rsp, 60h
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontBold]
    mov r9d, 1
    call [SendMessageA]

    ; 2. Find What Edit Box (x=120, y=16, w=224, h=24)
    sub rsp, 60h
    mov ecx, 00000200h              ; WS_EX_CLIENTEDGE
    lea rdx, [szEditClass]
    lea r8, [szFindQuery]
    mov r9d, 50010080h              ; WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_AUTOHSCROLL
    mov qword [rsp+20h], 120
    mov qword [rsp+28h], 16
    mov qword [rsp+30h], 224
    mov qword [rsp+38h], 24
    mov rax, [hWndFindDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], ID_FIND_EDIT_FIND
    mov rax, [hInst]
    mov [rsp+50h], rax
    mov qword [rsp+58h], 0
    call [CreateWindowExA]
    add rsp, 60h
    mov [hFindEditQuery], rax
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    ; 3. "Replace with:" label (x=16, y=50, w=100, h=20)
    sub rsp, 60h
    xor ecx, ecx
    lea rdx, [szStaticClass]
    lea r8, [lbl_replace_with]
    mov r9d, 50000000h
    mov qword [rsp+20h], 16
    mov qword [rsp+28h], 50
    mov qword [rsp+30h], 100
    mov qword [rsp+38h], 20
    mov rax, [hWndFindDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], 0
    mov rax, [hInst]
    mov [rsp+50h], rax
    mov qword [rsp+58h], 0
    call [CreateWindowExA]
    add rsp, 60h
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontBold]
    mov r9d, 1
    call [SendMessageA]

    ; 4. Replace With Edit Box (x=120, y=48, w=224, h=24)
    sub rsp, 60h
    mov ecx, 00000200h              ; WS_EX_CLIENTEDGE
    lea rdx, [szEditClass]
    lea r8, [szReplaceWith]
    mov r9d, 50010080h              ; WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_AUTOHSCROLL
    mov qword [rsp+20h], 120
    mov qword [rsp+28h], 48
    mov qword [rsp+30h], 224
    mov qword [rsp+38h], 24
    mov rax, [hWndFindDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], ID_FIND_EDIT_REPLACE
    mov rax, [hInst]
    mov [rsp+50h], rax
    mov qword [rsp+58h], 0
    call [CreateWindowExA]
    add rsp, 60h
    mov [hFindEditReplace], rax
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    ; 5. "Match case" Checkbox (x=120, y=80, w=180, h=20)
    sub rsp, 60h
    xor ecx, ecx
    lea rdx, [szButtonClass]
    lea r8, [chk_match_case]
    mov r9d, 50010003h              ; WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_AUTOCHECKBOX
    mov qword [rsp+20h], 120
    mov qword [rsp+28h], 80
    mov qword [rsp+30h], 180
    mov qword [rsp+38h], 20
    mov rax, [hWndFindDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], ID_FIND_CHK_CASE
    mov rax, [hInst]
    mov [rsp+50h], rax
    mov qword [rsp+58h], 0
    call [CreateWindowExA]
    add rsp, 60h
    mov [hFindChkCase], rax
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    ; 6. "Match whole word only" Checkbox (x=120, y=104, w=200, h=20)
    sub rsp, 60h
    xor ecx, ecx
    lea rdx, [szButtonClass]
    lea r8, [chk_match_word]
    mov r9d, 50010003h
    mov qword [rsp+20h], 120
    mov qword [rsp+28h], 104
    mov qword [rsp+30h], 200
    mov qword [rsp+38h], 20
    mov rax, [hWndFindDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], ID_FIND_CHK_WORD
    mov rax, [hInst]
    mov [rsp+50h], rax
    mov qword [rsp+58h], 0
    call [CreateWindowExA]
    add rsp, 60h
    mov [hFindChkWord], rax
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    ; 7. Status Label (x=16, y=136, w=328, h=34)
    sub rsp, 60h
    xor ecx, ecx
    lea rdx, [szStaticClass]
    lea r8, [msg_find_ready]
    mov r9d, 50000000h
    mov qword [rsp+20h], 16
    mov qword [rsp+28h], 136
    mov qword [rsp+30h], 328
    mov qword [rsp+38h], 34
    mov rax, [hWndFindDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], ID_FIND_STATIC_STATUS
    mov rax, [hInst]
    mov [rsp+50h], rax
    mov qword [rsp+58h], 0
    call [CreateWindowExA]
    add rsp, 60h
    mov [hFindStaticStatus], rax
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontSmall]
    mov r9d, 1
    call [SendMessageA]

    ; 8. Action Buttons (Right Column, x=354, w=110, h=26)
    ; Button: Find Next
    sub rsp, 60h
    xor ecx, ecx
    lea rdx, [szButtonClass]
    lea r8, [btn_find_next_txt]
    mov r9d, 50010001h              ; WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_DEFPUSHBUTTON
    mov qword [rsp+20h], 354
    mov qword [rsp+28h], 15
    mov qword [rsp+30h], 110
    mov qword [rsp+38h], 26
    mov rax, [hWndFindDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], ID_FIND_BTN_NEXT
    mov rax, [hInst]
    mov [rsp+50h], rax
    mov qword [rsp+58h], 0
    call [CreateWindowExA]
    add rsp, 60h
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    ; Button: Replace
    sub rsp, 60h
    xor ecx, ecx
    lea rdx, [szButtonClass]
    lea r8, [btn_replace_one_txt]
    mov r9d, 50010000h              ; WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON
    mov qword [rsp+20h], 354
    mov qword [rsp+28h], 46
    mov qword [rsp+30h], 110
    mov qword [rsp+38h], 26
    mov rax, [hWndFindDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], ID_FIND_BTN_REPLACE
    mov rax, [hInst]
    mov [rsp+50h], rax
    mov qword [rsp+58h], 0
    call [CreateWindowExA]
    add rsp, 60h
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    ; Button: Replace All
    sub rsp, 60h
    xor ecx, ecx
    lea rdx, [szButtonClass]
    lea r8, [btn_replace_all_txt]
    mov r9d, 50010000h
    mov qword [rsp+20h], 354
    mov qword [rsp+28h], 77
    mov qword [rsp+30h], 110
    mov qword [rsp+38h], 26
    mov rax, [hWndFindDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], ID_FIND_BTN_REPLACEALL
    mov rax, [hInst]
    mov [rsp+50h], rax
    mov qword [rsp+58h], 0
    call [CreateWindowExA]
    add rsp, 60h
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    ; Button: Close
    sub rsp, 60h
    xor ecx, ecx
    lea rdx, [szButtonClass]
    lea r8, [btn_find_close_txt]
    mov r9d, 50010000h
    mov qword [rsp+20h], 354
    mov qword [rsp+28h], 108
    mov qword [rsp+30h], 110
    mov qword [rsp+38h], 26
    mov rax, [hWndFindDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], ID_FIND_BTN_CLOSE
    mov rax, [hInst]
    mov [rsp+50h], rax
    mov qword [rsp+58h], 0
    call [CreateWindowExA]
    add rsp, 60h
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    ; Set initial focus
    test ebx, ebx
    jnz .focus_rep_init

    mov rcx, [hFindEditQuery]
    call [SetFocus]
    mov rcx, [hFindEditQuery]
    mov edx, EM_SETSEL
    xor r8d, r8d
    mov r9d, -1
    call [SendMessageA]
    jmp .find_show_done

.focus_rep_init:
    mov rcx, [hFindEditReplace]
    call [SetFocus]

.find_show_done:
    mov rbx, [rbp-08h]
    mov r12, [rbp-10h]
    mov r13, [rbp-18h]
    mov r14, [rbp-20h]
    leave
    ret


; =============================================================================
; DoInsertDateTime
; Queries current local date & time via GetLocalTime and inserts it at caret.
; =============================================================================
DoInsertDateTime:
    push rbp
    mov rbp, rsp
    sub rsp, 40h

    lea rcx, [sys_time]
    call [GetLocalTime]

    movzx r8d, word [sys_time]      ; wYear
    movzx r9d, word [sys_time+2]    ; wMonth
    movzx eax, word [sys_time+6]    ; wDay
    mov dword [rsp+20h], eax
    movzx eax, word [sys_time+8]    ; wHour
    mov dword [rsp+28h], eax
    movzx eax, word [sys_time+10]   ; wMinute
    mov dword [rsp+30h], eax
    lea rcx, [szTemp]
    lea rdx, [fmt_date_str]
    call [sprintf]

    lea rcx, [szTemp]
    call EditorInsertSnippet

    leave
    ret


; =============================================================================
; ShowShortcutsDialog, ShowAsmArchitectureDialog, ShowAboutDialog
; =============================================================================
ShowShortcutsDialog:
    push rbp
    mov rbp, rsp
    sub rsp, 20h
    mov rcx, [hWnd]
    lea rdx, [dlg_keys_msg]
    lea r8, [dlg_keys_title]
    mov r9d, MB_OK or MB_ICONINFORMATION
    call ShowAppMessageBox
    leave
    ret

ShowAsmArchitectureDialog:
    push rbp
    mov rbp, rsp
    sub rsp, 20h
    mov rcx, [hWnd]
    lea rdx, [dlg_asm_msg]
    lea r8, [dlg_asm_title]
    mov r9d, MB_OK or MB_ICONINFORMATION
    call ShowAppMessageBox
    leave
    ret

ShowAboutDialog:
    push rbp
    mov rbp, rsp
    sub rsp, 20h
    mov rcx, [hWnd]
    lea rdx, [dlg_about_msg]
    lea r8, [dlg_about_title]
    mov r9d, MB_OK or MB_ICONINFORMATION
    call ShowAppMessageBox
    leave
    ret


; =============================================================================
; RtfEscapeString
; Escapes RTF special characters: '\' -> '\\', '{' -> '\{', '}' -> '\}'
; RCX = lpSrc (input null-terminated string)
; RDX = lpDst (output buffer)
; R8D = cbMax (output buffer capacity in bytes)
; =============================================================================
RtfEscapeString:
    push rbp
    mov rbp, rsp
    push rsi
    push rdi

    mov rsi, rcx
    mov rdi, rdx
    mov r9d, r8d
    dec r9d                 ; reserve 1 byte for null terminator

.rtf_esc_loop:
    cmp r9d, 2
    jle .rtf_esc_done
    lodsb
    test al, al
    jz .rtf_esc_done

    cmp al, '\'
    je .rtf_esc_backslash
    cmp al, '{'
    je .rtf_esc_brace_open
    cmp al, '}'
    je .rtf_esc_brace_close

    stosb
    dec r9d
    jmp .rtf_esc_loop

.rtf_esc_backslash:
    mov byte [rdi], '\'
    mov byte [rdi+1], '\'
    add rdi, 2
    sub r9d, 2
    jmp .rtf_esc_loop

.rtf_esc_brace_open:
    mov byte [rdi], '\'
    mov byte [rdi+1], '{'
    add rdi, 2
    sub r9d, 2
    jmp .rtf_esc_loop

.rtf_esc_brace_close:
    mov byte [rdi], '\'
    mov byte [rdi+1], '}'
    add rdi, 2
    sub r9d, 2
    jmp .rtf_esc_loop

.rtf_esc_done:
    mov byte [rdi], 0
    pop rdi
    pop rsi
    leave
    ret


; =============================================================================
; ConvertUtf8MathToRtf
; Translates UTF-8 math string into RTF with \uN? unicode control words.
; Special RTF chars '\', '{', '}' are escaped as '\\', '\{', '\}'.
; Multibyte UTF-8 chars are decoded to Unicode codepoint U and emitted as '\uU?'.
; RCX = lpSrc (input UTF-8 string)
; RDX = lpDst (output RTF string)
; R8D = cbMax (output buffer capacity in bytes)
; =============================================================================
ConvertUtf8MathToRtf:
    push rbp
    mov rbp, rsp
    push rbx
    push rsi
    push rdi
    push r12
    push r13
    sub rsp, 40h

    mov rsi, rcx            ; rsi = src
    mov rdi, rdx            ; rdi = dst
    mov r12d, r8d
    dec r12d

.conv_loop:
    cmp r12d, 12
    jle .conv_done
    movzx eax, byte [rsi]
    test al, al
    jz .conv_done

    cmp al, 80h
    jae .conv_2byte

    inc rsi
    cmp al, '\'
    je .esc_slash
    cmp al, '{'
    je .esc_brace_open
    cmp al, '}'
    je .esc_brace_close

    stosb
    dec r12d
    jmp .conv_loop

.esc_slash:
    mov byte [rdi], '\'
    mov byte [rdi+1], '\'
    add rdi, 2
    sub r12d, 2
    jmp .conv_loop

.esc_brace_open:
    mov byte [rdi], '\'
    mov byte [rdi+1], '{'
    add rdi, 2
    sub r12d, 2
    jmp .conv_loop

.esc_brace_close:
    mov byte [rdi], '\'
    mov byte [rdi+1], '}'
    add rdi, 2
    sub r12d, 2
    jmp .conv_loop

.conv_2byte:
    cmp al, 0E0h
    jae .conv_3byte

    movzx ecx, byte [rsi+1]
    test cl, cl
    jz .conv_done

    and eax, 1Fh
    shl eax, 6
    and ecx, 3Fh
    or eax, ecx
    add rsi, 2
    jmp .emit_u

.conv_3byte:
    cmp al, 0F0h
    jae .skip_byte

    movzx ecx, byte [rsi+1]
    test cl, cl
    jz .conv_done
    movzx edx, byte [rsi+2]
    test dl, dl
    jz .conv_done

    and eax, 0Fh
    shl eax, 12
    and ecx, 3Fh
    shl ecx, 6
    or eax, ecx
    and edx, 3Fh
    or eax, edx
    add rsi, 3
    jmp .emit_u

.skip_byte:
    inc rsi
    jmp .conv_loop

.emit_u:
    mov r8d, eax
    lea rdx, [fmt_rtf_u_escape]
    mov rcx, rdi
    call [sprintf]

    mov rcx, rdi
    call [strlen]
    add rdi, rax
    sub r12d, eax
    jmp .conv_loop

.conv_done:
    mov byte [rdi], 0
    add rsp, 40h
    pop r13
    pop r12
    pop rdi
    pop rsi
    pop rbx
    leave
    ret


; =============================================================================
; Utf8ToWide
; Converts null-terminated UTF-8 string in RCX to UTF-16LE in szWideTemp.
; Returns RAX = &szWideTemp.
; =============================================================================
Utf8ToWide:
    push rbp
    mov rbp, rsp
    sub rsp, 40h

    mov word [szWideTemp], 0
    test rcx, rcx
    jz .utw_done

    mov r8, rcx
    mov ecx, 65001          ; CP_UTF8
    xor edx, edx
    mov r9d, -1
    lea rax, [szWideTemp]
    mov [rsp+20h], rax
    mov dword [rsp+28h], 4000
    call [MultiByteToWideChar]

.utw_done:
    lea rax, [szWideTemp]
    leave
    ret


; =============================================================================
; SetWindowTextUtf8
; RCX = hWnd, RDX = pszUtf8
; =============================================================================
SetWindowTextUtf8:
    push rbp
    mov rbp, rsp
    push r12
    sub rsp, 38h

    mov r12, rcx
    test r12, r12
    jz .swtu_done
    mov rcx, rdx
    call Utf8ToWide

    mov rcx, r12
    mov edx, WM_SETTEXT
    xor r8d, r8d
    lea r9, [szWideTemp]
    call [SendMessageW]

.swtu_done:
    add rsp, 38h
    pop r12
    leave
    ret


; =============================================================================
; ComboAddUtf8
; RCX = hCombo, RDX = pszUtf8
; =============================================================================
ComboAddUtf8:
    push rbp
    mov rbp, rsp
    push r12
    sub rsp, 38h

    mov r12, rcx
    test r12, r12
    jz .cau_done
    mov rcx, rdx
    call Utf8ToWide

    mov rcx, r12
    mov edx, CB_ADDSTRING
    xor r8d, r8d
    lea r9, [szWideTemp]
    call [SendMessageW]

.cau_done:
    add rsp, 38h
    pop r12
    leave
    ret


; =============================================================================
; TabAddUtf8
; RCX = hTab, EDX = tabIdx, R8 = pszUtf8
; =============================================================================
TabAddUtf8:
    push rbp
    mov rbp, rsp
    push rdi
    push r12
    push r13
    sub rsp, 38h

    mov r12, rcx
    mov r13d, edx
    mov rcx, r8
    call Utf8ToWide

    lea rdi, [tcitem]
    xor eax, eax
    mov ecx, 48
    rep stosb
    mov dword [tcitem], TCIF_TEXT
    lea rax, [szWideTemp]
    mov qword [tcitem+16], rax

    mov rcx, r12
    mov edx, TCM_INSERTITEMW
    mov r8d, r13d
    lea r9, [tcitem]
    call [SendMessageW]

    add rsp, 38h
    pop r13
    pop r12
    pop rdi
    leave
    ret


; =============================================================================
; CreateCtrlUtf8
; Creates a Unicode Win32 control from a UTF-8 title string and sets its font.
; Parameters:
;   RCX       = lpClassNameW (e.g., wszStaticClass, wszButtonClass, etc.)
;   RDX       = pszTitleUtf8 (or 0)
;   R8D       = dwStyle
;   R9D       = x
;   [rbp+30h] = y
;   [rbp+38h] = w
;   [rbp+40h] = h
;   [rbp+48h] = hWndParent
;   [rbp+50h] = id
;   [rbp+58h] = hFont (if non-zero, sends WM_SETFONT)
; Returns RAX = hWnd
; =============================================================================
CreateCtrlUtf8:
    push rbp
    mov rbp, rsp
    push rbx
    push r12
    push r13
    push r14
    sub rsp, 70h

    mov r12, rcx            ; lpClassNameW
    mov r13d, r8d           ; dwStyle
    mov r14d, r9d           ; x

    mov rcx, rdx
    call Utf8ToWide         ; converts RDX -> szWideTemp

    xor ecx, ecx            ; dwExStyle = 0
    mov rdx, r12            ; lpClassNameW
    lea r8, [szWideTemp]    ; lpWindowNameW
    mov r9d, r13d           ; dwStyle
    mov [rsp+20h], r14d     ; x
    mov eax, [rbp+30h]
    mov [rsp+28h], eax      ; y
    mov eax, [rbp+38h]
    mov [rsp+30h], eax      ; w
    mov eax, [rbp+40h]
    mov [rsp+38h], eax      ; h
    mov rax, [rbp+48h]
    mov [rsp+40h], rax      ; hWndParent
    mov rax, [rbp+50h]
    mov [rsp+48h], rax      ; hMenu / ID
    mov rax, [hInst]
    mov [rsp+50h], rax      ; hInstance
    mov qword [rsp+58h], 0
    call [CreateWindowExW]
    mov rbx, rax            ; rbx = hWnd

    mov r8, [rbp+58h]       ; hFont
    test r8, r8
    jz .ccu_done
    test rbx, rbx
    jz .ccu_done

    mov rcx, rbx
    mov edx, WM_SETFONT
    mov r9d, 1
    call [SendMessageA]

.ccu_done:
    mov rax, rbx
    add rsp, 70h
    pop r14
    pop r13
    pop r12
    pop rbx
    leave
    ret


; =============================================================================
; CreateCtrlExUtf8
; Creates a Unicode Win32 control using CreateWindowEx-style arguments:
;   ECX       = dwExStyle
;   RDX       = lpClassNameW
;   R8        = pszTitleUtf8 (or 0)
;   R9D       = dwStyle
;   [rbp+30h] = x (dword)
;   [rbp+38h] = y (dword)
;   [rbp+40h] = w (dword)
;   [rbp+48h] = h (dword)
;   [rbp+50h] = hWndParent (qword)
;   [rbp+58h] = id (qword)
; Returns RAX = hWnd
; =============================================================================
CreateCtrlExUtf8:
    push rbp
    mov rbp, rsp
    push rbx
    push r12
    push r13
    push r14
    sub rsp, 70h

    mov r12d, ecx           ; dwExStyle
    mov r13, rdx            ; lpClassNameW
    mov r14d, r9d           ; dwStyle

    mov rcx, r8
    call Utf8ToWide         ; converts R8 -> szWideTemp

    mov ecx, r12d           ; dwExStyle
    mov rdx, r13            ; lpClassNameW
    lea r8, [szWideTemp]    ; lpWindowNameW
    mov r9d, r14d           ; dwStyle
    mov eax, [rbp+30h]
    mov [rsp+20h], eax      ; x
    mov eax, [rbp+38h]
    mov [rsp+28h], eax      ; y
    mov eax, [rbp+40h]
    mov [rsp+30h], eax      ; w
    mov eax, [rbp+48h]
    mov [rsp+38h], eax      ; h
    mov rax, [rbp+50h]
    mov [rsp+40h], rax      ; hWndParent
    mov rax, [rbp+58h]
    mov [rsp+48h], rax      ; hMenu / ID
    mov rax, [hInst]
    mov [rsp+50h], rax      ; hInstance
    mov qword [rsp+58h], 0
    call [CreateWindowExW]

    add rsp, 70h
    pop r14
    pop r13
    pop r12
    pop rbx
    leave
    ret



; =============================================================================
; SetEqUniFromUtf8
; Converts UTF-8 string to UTF-16 and updates hEqEditUni via SendMessageW WM_SETTEXT.
; Input: RCX = pointer to null-terminated UTF-8 string
; =============================================================================
SetEqUniFromUtf8:
    push rbp
    mov rbp, rsp
    sub rsp, 40h

    test rcx, rcx
    jz .sequ_done

    call Utf8ToWide

    mov rcx, [hEqEditUni]
    test rcx, rcx
    jz .sequ_done
    mov edx, WM_SETTEXT
    xor r8d, r8d
    lea r9, [szWideTemp]
    call [SendMessageW]

.sequ_done:
    leave
    ret


; =============================================================================
; ConvertLatexToUnicodeMath
; Fast parser that converts LaTeX math string into elegant UnicodeMath (UTF-8).
; Input:
;   RCX = pointer to null-terminated LaTeX ASCII/UTF-8 string
;   RDX = pointer to destination UTF-8 buffer
;   R8D = maximum destination buffer capacity (bytes)
; =============================================================================
ConvertLatexToUnicodeMath:
    push rbp
    mov rbp, rsp
    push rbx
    push rsi
    push rdi
    push r12
    push r13
    push r14
    push r15
    sub rsp, 30h

    mov rsi, rcx            ; rsi = src
    mov rdi, rdx            ; rdi = dst
    mov r12d, r8d           ; r12d = maxLen
    dec r12d                ; reserve for null terminator
    xor r14d, r14d          ; r14d = open paren depth from \frac or \sqrt

.cl_loop:
    cmp r12d, 16
    jle .cl_done
    movzx eax, byte [rsi]
    test al, al
    jz .cl_done

    cmp al, '\'
    je .cl_backslash
    cmp al, '^'
    je .cl_superscript
    cmp al, '_'
    je .cl_subscript
    cmp al, '{'
    je .cl_skip_brace
    cmp al, '}'
    je .cl_close_brace

    ; Regular character
    mov [rdi], al
    inc rsi
    inc rdi
    dec r12d
    jmp .cl_loop

.cl_skip_brace:
    inc rsi
    jmp .cl_loop

.cl_close_brace:
    inc rsi
    ; Check if followed by '{' -> numerator/denominator separator of \frac{A}{B}
    cmp byte [rsi], '{'
    jne .chk_close_paren
    inc rsi                 ; skip '{'
    mov byte [rdi], ')'
    mov byte [rdi+1], ' '
    mov byte [rdi+2], '/'
    mov byte [rdi+3], ' '
    mov byte [rdi+4], '('
    add rdi, 5
    sub r12d, 5
    jmp .cl_loop

.chk_close_paren:
    test r14d, r14d
    jle .cl_loop
    dec r14d
    mov byte [rdi], ')'
    inc rdi
    dec r12d
    jmp .cl_loop

.cl_backslash:
    inc rsi                 ; skip '\'

    ; Check "\," or "\;" or "\ "
    mov al, [rsi]
    cmp al, ','
    je .emit_single_space
    cmp al, ';'
    je .emit_single_space
    cmp al, ' '
    je .emit_single_space
    cmp al, '\'
    jne .chk_frac
    ; "\\" -> " ; " (row separator in matrix/cases)
    inc rsi
    mov byte [rdi], ' '
    mov byte [rdi+1], ';'
    mov byte [rdi+2], ' '
    add rdi, 3
    sub r12d, 3
    jmp .cl_loop

.emit_single_space:
    inc rsi
    mov byte [rdi], ' '
    inc rdi
    dec r12d
    jmp .cl_loop

.chk_frac:
    ; Check "frac{"
    cmp byte [rsi], 'f'
    jne .chk_sqrt
    cmp byte [rsi+1], 'r'
    jne .chk_sqrt
    cmp byte [rsi+2], 'a'
    jne .chk_sqrt
    cmp byte [rsi+3], 'c'
    jne .chk_sqrt
    cmp byte [rsi+4], '{'
    jne .chk_sqrt
    add rsi, 5
    mov byte [rdi], '('
    inc rdi
    dec r12d
    inc r14d
    jmp .cl_loop

.chk_sqrt:
    ; Check "sqrt"
    cmp byte [rsi], 's'
    jne .chk_binom
    cmp byte [rsi+1], 'q'
    jne .chk_binom
    cmp byte [rsi+2], 'r'
    jne .chk_binom
    cmp byte [rsi+3], 't'
    jne .chk_binom
    add rsi, 4
    ; Check optional "[n]"
    cmp byte [rsi], '['
    jne .sqrt_after_opt
    inc rsi
.skip_sqrt_deg:
    mov al, [rsi]
    test al, al
    jz .sqrt_after_opt
    inc rsi
    cmp al, ']'
    je .sqrt_after_opt
    call .emit_sup_char
    jmp .skip_sqrt_deg

.sqrt_after_opt:
    ; Emit '√' (0xE2, 0x88, 0x9A)
    mov byte [rdi], 0E2h
    mov byte [rdi+1], 88h
    mov byte [rdi+2], 9Ah
    add rdi, 3
    sub r12d, 3
    cmp byte [rsi], '{'
    jne .cl_loop
    inc rsi
    mov byte [rdi], '('
    inc rdi
    dec r12d
    inc r14d
    jmp .cl_loop

.chk_binom:
    ; Check "binom{"
    cmp byte [rsi], 'b'
    jne .chk_begin_end
    cmp byte [rsi+1], 'i'
    jne .chk_begin_end
    cmp byte [rsi+2], 'n'
    jne .chk_begin_end
    cmp byte [rsi+3], 'o'
    jne .chk_begin_end
    cmp byte [rsi+4], 'm'
    jne .chk_begin_end
    cmp byte [rsi+5], '{'
    jne .chk_begin_end
    add rsi, 6
    mov byte [rdi], 'C'
    mov byte [rdi+1], '('
    add rdi, 2
    sub r12d, 2
    inc r14d
    jmp .cl_loop

.chk_begin_end:
    ; Check "begin{" or "end{"
    cmp byte [rsi], 'b'
    jne .chk_end_env
    cmp byte [rsi+1], 'e'
    jne .chk_end_env
    cmp byte [rsi+2], 'g'
    jne .chk_end_env
    cmp byte [rsi+3], 'i'
    jne .chk_end_env
    cmp byte [rsi+4], 'n'
    jne .chk_end_env
    cmp byte [rsi+5], '{'
    jne .chk_end_env
    add rsi, 6
.skip_beg_env:
    mov al, [rsi]
    test al, al
    jz .cl_loop
    inc rsi
    cmp al, '}'
    jne .skip_beg_env
    mov byte [rdi], '['
    mov byte [rdi+1], ' '
    add rdi, 2
    sub r12d, 2
    jmp .cl_loop

.chk_end_env:
    cmp byte [rsi], 'e'
    jne .chk_quad
    cmp byte [rsi+1], 'n'
    jne .chk_quad
    cmp byte [rsi+2], 'd'
    jne .chk_quad
    cmp byte [rsi+3], '{'
    jne .chk_quad
    add rsi, 4
.skip_end_env:
    mov al, [rsi]
    test al, al
    jz .cl_loop
    inc rsi
    cmp al, '}'
    jne .skip_end_env
    mov byte [rdi], ' '
    mov byte [rdi+1], ']'
    add rdi, 2
    sub r12d, 2
    jmp .cl_loop

.chk_quad:
    ; Check "quad" / "qquad"
    cmp byte [rsi], 'q'
    jne .chk_left_right
    cmp byte [rsi+1], 'u'
    jne .chk_qquad
    cmp byte [rsi+2], 'a'
    jne .chk_qquad
    cmp byte [rsi+3], 'd'
    jne .chk_qquad
    add rsi, 4
    mov byte [rdi], ' '
    mov byte [rdi+1], ' '
    add rdi, 2
    sub r12d, 2
    jmp .skip_opt_space

.chk_qquad:
    cmp byte [rsi+1], 'q'
    jne .chk_left_right
    cmp byte [rsi+2], 'u'
    jne .chk_left_right
    cmp byte [rsi+3], 'a'
    jne .chk_left_right
    cmp byte [rsi+4], 'd'
    jne .chk_left_right
    add rsi, 5
    mov byte [rdi], ' '
    mov byte [rdi+1], ' '
    mov byte [rdi+2], ' '
    mov byte [rdi+3], ' '
    add rdi, 4
    sub r12d, 4
    jmp .skip_opt_space

.chk_left_right:
    ; Check "left" / "right"
    cmp byte [rsi], 'l'
    jne .chk_right
    cmp byte [rsi+1], 'e'
    jne .chk_right
    cmp byte [rsi+2], 'f'
    jne .chk_right
    cmp byte [rsi+3], 't'
    jne .chk_right
    add rsi, 4
    jmp .skip_opt_space

.chk_right:
    cmp byte [rsi], 'r'
    jne .chk_table_cmds
    cmp byte [rsi+1], 'i'
    jne .chk_table_cmds
    cmp byte [rsi+2], 'g'
    jne .chk_table_cmds
    cmp byte [rsi+3], 'h'
    jne .chk_table_cmds
    cmp byte [rsi+4], 't'
    jne .chk_table_cmds
    add rsi, 5
    jmp .skip_opt_space

.chk_table_cmds:
    ; Scan latex_cmd_map: each entry is [dq pszLatexCmd, dq pszUniUtf8]
    lea rbx, [latex_cmd_map]
.cmd_map_loop:
    mov r13, [rbx]          ; pszLatexCmd
    test r13, r13
    jz .chk_generic_macro

    ; Compare rsi with r13
    xor ecx, ecx
.cmp_cmd_chars:
    mov al, [r13 + rcx]
    test al, al
    jz .cmd_chars_matched
    cmp al, [rsi + rcx]
    jne .next_cmd_entry
    inc ecx
    jmp .cmp_cmd_chars

.cmd_chars_matched:
    ; Ensure next char in rsi is NOT a letter [a-zA-Z] so e.g. "\in" doesn't match "\int"
    mov al, [rsi + rcx]
    cmp al, 'A'
    jb .cmd_exact_match
    cmp al, 'Z'
    jbe .next_cmd_entry
    cmp al, 'a'
    jb .cmd_exact_match
    cmp al, 'z'
    jbe .next_cmd_entry

.cmd_exact_match:
    add rsi, rcx            ; advance rsi past command name
    mov r15, [rbx+8]        ; pszUniUtf8
.copy_uni_utf8:
    mov al, [r15]
    test al, al
    jz .skip_opt_space
    mov [rdi], al
    inc r15
    inc rdi
    dec r12d
    jmp .copy_uni_utf8

.next_cmd_entry:
    add rbx, 16
    jmp .cmd_map_loop

.chk_generic_macro:
    ; Skip unknown macro letters
.skip_macro_letters:
    mov al, [rsi]
    cmp al, 'A'
    jb .cl_loop
    cmp al, 'Z'
    jbe .do_skip_m
    cmp al, 'a'
    jb .cl_loop
    cmp al, 'z'
    ja .cl_loop
.do_skip_m:
    inc rsi
    jmp .skip_macro_letters

.skip_opt_space:
    cmp byte [rsi], ' '
    jne .cl_loop
    inc rsi
    jmp .cl_loop

.cl_superscript:
    inc rsi                 ; skip '^'
    mov al, [rsi]
    cmp al, '{'
    jne .sup_single
    inc rsi                 ; skip '{'
.sup_brace_loop:
    mov al, [rsi]
    test al, al
    jz .cl_loop
    cmp al, '}'
    je .sup_brace_end
    call .emit_sup_char
    inc rsi
    jmp .sup_brace_loop
.sup_brace_end:
    inc rsi
    jmp .cl_loop

.sup_single:
    mov al, [rsi]
    call .emit_sup_char
    inc rsi
    jmp .cl_loop

.emit_sup_char:
    cmp al, '0'
    jne @f
    mov byte [rdi], 0E2h
    mov byte [rdi+1], 81h
    mov byte [rdi+2], 0B0h
    add rdi, 3
    sub r12d, 3
    ret
@@:
    cmp al, '1'
    jne @f
    mov byte [rdi], 0C2h
    mov byte [rdi+1], 0B9h
    add rdi, 2
    sub r12d, 2
    ret
@@:
    cmp al, '2'
    jne @f
    mov byte [rdi], 0C2h
    mov byte [rdi+1], 0B2h
    add rdi, 2
    sub r12d, 2
    ret
@@:
    cmp al, '3'
    jne @f
    mov byte [rdi], 0C2h
    mov byte [rdi+1], 0B3h
    add rdi, 2
    sub r12d, 2
    ret
@@:
    cmp al, '4'
    jne @f
    mov byte [rdi], 0E2h
    mov byte [rdi+1], 81h
    mov byte [rdi+2], 0B4h
    add rdi, 3
    sub r12d, 3
    ret
@@:
    cmp al, '5'
    jne @f
    mov byte [rdi], 0E2h
    mov byte [rdi+1], 81h
    mov byte [rdi+2], 0B5h
    add rdi, 3
    sub r12d, 3
    ret
@@:
    cmp al, '6'
    jne @f
    mov byte [rdi], 0E2h
    mov byte [rdi+1], 81h
    mov byte [rdi+2], 0B6h
    add rdi, 3
    sub r12d, 3
    ret
@@:
    cmp al, '7'
    jne @f
    mov byte [rdi], 0E2h
    mov byte [rdi+1], 81h
    mov byte [rdi+2], 0B7h
    add rdi, 3
    sub r12d, 3
    ret
@@:
    cmp al, '8'
    jne @f
    mov byte [rdi], 0E2h
    mov byte [rdi+1], 81h
    mov byte [rdi+2], 0B8h
    add rdi, 3
    sub r12d, 3
    ret
@@:
    cmp al, '9'
    jne @f
    mov byte [rdi], 0E2h
    mov byte [rdi+1], 81h
    mov byte [rdi+2], 0B9h
    add rdi, 3
    sub r12d, 3
    ret
@@:
    cmp al, 'n'
    jne @f
    mov byte [rdi], 0E2h
    mov byte [rdi+1], 81h
    mov byte [rdi+2], 0BFh
    add rdi, 3
    sub r12d, 3
    ret
@@:
    cmp al, 'i'
    jne @f
    mov byte [rdi], 0E2h
    mov byte [rdi+1], 81h
    mov byte [rdi+2], 0B1h
    add rdi, 3
    sub r12d, 3
    ret
@@:
    cmp al, 'x'
    jne @f
    mov byte [rdi], 0CAh
    mov byte [rdi+1], 0A3h
    add rdi, 2
    sub r12d, 2
    ret
@@:
    cmp al, 'y'
    jne @f
    mov byte [rdi], 0CAh
    mov byte [rdi+1], 0A8h
    add rdi, 2
    sub r12d, 2
    ret
@@:
    cmp al, '+'
    jne @f
    mov byte [rdi], 0E2h
    mov byte [rdi+1], 81h
    mov byte [rdi+2], 0BAh
    add rdi, 3
    sub r12d, 3
    ret
@@:
    cmp al, '-'
    jne @f
    mov byte [rdi], 0E2h
    mov byte [rdi+1], 81h
    mov byte [rdi+2], 0BBh
    add rdi, 3
    sub r12d, 3
    ret
@@:
    cmp al, '='
    jne @f
    mov byte [rdi], 0E2h
    mov byte [rdi+1], 81h
    mov byte [rdi+2], 0BCh
    add rdi, 3
    sub r12d, 3
    ret
@@:
    cmp al, '('
    jne @f
    mov byte [rdi], 0E2h
    mov byte [rdi+1], 81h
    mov byte [rdi+2], 0BDh
    add rdi, 3
    sub r12d, 3
    ret
@@:
    cmp al, ')'
    jne @f
    mov byte [rdi], 0E2h
    mov byte [rdi+1], 81h
    mov byte [rdi+2], 0BEh
    add rdi, 3
    sub r12d, 3
    ret
@@:
    mov byte [rdi], '^'
    mov byte [rdi+1], al
    add rdi, 2
    sub r12d, 2
    ret

.cl_subscript:
    inc rsi                 ; skip '_'
    mov al, [rsi]
    cmp al, '{'
    jne .sub_single
    inc rsi                 ; skip '{'
.sub_brace_loop:
    mov al, [rsi]
    test al, al
    jz .cl_loop
    cmp al, '}'
    je .sub_brace_end
    call .emit_sub_char
    inc rsi
    jmp .sub_brace_loop
.sub_brace_end:
    inc rsi
    jmp .cl_loop

.sub_single:
    mov al, [rsi]
    call .emit_sub_char
    inc rsi
    jmp .cl_loop

.emit_sub_char:
    cmp al, '0'
    jne @f
    mov byte [rdi], 0E2h
    mov byte [rdi+1], 82h
    mov byte [rdi+2], 80h
    add rdi, 3
    sub r12d, 3
    ret
@@:
    cmp al, '1'
    jne @f
    mov byte [rdi], 0E2h
    mov byte [rdi+1], 82h
    mov byte [rdi+2], 81h
    add rdi, 3
    sub r12d, 3
    ret
@@:
    cmp al, '2'
    jne @f
    mov byte [rdi], 0E2h
    mov byte [rdi+1], 82h
    mov byte [rdi+2], 82h
    add rdi, 3
    sub r12d, 3
    ret
@@:
    cmp al, '3'
    jne @f
    mov byte [rdi], 0E2h
    mov byte [rdi+1], 82h
    mov byte [rdi+2], 83h
    add rdi, 3
    sub r12d, 3
    ret
@@:
    cmp al, '4'
    jne @f
    mov byte [rdi], 0E2h
    mov byte [rdi+1], 82h
    mov byte [rdi+2], 84h
    add rdi, 3
    sub r12d, 3
    ret
@@:
    cmp al, '5'
    jne @f
    mov byte [rdi], 0E2h
    mov byte [rdi+1], 82h
    mov byte [rdi+2], 85h
    add rdi, 3
    sub r12d, 3
    ret
@@:
    cmp al, '6'
    jne @f
    mov byte [rdi], 0E2h
    mov byte [rdi+1], 82h
    mov byte [rdi+2], 86h
    add rdi, 3
    sub r12d, 3
    ret
@@:
    cmp al, '7'
    jne @f
    mov byte [rdi], 0E2h
    mov byte [rdi+1], 82h
    mov byte [rdi+2], 87h
    add rdi, 3
    sub r12d, 3
    ret
@@:
    cmp al, '8'
    jne @f
    mov byte [rdi], 0E2h
    mov byte [rdi+1], 82h
    mov byte [rdi+2], 88h
    add rdi, 3
    sub r12d, 3
    ret
@@:
    cmp al, '9'
    jne @f
    mov byte [rdi], 0E2h
    mov byte [rdi+1], 82h
    mov byte [rdi+2], 89h
    add rdi, 3
    sub r12d, 3
    ret
@@:
    cmp al, '+'
    jne @f
    mov byte [rdi], 0E2h
    mov byte [rdi+1], 82h
    mov byte [rdi+2], 8Ah
    add rdi, 3
    sub r12d, 3
    ret
@@:
    cmp al, '-'
    jne @f
    mov byte [rdi], 0E2h
    mov byte [rdi+1], 82h
    mov byte [rdi+2], 8Bh
    add rdi, 3
    sub r12d, 3
    ret
@@:
    cmp al, 'k'
    jne @f
    mov byte [rdi], 0E2h
    mov byte [rdi+1], 82h
    mov byte [rdi+2], 96h
    add rdi, 3
    sub r12d, 3
    ret
@@:
    cmp al, 'n'
    jne @f
    mov byte [rdi], 0E2h
    mov byte [rdi+1], 82h
    mov byte [rdi+2], 99h
    add rdi, 3
    sub r12d, 3
    ret
@@:
    cmp al, 'a'
    jne @f
    mov byte [rdi], 0E2h
    mov byte [rdi+1], 82h
    mov byte [rdi+2], 90h
    add rdi, 3
    sub r12d, 3
    ret
@@:
    cmp al, 'x'
    jne @f
    mov byte [rdi], 0E2h
    mov byte [rdi+1], 82h
    mov byte [rdi+2], 93h
    add rdi, 3
    sub r12d, 3
    ret
@@:
    cmp al, 'i'
    jne @f
    mov byte [rdi], 0E1h
    mov byte [rdi+1], 0B5h
    mov byte [rdi+2], 0A2h
    add rdi, 3
    sub r12d, 3
    ret
@@:
    cmp al, 'j'
    jne @f
    mov byte [rdi], 0E2h
    mov byte [rdi+1], 0B1h
    mov byte [rdi+2], 0BCh
    add rdi, 3
    sub r12d, 3
    ret
@@:
    mov byte [rdi], '_'
    mov byte [rdi+1], al
    add rdi, 2
    sub r12d, 2
    ret

.cl_done:
    mov byte [rdi], 0
    add rsp, 30h
    pop r15
    pop r14
    pop r13
    pop r12
    pop rdi
    pop rsi
    pop rbx
    leave
    ret


; =============================================================================
; UpdateEquationDialogFromLatex
; Reads LaTeX string from hEqEditLatex, converts to UnicodeMath,
; updates hEqEditUni (UTF-16) and hEqPreview.
; =============================================================================
UpdateEquationDialogFromLatex:
    push rbp
    mov rbp, rsp
    sub rsp, 40h

    mov rcx, [hEqEditLatex]
    test rcx, rcx
    jz .uedfl_done
    lea rdx, [szEqLatexBuf]
    mov r8d, 1000
    call [GetWindowTextA]

    ; Convert LaTeX to UnicodeMath (UTF-8)
    lea rcx, [szEqLatexBuf]
    lea rdx, [szEqUniBuf]
    mov r8d, 1024
    call ConvertLatexToUnicodeMath

    ; Update hEqEditUni
    lea rcx, [szEqUniBuf]
    call SetEqUniFromUtf8

    ; Update preview box
    mov rcx, [hEqPreview]
    test rcx, rcx
    jz .uedfl_done
    mov edx, WM_SETTEXT
    xor r8d, r8d
    lea r9, [szWideTemp]    ; SetEqUniFromUtf8 already placed UTF-16 in szWideTemp
    call [SendMessageW]

.uedfl_done:
    leave
    ret


; =============================================================================
; UpdateEquationDialogFromUni
; Reads Unicode text from hEqEditUni and updates hEqPreview.
; =============================================================================
UpdateEquationDialogFromUni:
    push rbp
    mov rbp, rsp
    sub rsp, 40h

    mov rcx, [hEqEditUni]
    test rcx, rcx
    jz .uedfu_done
    lea rdx, [szWideTemp]
    mov r8d, 2048
    call [GetWindowTextW]

    mov rcx, [hEqPreview]
    test rcx, rcx
    jz .uedfu_done
    mov edx, WM_SETTEXT
    xor r8d, r8d
    lea r9, [szWideTemp]
    call [SendMessageW]

.uedfu_done:
    leave
    ret


; =============================================================================
; UpdateEquationDialogPreview
; Updates the preview static box from hEqEditUni or converts from LaTeX if needed.
; =============================================================================
UpdateEquationDialogPreview:
    push rbp
    mov rbp, rsp
    sub rsp, 40h

    mov rcx, [hEqEditUni]
    test rcx, rcx
    jz .uedp_from_lat
    lea rdx, [szWideTemp]
    mov r8d, 2048
    call [GetWindowTextW]
    cmp word [szWideTemp], 0
    je .uedp_from_lat

    ; Set preview from hEqEditUni
    mov rcx, [hEqPreview]
    test rcx, rcx
    jz .uedp_done
    mov edx, WM_SETTEXT
    xor r8d, r8d
    lea r9, [szWideTemp]
    call [SendMessageW]
    jmp .uedp_done

.uedp_from_lat:
    call UpdateEquationDialogFromLatex

.uedp_done:
    leave
    ret


; =============================================================================
; UpdateEqSymbolTabButtons
; Updates the 15 symbol buttons (hEqSymBtns[0..14]) for the selected symbol tab.
; Input: ECX = tab index (0..4)
; =============================================================================
UpdateEqSymbolTabButtons:
    push rbp
    mov rbp, rsp
    push rbx
    push rsi
    push r12
    sub rsp, 38h

    cmp ecx, 0
    jge @f
    xor ecx, ecx
@@:
    cmp ecx, 4
    jle @f
    mov ecx, 4
@@:
    mov [eqCurSymTab], ecx
    movsxd rax, ecx
    lea rdx, [eq_sym_cat_ptrs]
    mov rsi, [rdx + rax*8]  ; rsi = pointer to category table [pszDisp, pszTok]

    xor ebx, ebx            ; ebx = button slot index 0..14
.sym_slot_loop:
    cmp ebx, 15
    jge .sym_slots_done

    lea rax, [hEqSymBtns]
    mov r12, [rax + rbx*8]  ; r12 = button hWnd
    test r12, r12
    jz .next_sym_slot

    mov rdx, [rsi]          ; pszDisplayUtf8
    test rdx, rdx
    jz .hide_sym_slot

    ; Set button Unicode text and show it
    mov rcx, r12
    call SetWindowTextUtf8

    mov rcx, r12
    mov edx, 5              ; SW_SHOW
    call [ShowWindow]

    add rsi, 16             ; advance to next [pszDisp, pszTok]
    jmp .next_sym_slot

.hide_sym_slot:
    mov rcx, r12
    xor edx, edx            ; SW_HIDE
    call [ShowWindow]

.next_sym_slot:
    inc ebx
    jmp .sym_slot_loop

.sym_slots_done:
    add rsp, 38h
    pop r12
    pop rsi
    pop rbx
    leave
    ret


; =============================================================================
; EquationDialogWndProc
; Window procedure for the modal Word 365 Equation & LaTeX Editor Dialog.
; =============================================================================
EquationDialogWndProc:
    push rbp
    mov rbp, rsp
    sub rsp, 70h
    mov [rbp-08h], rbx
    mov [rbp-10h], r12
    mov [rbp-18h], r13
    mov [rbp-20h], r14
    mov [rbp-28h], r15
    mov [rbp-30h], rsi
    mov [rbp-38h], rdi

    mov r12, rcx            ; hWnd
    mov r13d, edx           ; uMsg
    mov r14, r8             ; wParam
    mov r15, r9             ; lParam

    cmp r13d, WM_COMMAND
    je .eq_on_command
    cmp r13d, WM_NOTIFY
    je .eq_on_notify
    cmp r13d, WM_ERASEBKGND
    je .eq_on_erasebkgnd
    cmp r13d, WM_PAINT
    je .eq_on_paint
    cmp r13d, WM_CTLCOLORSTATIC
    je .eq_on_ctlcolorstatic
    cmp r13d, WM_CTLCOLORBTN
    je .eq_on_ctlcolorbtn
    cmp r13d, WM_CLOSE
    je .eq_on_close
    cmp r13d, WM_DESTROY
    je .eq_on_destroy

    mov rcx, r12
    mov edx, r13d
    mov r8, r14
    mov r9, r15
    call [DefWindowProcA]
    jmp .eq_wnd_ret

.eq_on_erasebkgnd:
    sub rsp, 30h
    mov rcx, r12
    lea rdx, [rsp+20h]
    call [GetClientRect]
    mov rcx, r14            ; hDC
    lea rdx, [rsp+20h]
    mov r8, [hBrWhite]
    call [FillRect]
    add rsp, 30h
    mov eax, 1
    jmp .eq_wnd_ret

.eq_on_paint:
    sub rsp, 40h
    mov rcx, r12
    lea rdx, [ps]
    call [BeginPaint]
    mov rbx, rax            ; rbx = hDC

    ; Fill client area with pure white
    mov rcx, r12
    lea rdx, [rsp+20h]
    call [GetClientRect]
    mov rcx, rbx
    lea rdx, [rsp+20h]
    mov r8, [hBrWhite]
    call [FillRect]

    ; Draw centered rounded formula preview card (x=196, y=370, right=544, bottom=434, r=12)
    mov rcx, rbx
    mov rdx, [hPenBorder]
    call [SelectObject]
    mov rcx, rbx
    mov rdx, [hBrRulerBg]
    call [SelectObject]

    mov rcx, rbx
    mov edx, 196
    mov r8d, 370
    mov r9d, 544
    mov dword [rsp+20h], 434
    mov dword [rsp+28h], 12
    mov dword [rsp+30h], 12
    call [RoundRect]

    mov rcx, r12
    lea rdx, [ps]
    call [EndPaint]
    add rsp, 40h
    xor eax, eax
    jmp .eq_wnd_ret

.eq_on_ctlcolorbtn:
    mov rcx, r14
    mov edx, 00FFFFFFh
    call [SetBkColor]
    mov rax, [hBrWhite]
    jmp .eq_wnd_ret

.eq_on_ctlcolorstatic:
    cmp r15, [hEqPreview]
    je .eq_ctl_preview
    cmp r15, [hEqHeader]
    je .eq_ctl_header
    jmp .eq_ctl_normal

.eq_ctl_header:
    mov rcx, r14            ; hDC
    mov edx, 1              ; TRANSPARENT
    call [SetBkMode]
    mov rcx, r14
    mov edx, 00C78402h      ; #0284C7 Word Accent Blue (BGR)
    call [SetTextColor]
    mov rcx, r14
    mov edx, 00FFFFFFh
    call [SetBkColor]
    mov rax, [hBrWhite]
    jmp .eq_wnd_ret

.eq_ctl_preview:
    mov rcx, r14            ; hDC
    mov edx, 2              ; OPAQUE
    call [SetBkMode]
    mov rcx, r14
    mov edx, 002A170Fh      ; #0F172A Dark math ink (BGR)
    call [SetTextColor]
    mov rcx, r14
    mov edx, 00FCFAF8h      ; #F8FAFC card background (BGR)
    call [SetBkColor]
    mov rax, [hBrRulerBg]
    jmp .eq_wnd_ret

.eq_ctl_normal:
    mov rcx, r14
    mov edx, 2              ; OPAQUE
    call [SetBkMode]
    mov rcx, r14
    mov edx, 002A170Fh      ; #0F172A text
    call [SetTextColor]
    mov rcx, r14
    mov edx, 00FFFFFFh      ; #FFFFFF pure white background
    call [SetBkColor]
    mov rax, [hBrWhite]
    jmp .eq_wnd_ret

.eq_on_notify:
    test r15, r15
    jz .eq_notify_done
    mov rax, [r15]          ; hwndFrom
    cmp rax, [hEqSymTabs]
    jne .eq_notify_done
    mov eax, [r15+16]       ; code
    cmp eax, TCN_SELCHANGE
    jne .eq_notify_done

    mov rcx, [hEqSymTabs]
    mov edx, TCM_GETCURSEL
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]
    mov ecx, eax
    call UpdateEqSymbolTabButtons

.eq_notify_done:
    xor eax, eax
    jmp .eq_wnd_ret

.eq_on_close:
    mov rcx, r12
    call [DestroyWindow]
    xor eax, eax
    jmp .eq_wnd_ret

.eq_on_destroy:
    mov qword [hWndEqDlg], 0
    mov dword [isEditingEquation], 0
    xor eax, eax
    jmp .eq_wnd_ret

.eq_on_command:
    mov eax, r14d
    and eax, 0FFFFh         ; control / command ID
    mov edx, r14d
    shr edx, 16             ; notification code

    cmp eax, ID_EQ_BTN_CANCEL
    je .eq_cmd_cancel
    cmp eax, 2              ; IDCANCEL
    je .eq_cmd_cancel

    cmp eax, ID_EQ_BTN_COPY
    je .eq_cmd_copy

    cmp eax, ID_EQ_BTN_INSERT
    je .eq_cmd_insert
    cmp eax, 1              ; IDOK
    je .eq_cmd_insert

    ; Preset Combobox selection changed (ID_EQ_CB_PRESET = 2000, CBN_SELCHANGE = 1)
    cmp eax, ID_EQ_CB_PRESET
    jne .chk_eq_struct16
    cmp edx, CBN_SELCHANGE
    jne .eq_cmd_not_edit

    mov rcx, [hEqCbPreset]
    mov edx, CB_GETCURSEL
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]
    cmp eax, 0
    jl .eq_cmd_not_edit
    cmp eax, 8
    jg .eq_cmd_not_edit

    movsxd rbx, eax
    imul rbx, 24            ; each entry in eq_preset_combo_table is 24 bytes
    lea r13, [eq_preset_combo_table]
    add r13, rbx

    mov dword [bUpdatingEq], 1
    mov rcx, [hEqEditLatex]
    mov rdx, [r13+8]        ; pszLatex
    call [SetWindowTextA]
    mov rcx, [r13+16]       ; pszUni
    call SetEqUniFromUtf8
    call UpdateEquationDialogPreview
    mov dword [bUpdatingEq], 0
    xor eax, eax
    jmp .eq_wnd_ret

.chk_eq_struct16:
    ; 16 Math Structure buttons (ID_EQ_STR_BASE .. ID_EQ_STR_BASE + 15 = 2060..2075)
    cmp eax, ID_EQ_STR_BASE
    jb .chk_eq_legacy_ids
    cmp eax, ID_EQ_STR_BASE + 15
    ja .chk_eq_dyn_syms

    sub eax, ID_EQ_STR_BASE
    movsxd rax, eax
    shl rax, 4              ; * 16 bytes per entry
    lea rcx, [eq_struct16_table]
    mov rdx, [rcx + rax + 8] ; pszToken
    jmp .eq_insert_token

.chk_eq_dyn_syms:
    ; 15 Dynamic Category Symbol buttons (ID_EQ_SYM_BASE .. ID_EQ_SYM_BASE + 14 = 2080..2094)
    cmp eax, ID_EQ_SYM_BASE
    jb .chk_eq_legacy_ids
    cmp eax, ID_EQ_SYM_BASE + 14
    ja .chk_eq_legacy_ids

    sub eax, ID_EQ_SYM_BASE
    mov ebx, eax            ; ebx = symbol button index 0..14
    movsxd rax, dword [eqCurSymTab]
    lea rcx, [eq_sym_cat_ptrs]
    mov rsi, [rcx + rax*8]  ; rsi = category table

    xor ecx, ecx
.find_sym_tok:
    cmp qword [rsi], 0
    je .eq_cmd_not_edit
    cmp ecx, ebx
    je .found_sym_tok
    add rsi, 16
    inc ecx
    jmp .find_sym_tok

.found_sym_tok:
    mov rdx, [rsi + 8]      ; pszLatexToken
    jmp .eq_insert_token

.chk_eq_legacy_ids:
    ; Legacy Presets (2001..2009)
    cmp eax, ID_EQ_PRE_QUAD
    je .eq_pre_quad
    cmp eax, ID_EQ_PRE_EULER
    je .eq_pre_euler
    cmp eax, ID_EQ_PRE_CIRCLE
    je .eq_pre_circ
    cmp eax, ID_EQ_PRE_PYTHAGORAS
    je .eq_pre_pyth
    cmp eax, ID_EQ_PRE_ENERGY
    je .eq_pre_energy
    cmp eax, ID_EQ_PRE_INTEGRAL
    je .eq_pre_integ
    cmp eax, ID_EQ_PRE_SUM
    je .eq_pre_sum
    cmp eax, ID_EQ_PRE_FRACTION
    je .eq_pre_frac
    cmp eax, ID_EQ_PRE_RADICAL
    je .eq_pre_rad

    ; Legacy Structures (2010..2017)
    cmp eax, ID_EQ_STR_FRAC
    je .eq_tok_frac
    cmp eax, ID_EQ_STR_POW
    je .eq_tok_pow
    cmp eax, ID_EQ_STR_SUB
    je .eq_tok_sub
    cmp eax, ID_EQ_STR_SQRT
    je .eq_tok_sqrt
    cmp eax, ID_EQ_STR_INT
    je .eq_tok_int
    cmp eax, ID_EQ_STR_SUM
    je .eq_tok_sum
    cmp eax, ID_EQ_STR_PAREN
    je .eq_tok_paren
    cmp eax, ID_EQ_STR_LIM
    je .eq_tok_lim

    ; Legacy Symbols (2020..2035)
    cmp eax, ID_EQ_SYM_PI
    je .eq_sym_pi
    cmp eax, ID_EQ_SYM_PM
    je .eq_sym_pm
    cmp eax, ID_EQ_SYM_SQRT
    je .eq_sym_sqrt
    cmp eax, ID_EQ_SYM_INF
    je .eq_sym_inf
    cmp eax, ID_EQ_SYM_INT
    je .eq_sym_int
    cmp eax, ID_EQ_SYM_SUM
    je .eq_sym_sum
    cmp eax, ID_EQ_SYM_LE
    je .eq_sym_le
    cmp eax, ID_EQ_SYM_GE
    je .eq_sym_ge
    cmp eax, ID_EQ_SYM_NE
    je .eq_sym_ne
    cmp eax, ID_EQ_SYM_APPROX
    je .eq_sym_approx
    cmp eax, ID_EQ_SYM_TIMES
    je .eq_sym_times
    cmp eax, ID_EQ_SYM_DIV
    je .eq_sym_div
    cmp eax, ID_EQ_SYM_ALPHA
    je .eq_sym_alpha
    cmp eax, ID_EQ_SYM_BETA
    je .eq_sym_beta
    cmp eax, ID_EQ_SYM_THETA
    je .eq_sym_theta
    cmp eax, ID_EQ_SYM_LAMBDA
    je .eq_sym_lambda

    ; Check if LaTeX edit changed (EN_CHANGE = 0x0300)
    cmp eax, ID_EQ_EDIT_LATEX
    jne .chk_uni_edit_change
    cmp edx, 0300h
    jne .eq_cmd_not_edit
    cmp dword [bUpdatingEq], 0
    jne .eq_cmd_not_edit

    mov dword [bUpdatingEq], 1
    call UpdateEquationDialogFromLatex
    mov dword [bUpdatingEq], 0
    jmp .eq_cmd_not_edit

.chk_uni_edit_change:
    cmp eax, ID_EQ_EDIT_UNI
    jne .eq_cmd_not_edit
    cmp edx, 0300h
    jne .eq_cmd_not_edit
    cmp dword [bUpdatingEq], 0
    jne .eq_cmd_not_edit

    mov dword [bUpdatingEq], 1
    call UpdateEquationDialogFromUni
    mov dword [bUpdatingEq], 0

.eq_cmd_not_edit:
    xor eax, eax
    jmp .eq_wnd_ret

.eq_cmd_cancel:
    mov rcx, r12
    call [DestroyWindow]
    xor eax, eax
    jmp .eq_wnd_ret

.eq_cmd_copy:
    mov rcx, [hEqEditLatex]
    lea rdx, [szEqLatexBuf]
    mov r8d, 1000
    call [GetWindowTextA]

    lea rcx, [szEqLatexBuf]
    call [strlen]
    mov ebx, eax
    inc ebx

    mov ecx, 0002h          ; GMEM_MOVEABLE
    mov edx, ebx
    call [GlobalAlloc]
    test rax, rax
    jz .eq_copy_done
    mov r13, rax

    mov rcx, r13
    call [GlobalLock]
    mov rdi, rax
    lea rsi, [szEqLatexBuf]
    mov ecx, ebx
    cld
    rep movsb
    mov rcx, r13
    call [GlobalUnlock]

    mov rcx, r12
    call [OpenClipboard]
    call [EmptyClipboard]
    mov ecx, 1              ; CF_TEXT
    mov rdx, r13
    call [SetClipboardData]
    call [CloseClipboard]

.eq_copy_done:
    xor eax, eax
    jmp .eq_wnd_ret

.eq_cmd_insert:
    ; Read LaTeX & Uni
    mov rcx, [hEqEditLatex]
    lea rdx, [szEqLatexBuf]
    mov r8d, 1000
    call [GetWindowTextA]

    ; Read Uni from hEqEditUni as UTF-16, then convert to UTF-8 in szEqUniBuf
    mov rcx, [hEqEditUni]
    lea rdx, [szWideTemp]
    mov r8d, 2048
    call [GetWindowTextW]

    mov ecx, 65001          ; CP_UTF8
    xor edx, edx
    lea r8, [szWideTemp]
    mov r9d, -1
    lea rax, [szEqUniBuf]
    mov [rsp+20h], rax
    mov dword [rsp+28h], 1024
    mov qword [rsp+30h], 0
    mov qword [rsp+38h], 0
    call [WideCharToMultiByte]

    ; Escape LaTeX for RTF
    lea rcx, [szEqLatexBuf]
    lea rdx, [szEqEscapedLatex]
    mov r8d, 2000
    call RtfEscapeString

    ; Convert UTF-8 Uni Math to RTF unicode control words (\uN?)
    lea rcx, [szEqUniBuf]
    lea rdx, [szTemp]
    mov r8d, 2000
    call ConvertUtf8MathToRtf

    ; Save LaTeX into szLastInsertedLatex for subsequent editing
    lea rsi, [szEqLatexBuf]
    lea rdi, [szLastInsertedLatex]
    mov ecx, 1024
    rep movsb

    ; Check display mode checkbox (hEqChkDisplay)
    mov rcx, [hEqChkDisplay]
    test rcx, rcx
    jz .fmt_display_card
    mov edx, BM_GETCHECK
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]
    test eax, eax
    jz .fmt_inline_eq

.fmt_display_card:
    lea rcx, [szEqRtfBuf]
    lea rdx, [fmt_eq_custom_rtf]
    lea r8, [szTemp]                ; arg 1: Display string
    call [sprintf]
    jmp .do_ins_eq_rtf

.fmt_inline_eq:
    lea rcx, [szEqRtfBuf]
    lea rdx, [fmt_eq_inline_rtf]
    lea r8, [szTemp]
    call [sprintf]

.do_ins_eq_rtf:
    ; Insert RTF into document
    lea rcx, [szEqRtfBuf]
    call EditorInsertRtf

    ; Reset isEditingEquation
    mov dword [isEditingEquation], 0

    ; Close dialog
    mov rcx, r12
    call [DestroyWindow]
    xor eax, eax
    jmp .eq_wnd_ret

; Legacy Presets handlers
.eq_pre_quad:
    mov dword [bUpdatingEq], 1
    mov rcx, [hEqEditLatex]
    lea rdx, [eq_val_quad_lat]
    call [SetWindowTextA]
    lea rcx, [eq_val_quad_uni]
    call SetEqUniFromUtf8
    call UpdateEquationDialogPreview
    mov dword [bUpdatingEq], 0
    xor eax, eax
    jmp .eq_wnd_ret

.eq_pre_euler:
    mov dword [bUpdatingEq], 1
    mov rcx, [hEqEditLatex]
    lea rdx, [eq_val_euler_lat]
    call [SetWindowTextA]
    lea rcx, [eq_val_euler_uni]
    call SetEqUniFromUtf8
    call UpdateEquationDialogPreview
    mov dword [bUpdatingEq], 0
    xor eax, eax
    jmp .eq_wnd_ret

.eq_pre_circ:
    mov dword [bUpdatingEq], 1
    mov rcx, [hEqEditLatex]
    lea rdx, [eq_val_circ_lat]
    call [SetWindowTextA]
    lea rcx, [eq_val_circ_uni]
    call SetEqUniFromUtf8
    call UpdateEquationDialogPreview
    mov dword [bUpdatingEq], 0
    xor eax, eax
    jmp .eq_wnd_ret

.eq_pre_pyth:
    mov dword [bUpdatingEq], 1
    mov rcx, [hEqEditLatex]
    lea rdx, [eq_val_pyth_lat]
    call [SetWindowTextA]
    lea rcx, [eq_val_pyth_uni]
    call SetEqUniFromUtf8
    call UpdateEquationDialogPreview
    mov dword [bUpdatingEq], 0
    xor eax, eax
    jmp .eq_wnd_ret

.eq_pre_energy:
    mov dword [bUpdatingEq], 1
    mov rcx, [hEqEditLatex]
    lea rdx, [eq_val_energy_lat]
    call [SetWindowTextA]
    lea rcx, [eq_val_energy_uni]
    call SetEqUniFromUtf8
    call UpdateEquationDialogPreview
    mov dword [bUpdatingEq], 0
    xor eax, eax
    jmp .eq_wnd_ret

.eq_pre_integ:
    mov dword [bUpdatingEq], 1
    mov rcx, [hEqEditLatex]
    lea rdx, [eq_val_integ_lat]
    call [SetWindowTextA]
    lea rcx, [eq_val_integ_uni]
    call SetEqUniFromUtf8
    call UpdateEquationDialogPreview
    mov dword [bUpdatingEq], 0
    xor eax, eax
    jmp .eq_wnd_ret

.eq_pre_sum:
    mov dword [bUpdatingEq], 1
    mov rcx, [hEqEditLatex]
    lea rdx, [eq_val_sum_lat]
    call [SetWindowTextA]
    lea rcx, [eq_val_sum_uni]
    call SetEqUniFromUtf8
    call UpdateEquationDialogPreview
    mov dword [bUpdatingEq], 0
    xor eax, eax
    jmp .eq_wnd_ret

.eq_pre_frac:
    mov dword [bUpdatingEq], 1
    mov rcx, [hEqEditLatex]
    lea rdx, [eq_val_frac_lat]
    call [SetWindowTextA]
    lea rcx, [eq_val_frac_uni]
    call SetEqUniFromUtf8
    call UpdateEquationDialogPreview
    mov dword [bUpdatingEq], 0
    xor eax, eax
    jmp .eq_wnd_ret

.eq_pre_rad:
    mov dword [bUpdatingEq], 1
    mov rcx, [hEqEditLatex]
    lea rdx, [eq_val_rad_lat]
    call [SetWindowTextA]
    lea rcx, [eq_val_rad_uni]
    call SetEqUniFromUtf8
    call UpdateEquationDialogPreview
    mov dword [bUpdatingEq], 0
    xor eax, eax
    jmp .eq_wnd_ret

; Token insertion helper
.eq_insert_token:
    mov r9, rdx             ; token string into r9
    mov rcx, [hEqEditLatex]
    mov edx, EM_REPLACESEL
    mov r8d, 1              ; bCanUndo = TRUE
    call [SendMessageA]

    mov rcx, [hEqEditLatex]
    call [SetFocus]

    mov dword [bUpdatingEq], 1
    call UpdateEquationDialogFromLatex
    mov dword [bUpdatingEq], 0
    xor eax, eax
    jmp .eq_wnd_ret

.eq_tok_frac:
    lea rdx, [tok_str_frac]
    jmp .eq_insert_token
.eq_tok_pow:
    lea rdx, [tok_str_pow]
    jmp .eq_insert_token
.eq_tok_sub:
    lea rdx, [tok_str_sub]
    jmp .eq_insert_token
.eq_tok_sqrt:
    lea rdx, [tok_str_sqrt]
    jmp .eq_insert_token
.eq_tok_int:
    lea rdx, [tok_str_int]
    jmp .eq_insert_token
.eq_tok_sum:
    lea rdx, [tok_str_sum]
    jmp .eq_insert_token
.eq_tok_paren:
    lea rdx, [tok_str_paren]
    jmp .eq_insert_token
.eq_tok_lim:
    lea rdx, [tok_str_lim]
    jmp .eq_insert_token

.eq_sym_pi:
    lea rdx, [tok_sym_pi]
    jmp .eq_insert_token
.eq_sym_pm:
    lea rdx, [tok_sym_pm]
    jmp .eq_insert_token
.eq_sym_sqrt:
    lea rdx, [tok_sym_sqrt]
    jmp .eq_insert_token
.eq_sym_inf:
    lea rdx, [tok_sym_inf]
    jmp .eq_insert_token
.eq_sym_int:
    lea rdx, [tok_sym_int]
    jmp .eq_insert_token
.eq_sym_sum:
    lea rdx, [tok_sym_sum]
    jmp .eq_insert_token
.eq_sym_le:
    lea rdx, [tok_sym_le]
    jmp .eq_insert_token
.eq_sym_ge:
    lea rdx, [tok_sym_ge]
    jmp .eq_insert_token
.eq_sym_ne:
    lea rdx, [tok_sym_ne]
    jmp .eq_insert_token
.eq_sym_approx:
    lea rdx, [tok_sym_approx]
    jmp .eq_insert_token
.eq_sym_times:
    lea rdx, [tok_sym_times]
    jmp .eq_insert_token
.eq_sym_div:
    lea rdx, [tok_sym_div]
    jmp .eq_insert_token
.eq_sym_alpha:
    lea rdx, [tok_sym_alpha]
    jmp .eq_insert_token
.eq_sym_beta:
    lea rdx, [tok_sym_beta]
    jmp .eq_insert_token
.eq_sym_theta:
    lea rdx, [tok_sym_theta]
    jmp .eq_insert_token
.eq_sym_lambda:
    lea rdx, [tok_sym_lambda]
    jmp .eq_insert_token

.eq_wnd_ret:
    mov rbx, [rbp-08h]
    mov r12, [rbp-10h]
    mov r13, [rbp-18h]
    mov r14, [rbp-20h]
    mov r15, [rbp-28h]
    mov rsi, [rbp-30h]
    mov rdi, [rbp-38h]
    leave
    ret


; =============================================================================
; ShowEquationDialog
; Interactive Microsoft Word 365 Equation & LaTeX Editor (Win64 Native).
; Matches Python EquationEditorDialog layout, Russian UI, 16 structures,
; 5 symbol category tabs, preset combobox, and rounded Cambria Math preview.
; =============================================================================
ShowEquationDialog:
    push rbp
    mov rbp, rsp
    sub rsp, 90h
    mov [rbp-08h], rbx
    mov [rbp-10h], r12
    mov [rbp-18h], r13
    mov [rbp-20h], r14
    mov [rbp-28h], r15
    mov [rbp-30h], rsi
    mov [rbp-38h], rdi

    ; 1. Register window class if not already registered
    cmp dword [eqClassRegistered], 0
    jne .class_ready

    lea rdi, [wcexEq]
    xor eax, eax
    mov ecx, 80
    rep stosb

    mov dword [wcexEq], 80          ; cbSize
    mov dword [wcexEq+4], 3         ; CS_HREDRAW | CS_VREDRAW
    lea rax, [EquationDialogWndProc]
    mov qword [wcexEq+8], rax       ; lpfnWndProc
    mov rax, [hInst]
    mov qword [wcexEq+24], rax      ; hInstance
    mov rax, [hAppIcon]
    mov qword [wcexEq+32], rax      ; hIcon
    xor ecx, ecx
    mov edx, 32512                  ; IDC_ARROW
    call [LoadCursorA]
    mov qword [wcexEq+40], rax      ; hCursor
    mov rax, [hBrWhite]
    mov qword [wcexEq+48], rax      ; Pure white background brush
    lea rax, [szEqClass]
    mov qword [wcexEq+64], rax      ; lpszClassName
    mov rax, [hAppIconSm]
    mov qword [wcexEq+72], rax      ; hIconSm

    lea rcx, [wcexEq]
    call [RegisterClassExA]
    mov dword [eqClassRegistered], 1

.class_ready:
    ; 2. Center dialog relative to main window (740 x 535)
    sub rsp, 20h
    mov rcx, [hWnd]
    lea rdx, [rsp]
    call [GetWindowRect]

    mov eax, [rsp+8]        ; right
    sub eax, [rsp]          ; left
    sub eax, 740
    sar eax, 1
    add eax, [rsp]          ; screen x
    cmp eax, 20
    jge @f
    mov eax, 20
@@:
    mov r12d, eax           ; r12d = posX

    mov eax, [rsp+12]       ; bottom
    sub eax, [rsp+4]        ; top
    sub eax, 535
    sar eax, 1
    add eax, [rsp+4]        ; screen y
    cmp eax, 20
    jge @f
    mov eax, 20
@@:
    mov r13d, eax           ; r13d = posY
    add rsp, 20h

    ; 3. Create preview & UnicodeMath fonts if not exists
    cmp qword [hEqFontPreview], 0
    jne @f
    sub rsp, 70h
    mov ecx, -22            ; 22px Cambria Math preview font
    xor edx, edx
    xor r8d, r8d
    xor r9d, r9d
    mov dword [rsp+20h], 400        ; FW_NORMAL (crisp math serif)
    mov dword [rsp+28h], 0
    mov dword [rsp+30h], 0
    mov dword [rsp+38h], 0
    mov dword [rsp+40h], 1          ; DEFAULT_CHARSET
    mov dword [rsp+48h], 0
    mov dword [rsp+50h], 0
    mov dword [rsp+58h], 5          ; CLEARTYPE_QUALITY
    mov dword [rsp+60h], 0
    lea rax, [font_cambria_math]
    mov [rsp+68h], rax
    call [CreateFontA]
    add rsp, 70h
    mov [hEqFontPreview], rax
@@:
    cmp qword [hEqFontUni], 0
    jne @f
    sub rsp, 70h
    mov ecx, -16            ; 16px Cambria Math input font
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
    mov dword [rsp+58h], 5
    mov dword [rsp+60h], 0
    lea rax, [font_cambria_math]
    mov [rsp+68h], rax
    call [CreateFontA]
    add rsp, 70h
    mov [hEqFontUni], rax
@@:

    ; 4. Disable main window for modal operation
    mov rcx, [hWnd]
    xor edx, edx
    call [EnableWindow]

    ; 5. Create dialog window (740 x 535)
    sub rsp, 60h
    xor ecx, ecx
    lea rdx, [szEqClass]
    lea r8, [szEqTitle]
    mov r9d, 90C80000h              ; WS_POPUP | WS_CAPTION | WS_SYSMENU | WS_VISIBLE
    movsxd rax, r12d
    mov [rsp+20h], rax              ; x
    movsxd rax, r13d
    mov [rsp+28h], rax              ; y
    mov qword [rsp+30h], 740        ; width
    mov qword [rsp+38h], 535        ; height
    mov rax, [hWnd]
    mov [rsp+40h], rax              ; hWndParent
    mov qword [rsp+48h], 0          ; hMenu
    mov rax, [hInst]
    mov [rsp+50h], rax              ; hInstance
    mov qword [rsp+58h], 0          ; lpParam
    call [CreateWindowExA]
    add rsp, 60h
    mov [hWndEqDlg], rax

    ; Set Unicode window title
    mov rcx, [hWndEqDlg]
    lea rdx, [szEqTitle]
    call SetWindowTextUtf8

    ; Set window icons
    mov rcx, [hWndEqDlg]
    mov edx, WM_SETICON
    mov r8d, 1
    mov r9, [hAppIcon]
    call [SendMessageA]

    mov rcx, [hWndEqDlg]
    mov edx, WM_SETICON
    xor r8d, r8d
    mov r9, [hAppIconSm]
    call [SendMessageA]

    ; 6. Top Header Row: Left "π Редактор формул Word" + Right "Встроенные формулы Word:" + Combobox
    lea rcx, [wszStaticClass]
    lea rdx, [lbl_eq_header]
    mov r8d, 50000080h              ; WS_CHILD | WS_VISIBLE | SS_NOPREFIX
    mov r9d, 14                     ; x
    mov qword [rsp+20h], 13         ; y
    mov qword [rsp+28h], 280        ; w
    mov qword [rsp+30h], 24         ; h
    mov rax, [hWndEqDlg]
    mov [rsp+38h], rax
    mov qword [rsp+40h], 3000
    mov rax, [hFontStyleH2]
    mov [rsp+48h], rax
    call CreateCtrlUtf8
    mov [hEqHeader], rax
    mov rcx, rax
    xor edx, edx
    mov r8d, 1
    call [InvalidateRect]

    lea rcx, [wszStaticClass]
    lea rdx, [lbl_eq_presets]
    mov r8d, 50000080h
    mov r9d, 355                    ; x
    mov qword [rsp+20h], 16         ; y
    mov qword [rsp+28h], 165        ; w
    mov qword [rsp+30h], 20         ; h
    mov rax, [hWndEqDlg]
    mov [rsp+38h], rax
    mov qword [rsp+40h], 3001
    mov rax, [hFontUI]
    mov [rsp+48h], rax
    call CreateCtrlUtf8

    lea rcx, [wszComboClass]
    xor rdx, rdx
    mov r8d, 50200003h              ; WS_CHILD | WS_VISIBLE | WS_VSCROLL | CBS_DROPDOWNLIST
    mov r9d, 522                    ; x
    mov qword [rsp+20h], 12         ; y
    mov qword [rsp+28h], 190        ; w
    mov qword [rsp+30h], 220        ; h (dropdown height)
    mov rax, [hWndEqDlg]
    mov [rsp+38h], rax
    mov qword [rsp+40h], ID_EQ_CB_PRESET
    mov rax, [hFontUI]
    mov [rsp+48h], rax
    call CreateCtrlUtf8
    mov [hEqCbPreset], rax

    ; Populate Preset Combobox with 9 built-in Word formulas
    lea rbx, [eq_preset_combo_table]
.add_pre_combo_loop:
    mov rdx, [rbx]
    test rdx, rdx
    jz .pre_combo_done
    mov rcx, [hEqCbPreset]
    call ComboAddUtf8
    add rbx, 24
    jmp .add_pre_combo_loop
.pre_combo_done:
    mov rcx, [hEqCbPreset]
    mov edx, CB_SETCURSEL
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]

    ; 7. Section 1: Math Structures GroupBox + 16 buttons in 2 rows of 8
    lea rcx, [wszButtonClass]
    lea rdx, [lbl_eq_structures]
    mov r8d, 50000007h              ; WS_CHILD | WS_VISIBLE | BS_GROUPBOX
    mov r9d, 12                     ; x
    mov qword [rsp+20h], 42         ; y
    mov qword [rsp+28h], 700        ; w
    mov qword [rsp+30h], 86         ; h
    mov rax, [hWndEqDlg]
    mov [rsp+38h], rax
    mov qword [rsp+40h], 3002
    mov rax, [hFontBold]
    mov [rsp+48h], rax
    call CreateCtrlUtf8

    lea rbx, [eq_struct16_table]
    xor r14d, r14d                  ; index 0..15
.create_struct16_loop:
    cmp r14d, 16
    jge .struct16_done

    ; Compute x and y: col = r14d & 7, row = r14d >> 3
    mov eax, r14d
    and eax, 7
    imul eax, 85                    ; w=82 + gap=3
    add eax, 22                     ; x0 = 22
    mov r9d, eax                    ; x

    mov eax, r14d
    shr eax, 3
    imul eax, 29                    ; h=26 + gap=3
    add eax, 63                     ; y0 = 63
    mov [rsp+20h], rax              ; y

    lea rcx, [wszButtonClass]
    mov rdx, [rbx]                  ; pszLabel
    mov r8d, 50000000h              ; WS_CHILD | WS_VISIBLE
    mov qword [rsp+28h], 82         ; w
    mov qword [rsp+30h], 26         ; h
    mov rax, [hWndEqDlg]
    mov [rsp+38h], rax
    mov eax, r14d
    add eax, ID_EQ_STR_BASE
    mov [rsp+40h], rax              ; ID
    mov rax, [hFontUI]
    mov [rsp+48h], rax
    call CreateCtrlUtf8

    add rbx, 16
    inc r14d
    jmp .create_struct16_loop
.struct16_done:

    ; 8. Section 2: Categorized Math Symbols GroupBox (5 Tabs + 15 Symbol Button Slots)
    lea rcx, [wszButtonClass]
    lea rdx, [lbl_eq_symbols]
    mov r8d, 50000007h              ; WS_CHILD | WS_VISIBLE | BS_GROUPBOX
    mov r9d, 12                     ; x
    mov qword [rsp+20h], 132        ; y
    mov qword [rsp+28h], 700        ; w
    mov qword [rsp+30h], 90         ; h
    mov rax, [hWndEqDlg]
    mov [rsp+38h], rax
    mov qword [rsp+40h], 3003
    mov rax, [hFontBold]
    mov [rsp+48h], rax
    call CreateCtrlUtf8

    ; Create SysTabControl32 (x=20, y=151, w=684, h=64)
    lea rcx, [wszTabClass]
    xor rdx, rdx
    mov r8d, 54000000h              ; WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS
    mov r9d, 20
    mov qword [rsp+20h], 151
    mov qword [rsp+28h], 684
    mov qword [rsp+30h], 64
    mov rax, [hWndEqDlg]
    mov [rsp+38h], rax
    mov qword [rsp+40h], ID_EQ_TAB_SYMBOLS
    mov rax, [hFontUI]
    mov [rsp+48h], rax
    call CreateCtrlUtf8
    mov [hEqSymTabs], rax

    ; Bring SysTabControl32 above GroupBox in Z-order (HWND_TOP = 0)
    mov rcx, rax
    xor edx, edx
    xor r8d, r8d
    xor r9d, r9d
    mov dword [rsp+20h], 0
    mov dword [rsp+28h], 0
    mov dword [rsp+30h], 0003h      ; SWP_NOSIZE | SWP_NOMOVE
    call [SetWindowPos]

    ; Add 5 Symbol Category Tabs
    mov rcx, [hEqSymTabs]
    xor edx, edx
    lea r8, [sym_tab_0]
    call TabAddUtf8

    mov rcx, [hEqSymTabs]
    mov edx, 1
    lea r8, [sym_tab_1]
    call TabAddUtf8

    mov rcx, [hEqSymTabs]
    mov edx, 2
    lea r8, [sym_tab_2]
    call TabAddUtf8

    mov rcx, [hEqSymTabs]
    mov edx, 3
    lea r8, [sym_tab_3]
    call TabAddUtf8

    mov rcx, [hEqSymTabs]
    mov edx, 4
    lea r8, [sym_tab_4]
    call TabAddUtf8

    ; Create 15 Symbol Button Slots on top of the Tab Control body (y=180, h=28)
    xor r14d, r14d
.create_sym_slots_loop:
    cmp r14d, 15
    jge .sym_slots_created

    mov eax, r14d
    imul eax, 44                    ; w=41 + gap=3
    add eax, 26                     ; x0 = 26
    mov r9d, eax

    lea rcx, [wszButtonClass]
    xor rdx, rdx
    mov r8d, 50000000h              ; WS_CHILD | WS_VISIBLE
    mov qword [rsp+20h], 180        ; y
    mov qword [rsp+28h], 41         ; w
    mov qword [rsp+30h], 28         ; h
    mov rax, [hWndEqDlg]
    mov [rsp+38h], rax
    mov eax, r14d
    add eax, ID_EQ_SYM_BASE
    mov [rsp+40h], rax              ; ID
    mov rax, [hFontSymbol]
    test rax, rax
    jnz @f
    mov rax, [hFontUI]
@@:
    mov [rsp+48h], rax
    call CreateCtrlUtf8

    lea rcx, [hEqSymBtns]
    mov [rcx + r14*8], rax

    ; Bring symbol button above SysTabControl32 in Z-order (HWND_TOP = 0)
    mov rcx, rax
    xor edx, edx
    xor r8d, r8d
    xor r9d, r9d
    mov dword [rsp+20h], 0
    mov dword [rsp+28h], 0
    mov dword [rsp+30h], 0003h      ; SWP_NOSIZE | SWP_NOMOVE
    call [SetWindowPos]

    inc r14d
    jmp .create_sym_slots_loop
.sym_slots_created:

    ; Populate Tab 0 ("Операторы") symbols initially
    xor ecx, ecx
    call UpdateEqSymbolTabButtons

    ; 9. Section 3: Formula Input GroupBox (LaTeX & UnicodeMath side-by-side labels and boxes)
    lea rcx, [wszButtonClass]
    lea rdx, [lbl_eq_input_grp]
    mov r8d, 50000007h              ; WS_CHILD | WS_VISIBLE | BS_GROUPBOX
    mov r9d, 12
    mov qword [rsp+20h], 226
    mov qword [rsp+28h], 700
    mov qword [rsp+30h], 116
    mov rax, [hWndEqDlg]
    mov [rsp+38h], rax
    mov qword [rsp+40h], 3004
    mov rax, [hFontBold]
    mov [rsp+48h], rax
    call CreateCtrlUtf8

    ; "LaTeX:" bold label on left
    lea rcx, [wszStaticClass]
    lea rdx, [lbl_eq_latex]
    mov r8d, 50000080h
    mov r9d, 24
    mov qword [rsp+20h], 254
    mov qword [rsp+28h], 98
    mov qword [rsp+30h], 20
    mov rax, [hWndEqDlg]
    mov [rsp+38h], rax
    mov qword [rsp+40h], 3005
    mov rax, [hFontBold]
    mov [rsp+48h], rax
    call CreateCtrlUtf8

    ; LaTeX Edit Box (x=126, y=250, w=576, h=25) with modern WS_EX_CLIENTEDGE
    mov ecx, 00000200h              ; WS_EX_CLIENTEDGE
    lea rdx, [wszEditClass]
    xor r8, r8
    mov r9d, 50000080h              ; WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL
    mov dword [rsp+20h], 126
    mov dword [rsp+28h], 250
    mov dword [rsp+30h], 576
    mov dword [rsp+38h], 25
    mov rax, [hWndEqDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], ID_EQ_EDIT_LATEX
    call CreateCtrlExUtf8
    mov [hEqEditLatex], rax
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    ; "UnicodeMath:" bold label on left
    lea rcx, [wszStaticClass]
    lea rdx, [lbl_eq_uni]
    mov r8d, 50000080h
    mov r9d, 24
    mov qword [rsp+20h], 294
    mov qword [rsp+28h], 98
    mov qword [rsp+30h], 20
    mov rax, [hWndEqDlg]
    mov [rsp+38h], rax
    mov qword [rsp+40h], 3006
    mov rax, [hFontBold]
    mov [rsp+48h], rax
    call CreateCtrlUtf8

    ; UnicodeMath Edit Box (x=126, y=282, w=576, h=50) with modern WS_EX_CLIENTEDGE & Segoe UI Symbol
    mov ecx, 00000200h              ; WS_EX_CLIENTEDGE
    lea rdx, [wszEditClass]
    xor r8, r8
    mov r9d, 50000044h              ; WS_CHILD | WS_VISIBLE | ES_MULTILINE | ES_AUTOVSCROLL
    mov dword [rsp+20h], 126
    mov dword [rsp+28h], 282
    mov dword [rsp+30h], 576
    mov dword [rsp+38h], 50
    mov rax, [hWndEqDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], ID_EQ_EDIT_UNI
    call CreateCtrlExUtf8
    mov [hEqEditUni], rax
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontSymbol]
    mov r9d, 1
    call [SendMessageA]

    ; 10. Section 4: Live Visual Math Preview GroupBox
    lea rcx, [wszButtonClass]
    lea rdx, [lbl_eq_preview]
    mov r8d, 50000007h              ; WS_CHILD | WS_VISIBLE | BS_GROUPBOX
    mov r9d, 12
    mov qword [rsp+20h], 346
    mov qword [rsp+28h], 700
    mov qword [rsp+30h], 96
    mov rax, [hWndEqDlg]
    mov [rsp+38h], rax
    mov qword [rsp+40h], 3007
    mov rax, [hFontBold]
    mov [rsp+48h], rax
    call CreateCtrlUtf8

    ; Preview Static Box inside centered rounded card (x=202, y=376, w=336, h=52)
    lea rcx, [wszStaticClass]
    xor rdx, rdx
    mov r8d, 50000281h              ; WS_CHILD | WS_VISIBLE | SS_CENTER | SS_CENTERIMAGE | SS_NOPREFIX
    mov r9d, 202
    mov qword [rsp+20h], 376
    mov qword [rsp+28h], 336
    mov qword [rsp+30h], 52
    mov rax, [hWndEqDlg]
    mov [rsp+38h], rax
    mov qword [rsp+40h], ID_EQ_PREVIEW
    mov rax, [hEqFontPreview]
    mov [rsp+48h], rax
    call CreateCtrlUtf8
    mov [hEqPreview], rax

    ; 11. Section 5: Bottom Options & Action Buttons (y=452)
    ; Display Equation Checkbox on left
    lea rcx, [wszButtonClass]
    lea rdx, [lbl_eq_chk_disp]
    mov r8d, 50000003h              ; WS_CHILD | WS_VISIBLE | BS_AUTOCHECKBOX
    mov r9d, 16
    mov qword [rsp+20h], 456
    mov qword [rsp+28h], 330
    mov qword [rsp+30h], 24
    mov rax, [hWndEqDlg]
    mov [rsp+38h], rax
    mov qword [rsp+40h], ID_EQ_CHK_DISPLAY
    mov rax, [hFontUI]
    mov [rsp+48h], rax
    call CreateCtrlUtf8
    mov [hEqChkDisplay], rax

    mov rcx, [hEqChkDisplay]
    mov edx, BM_SETCHECK
    mov r8d, 1                      ; Checked by default
    xor r9d, r9d
    call [SendMessageA]

    ; "Копировать LaTeX" Button (x=370, y=452, w=126, h=30)
    lea rcx, [wszButtonClass]
    lea rdx, [btn_eq_copy_txt]
    mov r8d, 50000000h
    mov r9d, 370
    mov qword [rsp+20h], 452
    mov qword [rsp+28h], 126
    mov qword [rsp+30h], 30
    mov rax, [hWndEqDlg]
    mov [rsp+38h], rax
    mov qword [rsp+40h], ID_EQ_BTN_COPY
    mov rax, [hFontUI]
    mov [rsp+48h], rax
    call CreateCtrlUtf8

    ; "Вставить в документ" Button (x=502, y=452, w=136, h=30)
    lea rcx, [wszButtonClass]
    lea rdx, [btn_eq_insert_txt]
    mov r8d, 50000001h              ; WS_CHILD | WS_VISIBLE | BS_DEFPUSHBUTTON
    mov r9d, 502
    mov qword [rsp+20h], 452
    mov qword [rsp+28h], 136
    mov qword [rsp+30h], 30
    mov rax, [hWndEqDlg]
    mov [rsp+38h], rax
    mov qword [rsp+40h], ID_EQ_BTN_INSERT
    mov rax, [hFontUI]
    mov [rsp+48h], rax
    call CreateCtrlUtf8

    ; "Отмена" Button (x=644, y=452, w=66, h=30)
    lea rcx, [wszButtonClass]
    lea rdx, [btn_eq_cancel_txt]
    mov r8d, 50000000h
    mov r9d, 644
    mov qword [rsp+20h], 452
    mov qword [rsp+28h], 66
    mov qword [rsp+30h], 30
    mov rax, [hWndEqDlg]
    mov [rsp+38h], rax
    mov qword [rsp+40h], ID_EQ_BTN_CANCEL
    mov rax, [hFontUI]
    mov [rsp+48h], rax
    call CreateCtrlUtf8

    ; 12. Populate equation (either from extraction or default Quadratic)
    mov dword [bUpdatingEq], 1

    cmp byte [szEqExtractLatex], 0
    jne .use_extracted_eq

    mov rcx, [hEqEditLatex]
    lea rdx, [eq_val_quad_lat]
    call [SetWindowTextA]

    lea rcx, [eq_val_quad_uni]
    call SetEqUniFromUtf8
    jmp .eq_init_done

.use_extracted_eq:
    mov rcx, [hEqEditLatex]
    lea rdx, [szEqExtractLatex]
    call [SetWindowTextA]

    cmp byte [szEqExtractUni], 0
    jne .has_extracted_uni
    lea rcx, [szEqExtractLatex]
    lea rdx, [szEqExtractUni]
    mov r8d, 1024
    call ConvertLatexToUnicodeMath
.has_extracted_uni:
    lea rcx, [szEqExtractUni]
    call SetEqUniFromUtf8

    mov byte [szEqExtractLatex], 0
    mov byte [szEqExtractUni], 0

.eq_init_done:
    mov dword [bUpdatingEq], 0
    call UpdateEquationDialogPreview

    mov rcx, [hEqEditLatex]
    call [SetFocus]

    ; 13. Run Modal Message Loop
.modal_loop:
    lea rcx, [msgbuf]
    xor edx, edx
    xor r8d, r8d
    xor r9d, r9d
    call [GetMessageA]
    test eax, eax
    jle .modal_end

    lea rcx, [msgbuf]
    call [TranslateMessage]
    lea rcx, [msgbuf]
    call [DispatchMessageA]

    cmp qword [hWndEqDlg], 0
    jne .modal_loop

.modal_end:
    ; 14. Re-enable main window
    mov rcx, [hWnd]
    mov edx, 1
    call [EnableWindow]

    mov rcx, [hWnd]
    call [SetForegroundWindow]

    mov rcx, [hEditor]
    call [SetFocus]

    mov rbx, [rbp-08h]
    mov r12, [rbp-10h]
    mov r13, [rbp-18h]
    mov r14, [rbp-20h]
    mov r15, [rbp-28h]
    mov rsi, [rbp-30h]
    mov rdi, [rbp-38h]
    leave
    ret


; =============================================================================
; UpdateTableDialogSummary
; Formats '%d x %d Таблица' in hTblLblSummary (UTF-8 -> Wide)
; =============================================================================
UpdateTableDialogSummary:
    push rbp
    mov rbp, rsp
    sub rsp, 30h

    mov rcx, [hTblLblSummary]
    test rcx, rcx
    jz .utds_done

    lea rcx, [szTblSummaryBuf]
    lea rdx, [fmt_tbl_grid_info]
    mov r8d, [tbl_cur_cols]
    mov r9d, [tbl_cur_rows]
    call [sprintf]

    mov rcx, [hTblLblSummary]
    lea rdx, [szTblSummaryBuf]
    call SetWindowTextUtf8

.utds_done:
    leave
    ret


; =============================================================================
; GetCellBorderString
; Returns pointer to border RTF snippet in R8 according to tbl_cur_border
; and tbl_cur_gridlines
; =============================================================================
GetCellBorderString:
    mov eax, [tbl_cur_border]
    cmp eax, 1
    je .gcb_none
    cmp eax, 2
    je .gcb_outline
    cmp eax, 3
    je .gcb_horiz
    cmp eax, 4
    je .gcb_top_bottom
    cmp eax, 5
    je .gcb_double
    cmp eax, 6
    je .gcb_dotted
    cmp eax, 7
    je .gcb_dashed
    cmp eax, 8
    je .gcb_thick
    cmp eax, 9
    je .gcb_wavy
    lea r8, [rtf_bdr_vis]
    ret
.gcb_none:
    cmp dword [tbl_cur_gridlines], 0
    je .gcb_truly_none
    lea r8, [rtf_bdr_grid]
    ret
.gcb_truly_none:
    lea r8, [rtf_bdr_none]
    ret
.gcb_outline:
    lea r8, [rtf_bdr_vis]
    ret
.gcb_horiz:
    lea r8, [rtf_bdr_horiz]
    ret
.gcb_top_bottom:
    lea r8, [rtf_bdr_top_bottom]
    ret
.gcb_double:
    lea r8, [rtf_bdr_double]
    ret
.gcb_dotted:
    lea r8, [rtf_bdr_dotted]
    ret
.gcb_dashed:
    lea r8, [rtf_bdr_dashed]
    ret
.gcb_thick:
    lea r8, [rtf_bdr_thick]
    ret
.gcb_wavy:
    lea r8, [rtf_bdr_wavy]
    ret



; =============================================================================
; BuildCustomRtfTable
; Generates complete RTF table markup according to user parameters.
; =============================================================================
BuildCustomRtfTable:
    push rbp
    mov rbp, rsp
    sub rsp, 80h
    mov [rbp-08h], rbx
    mov [rbp-10h], r12
    mov [rbp-18h], r13
    mov [rbp-20h], r14
    mov [rbp-28h], r15
    mov [rbp-30h], rsi
    mov [rbp-38h], rdi

    lea rbx, [szTableGenBuf]

    ; 1. Copy Header Palette
    mov eax, [tbl_cur_style]
    cmp eax, 1
    je .b_hdr_gray
    cmp eax, 2
    je .b_hdr_green
    cmp eax, 3
    je .b_hdr_slate
    lea rsi, [rtf_tbl_hdr_blue]
    jmp .b_copy_hdr
.b_hdr_gray:
    lea rsi, [rtf_tbl_hdr_gray]
    jmp .b_copy_hdr
.b_hdr_green:
    lea rsi, [rtf_tbl_hdr_green]
    jmp .b_copy_hdr
.b_hdr_slate:
    lea rsi, [rtf_tbl_hdr_slate]

.b_copy_hdr:
    mov rdi, rbx
.b_hdr_loop:
    lodsb
    stosb
    test al, al
    jnz .b_hdr_loop
    dec rdi
    mov rbx, rdi

    ; 2. Calculate column width: col_w = 9600 / max(1, cols)
    mov eax, [tbl_cur_cols]
    cmp eax, 1
    jge @f
    mov eax, 1
@@:
    cmp eax, 10
    jle @f
    mov eax, 10
@@:
    mov [tbl_cur_cols], eax
    mov ecx, eax
    mov eax, 9600
    xor edx, edx
    div ecx
    mov r14d, eax           ; r14d = col_w

    ; 3. Loop rows
    xor r12d, r12d          ; r12d = current row index (0..rows-1)

.b_row_loop:
    cmp r12d, [tbl_cur_rows]
    jge .b_tbl_done

    lea rdx, [rtf_row_start]
    mov rcx, rbx
    call [sprintf]
    add rbx, rax

    ; Check if Merged Header (layout == 1 or layout == 4, and row == 0)
    cmp r12d, 0
    jne .b_std_row_defs
    cmp dword [tbl_cur_layout], 1
    je .b_merged_hdr_row
    cmp dword [tbl_cur_layout], 4
    je .b_merged_hdr_row
    jmp .b_std_row_defs

.b_merged_hdr_row:
    ; Merged Header Row Definition
    call GetCellBorderString
    lea rdx, [rtf_cell_def_merged]
    mov rcx, rbx
    call [sprintf]
    add rbx, rax

    lea rdx, [rtf_cell_merged_hdr]
    mov rcx, rbx
    call [sprintf]
    add rbx, rax

    inc r12d
    jmp .b_row_loop

.b_std_row_defs:
    ; Cell definitions: for c = 0 .. cols - 1
    xor r13d, r13d
.b_cdef_loop:
    cmp r13d, [tbl_cur_cols]
    jge .b_cdef_done

    cmp dword [tbl_cur_layout], 2
    jne .b_std_x
    cmp r13d, 0
    jne .b_asym_sub
    mov r15d, 3840
    jmp .b_got_x

.b_asym_sub:
    mov eax, [tbl_cur_cols]
    dec eax
    cmp eax, 1
    jge @f
    mov eax, 1
@@:
    mov ecx, eax
    mov eax, 5760
    xor edx, edx
    div ecx
    imul eax, r13d
    add eax, 3840
    mov r15d, eax
    jmp .b_got_x

.b_std_x:
    mov eax, r13d
    inc eax
    imul eax, r14d
    mov r15d, eax

.b_got_x:
    lea r9, [rtf_pat_white]
    cmp r12d, 0
    jne @f
    cmp dword [tbl_cur_header], 1
    jne @f
    lea r9, [rtf_pat_hdr]
    jmp .b_got_pat
@@:
    test r12d, 1
    jz .b_got_pat
    lea r9, [rtf_pat_tint]

.b_got_pat:
    call GetCellBorderString
    cmp r13d, 0
    jne .b_fmt_std_def
    cmp dword [tbl_cur_layout], 3
    je .b_chk_vdef
    cmp dword [tbl_cur_layout], 4
    jne .b_fmt_std_def
    cmp r12d, 1
    jl .b_fmt_std_def

.b_chk_vdef:
    mov r10d, 0
    cmp dword [tbl_cur_layout], 4
    jne @f
    mov r10d, 1
@@:
    cmp r12d, r10d
    je .b_use_vmgf
    jg .b_use_vmrg
    jmp .b_fmt_std_def

.b_use_vmgf:
    lea rdx, [rtf_cell_def_vmgf]
    mov rcx, rbx
    mov r8, rax
    mov r9d, r15d
    call [sprintf]
    add rbx, rax
    inc r13d
    jmp .b_cdef_loop

.b_use_vmrg:
    lea rdx, [rtf_cell_def_vmrg]
    mov rcx, rbx
    mov r8, rax
    mov r9d, r15d
    call [sprintf]
    add rbx, rax
    inc r13d
    jmp .b_cdef_loop

.b_fmt_std_def:
    lea rdx, [rtf_cell_def_fmt]
    mov rcx, rbx
    mov [rsp+20h], r15d
    call [sprintf]
    add rbx, rax

    inc r13d
    jmp .b_cdef_loop

.b_cdef_done:
    ; Cell contents: for c = 0 .. cols - 1
    xor r13d, r13d
.b_ctxt_loop:
    cmp r13d, [tbl_cur_cols]
    jge .b_ctxt_done

    cmp r12d, 0
    jne .b_body_txt
    cmp dword [tbl_cur_header], 1
    jne .b_body_txt

    ; Header cell text
    cmp dword [tbl_cur_layout], 2
    jne .b_std_htxt
    cmp r13d, 0
    jne .b_std_htxt
    lea rdx, [rtf_cell_asym_hdr0]
    mov rcx, rbx
    call [sprintf]
    add rbx, rax
    jmp .b_next_c

.b_std_htxt:
    lea rdx, [rtf_cell_hdr_txt]
    mov rcx, rbx
    mov r8d, r13d
    inc r8d
    call [sprintf]
    add rbx, rax
    jmp .b_next_c

.b_body_txt:
    cmp r13d, 0
    jne .b_chk_asym_body
    cmp dword [tbl_cur_layout], 3
    je .b_chk_vbody
    cmp dword [tbl_cur_layout], 4
    jne .b_chk_asym_body
    cmp r12d, 1
    jl .b_chk_asym_body

.b_chk_vbody:
    mov r10d, 0
    cmp dword [tbl_cur_layout], 4
    jne @f
    mov r10d, 1
@@:
    cmp r12d, r10d
    je .b_use_vmgf_txt
    jg .b_use_vmrg_txt
    jmp .b_chk_asym_body

.b_use_vmgf_txt:
    lea rdx, [rtf_cell_vmgf_txt]
    mov rcx, rbx
    call [sprintf]
    add rbx, rax
    jmp .b_next_c

.b_use_vmrg_txt:
    lea rdx, [rtf_cell_vmrg_txt]
    mov rcx, rbx
    call [sprintf]
    add rbx, rax
    jmp .b_next_c

.b_chk_asym_body:
    cmp dword [tbl_cur_layout], 2
    jne .b_std_btxt
    cmp r13d, 0
    jne .b_std_btxt
    lea rdx, [rtf_cell_asym_body0]
    mov rcx, rbx
    mov r8d, r12d
    call [sprintf]
    add rbx, rax
    jmp .b_next_c

.b_std_btxt:
    lea rdx, [rtf_cell_body_txt]
    mov rcx, rbx
    mov r8d, r12d
    inc r8d
    mov r9d, r13d
    inc r9d
    call [sprintf]
    add rbx, rax

.b_next_c:
    inc r13d
    jmp .b_ctxt_loop

.b_ctxt_done:
    lea rdx, [rtf_row_end]
    mov rcx, rbx
    call [sprintf]
    add rbx, rax

    inc r12d
    jmp .b_row_loop

.b_tbl_done:
    lea rdx, [rtf_tbl_end]
    mov rcx, rbx
    call [sprintf]

    mov rbx, [rbp-08h]
    mov r12, [rbp-10h]
    mov r13, [rbp-18h]
    mov r14, [rbp-20h]
    mov r15, [rbp-28h]
    mov rsi, [rbp-30h]
    mov rdi, [rbp-38h]
    leave
    ret


; =============================================================================
; TableDialogWndProc
; Window procedure for the modal Word 365 Table Parameters Dialog.
; Supports 10x8 interactive visual grid (WM_PAINT, WM_MOUSEMOVE, WM_LBUTTONDOWN)
; and right-hand parameter controls.
; =============================================================================
TableDialogWndProc:
    push rbp
    mov rbp, rsp
    sub rsp, 90h
    mov [rbp-08h], rbx
    mov [rbp-10h], r12
    mov [rbp-18h], r13
    mov [rbp-20h], r14
    mov [rbp-28h], r15
    mov [rbp-30h], rsi
    mov [rbp-38h], rdi

    mov r12, rcx            ; hWnd
    mov r13d, edx           ; uMsg
    mov r14, r8             ; wParam
    mov r15, r9             ; lParam

    cmp r13d, WM_COMMAND
    je .tbl_on_command
    cmp r13d, WM_PAINT
    je .tbl_on_paint
    cmp r13d, WM_MOUSEMOVE
    je .tbl_on_mousemove
    cmp r13d, WM_LBUTTONDOWN
    je .tbl_on_lbuttondown
    cmp r13d, WM_ERASEBKGND
    je .tbl_on_erasebkgnd
    cmp r13d, WM_CTLCOLORSTATIC
    je .tbl_on_ctlcolorstatic
    cmp r13d, WM_CTLCOLORBTN
    je .tbl_on_ctlcolorbtn
    cmp r13d, WM_CLOSE
    je .tbl_on_close
    cmp r13d, WM_DESTROY
    je .tbl_on_destroy

    mov rcx, r12
    mov edx, r13d
    mov r8, r14
    mov r9, r15
    call [DefWindowProcA]
    jmp .tbl_wnd_ret

.tbl_on_erasebkgnd:
    mov rcx, r12
    lea rdx, [rbp-50h]
    call [GetClientRect]
    mov rcx, r14
    lea rdx, [rbp-50h]
    mov r8, [hBrWhite]
    call [FillRect]
    mov eax, 1
    jmp .tbl_wnd_ret

.tbl_on_ctlcolorbtn:
    mov rcx, r14
    mov edx, 00FFFFFFh
    call [SetBkColor]
    mov rax, [hBrWhite]
    jmp .tbl_wnd_ret

.tbl_on_ctlcolorstatic:
    mov rcx, r14            ; hDC
    mov edx, 1              ; TRANSPARENT
    call [SetBkMode]
    mov rcx, r14
    mov edx, 00FFFFFFh
    call [SetBkColor]
    cmp r15, [hTblLblSummary]
    jne .tbl_ctl_normal
    mov rcx, r14
    mov edx, 00C78402h      ; #0284C7 Accent Blue
    call [SetTextColor]
    mov rax, [hBrWhite]
    jmp .tbl_wnd_ret

.tbl_ctl_normal:
    mov rcx, r14
    mov edx, 003B291Eh      ; #1E293B Dark Slate
    call [SetTextColor]
    mov rax, [hBrWhite]
    jmp .tbl_wnd_ret

.tbl_on_paint:
    mov rcx, r12
    lea rdx, [ps]
    call [BeginPaint]
    mov rbx, rax            ; hDC

    ; Draw outer border box around 10x8 visual grid (x=20..198, y=96..240)
    mov rcx, rbx
    mov rdx, [hPenBorder]
    call [SelectObject]
    mov rcx, rbx
    mov rdx, [hBrWhite]
    call [SelectObject]

    mov rcx, rbx
    mov edx, 20
    mov r8d, 96
    mov r9d, 198
    mov dword [rsp+20h], 240
    call [Rectangle]

    ; Loop rows 0..7 (rsi) and cols 0..9 (rdi)
    xor esi, esi
.tbl_paint_row:
    cmp esi, 8
    jge .tbl_paint_done
    xor edi, edi
.tbl_paint_col:
    cmp edi, 10
    jge .tbl_paint_next_row

    ; Select active blue or inactive light brush/pen
    cmp edi, [tbl_cur_cols]
    jge .tbl_cell_inactive
    cmp esi, [tbl_cur_rows]
    jge .tbl_cell_inactive

    mov rcx, rbx
    mov rdx, [hPenBorderPress]
    call [SelectObject]
    mov rcx, rbx
    mov rdx, [hBrAccentBlue]
    call [SelectObject]
    jmp .tbl_draw_cell

.tbl_cell_inactive:
    mov rcx, rbx
    mov rdx, [hPenBorder]
    call [SelectObject]
    mov rcx, rbx
    mov rdx, [hBrRulerBg]
    call [SelectObject]

.tbl_draw_cell:
    ; x = 24 + edi * 17, y = 100 + esi * 17, w = 15, h = 15
    mov eax, edi
    imul eax, 17
    add eax, 24
    mov edx, eax            ; left
    lea r9d, [rax+15]       ; right

    mov eax, esi
    imul eax, 17
    add eax, 100
    mov r8d, eax            ; top
    add eax, 15
    mov [rsp+20h], eax      ; bottom
    mov rcx, rbx
    call [Rectangle]

    inc edi
    jmp .tbl_paint_col

.tbl_paint_next_row:
    inc esi
    jmp .tbl_paint_row

.tbl_paint_done:
    mov rcx, r12
    lea rdx, [ps]
    call [EndPaint]
    xor eax, eax
    jmp .tbl_wnd_ret

.tbl_on_mousemove:
    movsx eax, r15w         ; mouse X
    mov rcx, r15
    shr rcx, 16
    movsx edx, cx           ; mouse Y

    cmp eax, 24
    jl .tbl_mm_done
    cmp eax, 194
    jge .tbl_mm_done
    cmp edx, 100
    jl .tbl_mm_done
    cmp edx, 236
    jge .tbl_mm_done

    ; col = (x - 24) / 17 + 1
    sub eax, 24
    mov esi, edx            ; save mouse Y
    xor edx, edx
    mov ecx, 17
    div ecx
    inc eax
    cmp eax, 1
    jge @f
    mov eax, 1
@@:
    cmp eax, 10
    jle @f
    mov eax, 10
@@:
    mov edi, eax            ; edi = new cols (1..10)

    ; row = (y - 100) / 17 + 1
    mov eax, esi
    sub eax, 100
    xor edx, edx
    mov ecx, 17
    div ecx
    inc eax
    cmp eax, 1
    jge @f
    mov eax, 1
@@:
    cmp eax, 8
    jle @f
    mov eax, 8
@@:
    mov esi, eax            ; esi = new rows (1..8)

    ; Did selection change?
    cmp edi, [tbl_cur_cols]
    jne .tbl_mm_changed
    cmp esi, [tbl_cur_rows]
    je .tbl_mm_done

.tbl_mm_changed:
    mov [tbl_cur_cols], edi
    mov [tbl_cur_rows], esi
    mov dword [bUpdatingTbl], 1

    lea rcx, [szTemp]
    lea rdx, [fmt_int_d]
    mov r8d, esi
    call [sprintf]
    mov rcx, [hTblEditRows]
    lea rdx, [szTemp]
    call [SetWindowTextA]

    lea rcx, [szTemp]
    lea rdx, [fmt_int_d]
    mov r8d, edi
    call [sprintf]
    mov rcx, [hTblEditCols]
    lea rdx, [szTemp]
    call [SetWindowTextA]

    mov dword [bUpdatingTbl], 0
    call UpdateTableDialogSummary

    mov rcx, r12
    lea rdx, [rcTblGrid]
    xor r8d, r8d
    call [InvalidateRect]

.tbl_mm_done:
    xor eax, eax
    jmp .tbl_wnd_ret

.tbl_on_lbuttondown:
    movsx eax, r15w         ; mouse X
    mov rcx, r15
    shr rcx, 16
    movsx edx, cx           ; mouse Y

    cmp eax, 24
    jl .tbl_lbtn_done
    cmp eax, 194
    jge .tbl_lbtn_done
    cmp edx, 100
    jl .tbl_lbtn_done
    cmp edx, 236
    jge .tbl_lbtn_done

    ; Click inside 10x8 visual grid immediately inserts table!
    jmp .tbl_cmd_insert

.tbl_lbtn_done:
    xor eax, eax
    jmp .tbl_wnd_ret

.tbl_on_close:
    mov rcx, r12
    call [DestroyWindow]
    xor eax, eax
    jmp .tbl_wnd_ret

.tbl_on_destroy:
    mov qword [hWndTblDlg], 0
    xor eax, eax
    jmp .tbl_wnd_ret

.tbl_on_command:
    mov eax, r14d
    movzx edx, r14w         ; Low word = Control ID
    shr eax, 16             ; High word = Notification code

    cmp edx, ID_TBL_BTN_INSERT
    je .tbl_cmd_insert
    cmp edx, 1              ; IDOK
    je .tbl_cmd_insert
    cmp edx, ID_TBL_BTN_CANCEL
    je .tbl_cmd_cancel
    cmp edx, 2              ; IDCANCEL
    je .tbl_cmd_cancel

    ; Edit box live change (from spin button or typing)
    cmp edx, ID_TBL_EDIT_ROWS
    je .tbl_edit_changed
    cmp edx, ID_TBL_EDIT_COLS
    je .tbl_edit_changed

    ; Increment / Decrement Rows
    cmp edx, ID_TBL_BTN_INC_R
    je .tbl_inc_rows
    cmp edx, ID_TBL_BTN_DEC_R
    je .tbl_dec_rows

    ; Increment / Decrement Cols
    cmp edx, ID_TBL_BTN_INC_C
    je .tbl_inc_cols
    cmp edx, ID_TBL_BTN_DEC_C
    je .tbl_dec_cols

    ; Combobox / Checkbox changed
    cmp edx, ID_TBL_CB_BORDERS
    je .tbl_cb_changed
    cmp edx, ID_TBL_CB_STYLE
    je .tbl_cb_changed
    cmp edx, ID_TBL_CB_LAYOUT
    je .tbl_cb_changed
    cmp edx, ID_TBL_CHK_HEADER
    je .tbl_cb_changed
    cmp edx, ID_TBL_CHK_GRID
    je .tbl_cb_changed

    xor eax, eax
    jmp .tbl_wnd_ret

.tbl_edit_changed:
    cmp eax, EN_CHANGE
    jne .tbl_cmd_done
    cmp dword [bUpdatingTbl], 0
    jne .tbl_cmd_done
    cmp qword [hTblEditRows], 0
    je .tbl_cmd_done
    cmp qword [hTblEditCols], 0
    je .tbl_cmd_done

    mov rcx, [hTblEditRows]
    lea rdx, [szTemp]
    mov r8d, 16
    call [GetWindowTextA]
    xor eax, eax
    lea rsi, [szTemp]
.ec_row_d:
    movzx ecx, byte [rsi]
    cmp cl, '0'
    jb .ec_row_done
    cmp cl, '9'
    ja .ec_row_done
    imul eax, 10
    sub ecx, '0'
    add eax, ecx
    inc rsi
    jmp .ec_row_d
.ec_row_done:
    cmp eax, 1
    jl .ec_skip_row
    cmp eax, 50
    jle @f
    mov eax, 50
@@:
    mov [tbl_cur_rows], eax
.ec_skip_row:

    mov rcx, [hTblEditCols]
    lea rdx, [szTemp]
    mov r8d, 16
    call [GetWindowTextA]
    xor eax, eax
    lea rsi, [szTemp]
.ec_col_d:
    movzx ecx, byte [rsi]
    cmp cl, '0'
    jb .ec_col_done
    cmp cl, '9'
    ja .ec_col_done
    imul eax, 10
    sub ecx, '0'
    add eax, ecx
    inc rsi
    jmp .ec_col_d
.ec_col_done:
    cmp eax, 1
    jl .ec_skip_col
    cmp eax, 12
    jle @f
    mov eax, 12
@@:
    mov [tbl_cur_cols], eax
.ec_skip_col:

    call UpdateTableDialogSummary
    mov rcx, r12
    lea rdx, [rcTblGrid]
    xor r8d, r8d
    call [InvalidateRect]
.tbl_cmd_done:
    xor eax, eax
    jmp .tbl_wnd_ret

.tbl_inc_rows:
    mov eax, [tbl_cur_rows]
    cmp eax, 50
    jge @f
    inc eax
    mov [tbl_cur_rows], eax
@@:
    lea rcx, [szTemp]
    lea rdx, [fmt_int_d]
    mov r8d, [tbl_cur_rows]
    call [sprintf]
    mov rcx, [hTblEditRows]
    lea rdx, [szTemp]
    call [SetWindowTextA]
    call UpdateTableDialogSummary
    mov rcx, r12
    lea rdx, [rcTblGrid]
    xor r8d, r8d
    call [InvalidateRect]
    xor eax, eax
    jmp .tbl_wnd_ret

.tbl_dec_rows:
    mov eax, [tbl_cur_rows]
    cmp eax, 1
    jle @f
    dec eax
    mov [tbl_cur_rows], eax
@@:
    lea rcx, [szTemp]
    lea rdx, [fmt_int_d]
    mov r8d, [tbl_cur_rows]
    call [sprintf]
    mov rcx, [hTblEditRows]
    lea rdx, [szTemp]
    call [SetWindowTextA]
    call UpdateTableDialogSummary
    mov rcx, r12
    lea rdx, [rcTblGrid]
    xor r8d, r8d
    call [InvalidateRect]
    xor eax, eax
    jmp .tbl_wnd_ret

.tbl_inc_cols:
    mov eax, [tbl_cur_cols]
    cmp eax, 12
    jge @f
    inc eax
    mov [tbl_cur_cols], eax
@@:
    lea rcx, [szTemp]
    lea rdx, [fmt_int_d]
    mov r8d, [tbl_cur_cols]
    call [sprintf]
    mov rcx, [hTblEditCols]
    lea rdx, [szTemp]
    call [SetWindowTextA]
    call UpdateTableDialogSummary
    mov rcx, r12
    lea rdx, [rcTblGrid]
    xor r8d, r8d
    call [InvalidateRect]
    xor eax, eax
    jmp .tbl_wnd_ret

.tbl_dec_cols:
    mov eax, [tbl_cur_cols]
    cmp eax, 1
    jle @f
    dec eax
    mov [tbl_cur_cols], eax
@@:
    lea rcx, [szTemp]
    lea rdx, [fmt_int_d]
    mov r8d, [tbl_cur_cols]
    call [sprintf]
    mov rcx, [hTblEditCols]
    lea rdx, [szTemp]
    call [SetWindowTextA]
    call UpdateTableDialogSummary
    mov rcx, r12
    lea rdx, [rcTblGrid]
    xor r8d, r8d
    call [InvalidateRect]
    xor eax, eax
    jmp .tbl_wnd_ret

.tbl_cb_changed:
    mov rcx, [hTblCbBorders]
    mov edx, CB_GETCURSEL
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]
    mov [tbl_cur_border], eax

    mov rcx, [hTblCbStyle]
    mov edx, CB_GETCURSEL
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]
    mov [tbl_cur_style], eax

    mov rcx, [hTblCbLayout]
    mov edx, CB_GETCURSEL
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]
    mov [tbl_cur_layout], eax

    mov rcx, [hTblChkHeader]
    mov edx, BM_GETCHECK
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]
    mov [tbl_cur_header], eax

    mov rcx, [hTblChkGrid]
    mov edx, BM_GETCHECK
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]
    mov [tbl_cur_gridlines], eax

    call UpdateTableDialogSummary
    xor eax, eax
    jmp .tbl_wnd_ret

.tbl_cmd_insert:
    ; Read edit values
    mov rcx, [hTblEditRows]
    lea rdx, [szTemp]
    mov r8d, 16
    call [GetWindowTextA]
    xor eax, eax
    lea rsi, [szTemp]
.p_row_d:
    movzx ecx, byte [rsi]
    cmp cl, '0'
    jb .p_row_done
    cmp cl, '9'
    ja .p_row_done
    imul eax, 10
    sub ecx, '0'
    add eax, ecx
    inc rsi
    jmp .p_row_d
.p_row_done:
    cmp eax, 1
    jge @f
    mov eax, 1
@@:
    cmp eax, 50
    jle @f
    mov eax, 50
@@:
    mov [tbl_cur_rows], eax

    mov rcx, [hTblEditCols]
    lea rdx, [szTemp]
    mov r8d, 16
    call [GetWindowTextA]
    xor eax, eax
    lea rsi, [szTemp]
.p_col_d:
    movzx ecx, byte [rsi]
    cmp cl, '0'
    jb .p_col_done
    cmp cl, '9'
    ja .p_col_done
    imul eax, 10
    sub ecx, '0'
    add eax, ecx
    inc rsi
    jmp .p_col_d
.p_col_done:
    cmp eax, 1
    jge @f
    mov eax, 1
@@:
    cmp eax, 12
    jle @f
    mov eax, 12
@@:
    mov [tbl_cur_cols], eax

    ; Read comboboxes and checkboxes
    mov rcx, [hTblCbBorders]
    mov edx, CB_GETCURSEL
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]
    mov [tbl_cur_border], eax

    mov rcx, [hTblCbStyle]
    mov edx, CB_GETCURSEL
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]
    mov [tbl_cur_style], eax

    mov rcx, [hTblCbLayout]
    mov edx, CB_GETCURSEL
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]
    mov [tbl_cur_layout], eax

    mov rcx, [hTblChkHeader]
    mov edx, BM_GETCHECK
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]
    mov [tbl_cur_header], eax

    mov rcx, [hTblChkGrid]
    mov edx, BM_GETCHECK
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]
    mov [tbl_cur_gridlines], eax

    ; Build and insert RTF table!
    call BuildCustomRtfTable
    lea rcx, [szTableGenBuf]
    call EditorInsertRtf

    ; Close dialog
    mov rcx, r12
    call [DestroyWindow]
    xor eax, eax
    jmp .tbl_wnd_ret

.tbl_cmd_cancel:
    mov rcx, r12
    call [DestroyWindow]
    xor eax, eax

.tbl_wnd_ret:
    mov rbx, [rbp-08h]
    mov r12, [rbp-10h]
    mov r13, [rbp-18h]
    mov r14, [rbp-20h]
    mov r15, [rbp-28h]
    mov rsi, [rbp-30h]
    mov rdi, [rbp-38h]
    leave
    ret



; =============================================================================
; ShowInsertTableDialog
; Interactive Microsoft Word 365 Table Parameters & Style Dialog (Win64 Native).
; Matches Python's two-column layout: Left 10x8 Quick Grid + Right Parameters.
; =============================================================================
ShowInsertTableDialog:
    push rbp
    mov rbp, rsp
    sub rsp, 90h
    mov [rbp-08h], rbx
    mov [rbp-10h], r12
    mov [rbp-18h], r13
    mov [rbp-20h], r14
    mov [rbp-28h], r15
    mov [rbp-30h], rsi
    mov [rbp-38h], rdi

    ; 1. Register window class if not already registered
    cmp dword [tblClassRegistered], 0
    jne .tbl_class_ready

    lea rdi, [wcexTbl]
    xor eax, eax
    mov ecx, 80
    rep stosb

    mov dword [wcexTbl], 80          ; cbSize
    mov dword [wcexTbl+4], 3         ; CS_HREDRAW | CS_VREDRAW
    lea rax, [TableDialogWndProc]
    mov qword [wcexTbl+8], rax       ; lpfnWndProc
    mov rax, [hInst]
    mov qword [wcexTbl+24], rax      ; hInstance
    mov rax, [hAppIcon]
    mov qword [wcexTbl+32], rax      ; hIcon
    xor ecx, ecx
    mov edx, 32512                  ; IDC_ARROW
    call [LoadCursorA]
    mov qword [wcexTbl+40], rax      ; hCursor
    mov rax, [hBrWhite]
    mov qword [wcexTbl+48], rax      ; Pure white modern background
    lea rax, [szTblDlgClass]
    mov qword [wcexTbl+64], rax      ; lpszClassName
    mov rax, [hAppIconSm]
    mov qword [wcexTbl+72], rax      ; hIconSm

    lea rcx, [wcexTbl]
    call [RegisterClassExA]
    mov dword [tblClassRegistered], 1

.tbl_class_ready:
    ; 2. Center dialog relative to main window (545 x 425)
    sub rsp, 20h
    mov rcx, [hWnd]
    lea rdx, [rsp]
    call [GetWindowRect]

    mov eax, [rsp+8]        ; right
    sub eax, [rsp]          ; left
    sub eax, 545
    sar eax, 1
    add eax, [rsp]
    cmp eax, 20
    jge @f
    mov eax, 20
@@:
    mov r12d, eax           ; posX

    mov eax, [rsp+12]       ; bottom
    sub eax, [rsp+4]        ; top
    sub eax, 425
    sar eax, 1
    add eax, [rsp+4]
    cmp eax, 20
    jge @f
    mov eax, 20
@@:
    mov r13d, eax           ; posY
    add rsp, 20h

    ; 3. Disable main window
    mov rcx, [hWnd]
    xor edx, edx
    call [EnableWindow]

    ; 4. Create dialog window
    mov qword [hTblEditRows], 0
    mov qword [hTblEditCols], 0

    sub rsp, 60h
    xor ecx, ecx                    ; dwExStyle
    lea rdx, [szTblDlgClass]
    lea r8, [szTblDlgTitle]
    mov r9d, 90C80000h              ; WS_POPUP | WS_CAPTION | WS_SYSMENU | WS_VISIBLE
    mov dword [rsp+20h], r12d       ; x
    mov dword [rsp+28h], r13d       ; y
    mov dword [rsp+30h], 545        ; width
    mov dword [rsp+38h], 425        ; height
    mov rax, [hWnd]
    mov [rsp+40h], rax              ; hWndParent
    mov qword [rsp+48h], 0          ; hMenu
    mov rax, [hInst]
    mov [rsp+50h], rax              ; hInstance
    mov qword [rsp+58h], 0          ; lpParam
    call [CreateWindowExA]
    add rsp, 60h
    mov [hWndTblDlg], rax

    ; Set UTF-8 window title
    mov rcx, [hWndTblDlg]
    lea rdx, [szTblDlgTitle]
    call SetWindowTextUtf8

    ; Set window icons
    mov rcx, [hWndTblDlg]
    mov edx, WM_SETICON
    mov r8d, 1
    mov r9, [hAppIcon]
    call [SendMessageA]

    mov rcx, [hWndTblDlg]
    mov edx, WM_SETICON
    xor r8d, r8d
    mov r9, [hAppIconSm]
    call [SendMessageA]

    ; 5. Header title ("Вставка таблицы")
    xor ecx, ecx
    lea rdx, [wszStaticClass]
    lea r8, [lbl_tbl_header]
    mov r9d, 50000000h
    mov dword [rsp+20h], 18
    mov dword [rsp+28h], 12
    mov dword [rsp+30h], 490
    mov dword [rsp+38h], 24
    mov rax, [hWndTblDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], 3100
    call CreateCtrlExUtf8
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontStyleH2]
    mov r9d, 1
    call [SendMessageA]

    ; 6. Left GroupBox ("Быстрая сетка")
    xor ecx, ecx
    lea rdx, [wszButtonClass]
    lea r8, [lbl_tbl_quick_grid]
    mov r9d, 50000007h              ; WS_CHILD | WS_VISIBLE | BS_GROUPBOX
    mov dword [rsp+20h], 14
    mov dword [rsp+28h], 42
    mov dword [rsp+30h], 196
    mov dword [rsp+38h], 212
    mov rax, [hWndTblDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], 3110
    call CreateCtrlExUtf8
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontBold]
    mov r9d, 1
    call [SendMessageA]

    ; Summary Label inside Left GroupBox ("3 x 3 Таблица")
    xor ecx, ecx
    lea rdx, [wszStaticClass]
    xor r8, r8
    mov r9d, 50000081h              ; WS_CHILD | WS_VISIBLE | SS_CENTER | SS_NOPREFIX
    mov dword [rsp+20h], 22
    mov dword [rsp+28h], 68
    mov dword [rsp+30h], 176
    mov dword [rsp+38h], 22
    mov rax, [hWndTblDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], ID_TBL_LBL_SUMMARY
    call CreateCtrlExUtf8
    mov [hTblLblSummary], rax
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontBold]
    mov r9d, 1
    call [SendMessageA]

    ; 7. Right GroupBox ("Параметры и оформление")
    xor ecx, ecx
    lea rdx, [wszButtonClass]
    lea r8, [lbl_tbl_params_grp]
    mov r9d, 50000007h              ; WS_CHILD | WS_VISIBLE | BS_GROUPBOX
    mov dword [rsp+20h], 218
    mov dword [rsp+28h], 42
    mov dword [rsp+30h], 302
    mov dword [rsp+38h], 294
    mov rax, [hWndTblDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], 3111
    call CreateCtrlExUtf8
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontBold]
    mov r9d, 1
    call [SendMessageA]

    ; 8. Rows Label + Edit + UpDown Spinbox
    xor ecx, ecx
    lea rdx, [wszStaticClass]
    lea r8, [lbl_tbl_rows]
    mov r9d, 50000000h
    mov dword [rsp+20h], 232
    mov dword [rsp+28h], 71
    mov dword [rsp+30h], 120
    mov dword [rsp+38h], 20
    mov rax, [hWndTblDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], 3101
    call CreateCtrlExUtf8
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    mov ecx, 00000200h              ; WS_EX_CLIENTEDGE
    lea rdx, [wszEditClass]
    xor r8, r8
    mov r9d, 50002000h              ; WS_CHILD | WS_VISIBLE | ES_NUMBER
    mov dword [rsp+20h], 358
    mov dword [rsp+28h], 68
    mov dword [rsp+30h], 76
    mov dword [rsp+38h], 24
    mov rax, [hWndTblDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], ID_TBL_EDIT_ROWS
    call CreateCtrlExUtf8
    mov [hTblEditRows], rax
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    xor ecx, ecx
    lea rdx, [wszUpDownClass]
    xor r8, r8
    mov r9d, 500000B6h              ; WS_CHILD | WS_VISIBLE | UDS_SETBUDDYINT | UDS_ALIGNRIGHT | UDS_ARROWKEYS | UDS_NOTHOUSANDS
    mov dword [rsp+20h], 416
    mov dword [rsp+28h], 68
    mov dword [rsp+30h], 18
    mov dword [rsp+38h], 24
    mov rax, [hWndTblDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], ID_TBL_SPIN_ROWS
    call CreateCtrlExUtf8
    mov [hTblSpinRows], rax
    mov rcx, rax
    mov edx, UDM_SETBUDDY
    mov r8, [hTblEditRows]
    xor r9d, r9d
    call [SendMessageW]
    mov rcx, [hTblSpinRows]
    mov edx, UDM_SETRANGE32
    mov r8d, 1
    mov r9d, 50
    call [SendMessageW]

    ; 9. Columns Label + Edit + UpDown Spinbox
    xor ecx, ecx
    lea rdx, [wszStaticClass]
    lea r8, [lbl_tbl_cols]
    mov r9d, 50000000h
    mov dword [rsp+20h], 232
    mov dword [rsp+28h], 103
    mov dword [rsp+30h], 120
    mov dword [rsp+38h], 20
    mov rax, [hWndTblDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], 3102
    call CreateCtrlExUtf8
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    mov ecx, 00000200h              ; WS_EX_CLIENTEDGE
    lea rdx, [wszEditClass]
    xor r8, r8
    mov r9d, 50002000h              ; WS_CHILD | WS_VISIBLE | ES_NUMBER
    mov dword [rsp+20h], 358
    mov dword [rsp+28h], 100
    mov dword [rsp+30h], 76
    mov dword [rsp+38h], 24
    mov rax, [hWndTblDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], ID_TBL_EDIT_COLS
    call CreateCtrlExUtf8
    mov [hTblEditCols], rax
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    xor ecx, ecx
    lea rdx, [wszUpDownClass]
    xor r8, r8
    mov r9d, 500000B6h              ; WS_CHILD | WS_VISIBLE | UDS_SETBUDDYINT | UDS_ALIGNRIGHT | UDS_ARROWKEYS | UDS_NOTHOUSANDS
    mov dword [rsp+20h], 416
    mov dword [rsp+28h], 100
    mov dword [rsp+30h], 18
    mov dword [rsp+38h], 24
    mov rax, [hWndTblDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], ID_TBL_SPIN_COLS
    call CreateCtrlExUtf8
    mov [hTblSpinCols], rax
    mov rcx, rax
    mov edx, UDM_SETBUDDY
    mov r8, [hTblEditCols]
    xor r9d, r9d
    call [SendMessageW]
    mov rcx, [hTblSpinCols]
    mov edx, UDM_SETRANGE32
    mov r8d, 1
    mov r9d, 12
    call [SendMessageW]

    ; 10. Borders Combobox ("Границы:")
    xor ecx, ecx
    lea rdx, [wszStaticClass]
    lea r8, [lbl_tbl_borders]
    mov r9d, 50000000h
    mov dword [rsp+20h], 232
    mov dword [rsp+28h], 132
    mov dword [rsp+30h], 200
    mov dword [rsp+38h], 18
    mov rax, [hWndTblDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], 3103
    call CreateCtrlExUtf8
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    xor ecx, ecx
    lea rdx, [wszComboClass]
    xor r8, r8
    mov r9d, 50200003h              ; WS_CHILD | WS_VISIBLE | WS_VSCROLL | CBS_DROPDOWNLIST
    mov dword [rsp+20h], 232
    mov dword [rsp+28h], 150
    mov dword [rsp+30h], 274
    mov dword [rsp+38h], 140
    mov rax, [hWndTblDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], ID_TBL_CB_BORDERS
    call CreateCtrlExUtf8
    mov [hTblCbBorders], rax
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    mov rcx, [hTblCbBorders]
    lea rdx, [tbl_opt_bdr_all]
    call ComboAddUtf8
    mov rcx, [hTblCbBorders]
    lea rdx, [tbl_opt_bdr_none]
    call ComboAddUtf8
    mov rcx, [hTblCbBorders]
    lea rdx, [tbl_opt_bdr_outline]
    call ComboAddUtf8
    mov rcx, [hTblCbBorders]
    lea rdx, [tbl_opt_bdr_horiz]
    call ComboAddUtf8
    mov rcx, [hTblCbBorders]
    lea rdx, [tbl_opt_bdr_top_bot]
    call ComboAddUtf8
    mov rcx, [hTblCbBorders]
    lea rdx, [tbl_opt_bdr_double]
    call ComboAddUtf8
    mov rcx, [hTblCbBorders]
    lea rdx, [tbl_opt_bdr_dotted]
    call ComboAddUtf8
    mov rcx, [hTblCbBorders]
    lea rdx, [tbl_opt_bdr_dashed]
    call ComboAddUtf8
    mov rcx, [hTblCbBorders]
    lea rdx, [tbl_opt_bdr_thick]
    call ComboAddUtf8
    mov rcx, [hTblCbBorders]
    lea rdx, [tbl_opt_bdr_wavy]
    call ComboAddUtf8
    mov rcx, [hTblCbBorders]
    mov edx, CB_SETCURSEL
    mov r8d, [tbl_cur_border]
    xor r9d, r9d
    call [SendMessageA]

    ; 11. Layout Combobox ("Тип таблицы:")
    xor ecx, ecx
    lea rdx, [wszStaticClass]
    lea r8, [lbl_tbl_layout]
    mov r9d, 50000000h
    mov dword [rsp+20h], 232
    mov dword [rsp+28h], 180
    mov dword [rsp+30h], 200
    mov dword [rsp+38h], 18
    mov rax, [hWndTblDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], 3105
    call CreateCtrlExUtf8
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    xor ecx, ecx
    lea rdx, [wszComboClass]
    xor r8, r8
    mov r9d, 50200003h
    mov dword [rsp+20h], 232
    mov dword [rsp+28h], 198
    mov dword [rsp+30h], 274
    mov dword [rsp+38h], 140
    mov rax, [hWndTblDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], ID_TBL_CB_LAYOUT
    call CreateCtrlExUtf8
    mov [hTblCbLayout], rax
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    mov rcx, [hTblCbLayout]
    lea rdx, [tbl_opt_lay_std]
    call ComboAddUtf8
    mov rcx, [hTblCbLayout]
    lea rdx, [tbl_opt_lay_merged]
    call ComboAddUtf8
    mov rcx, [hTblCbLayout]
    lea rdx, [tbl_opt_lay_asym]
    call ComboAddUtf8
    mov rcx, [hTblCbLayout]
    lea rdx, [tbl_opt_lay_rowspan]
    call ComboAddUtf8
    mov rcx, [hTblCbLayout]
    lea rdx, [tbl_opt_lay_complex]
    call ComboAddUtf8
    mov rcx, [hTblCbLayout]
    mov edx, CB_SETCURSEL
    mov r8d, [tbl_cur_layout]
    xor r9d, r9d
    call [SendMessageA]

    ; 12. Style / Palette Combobox ("Стиль таблицы:")
    xor ecx, ecx
    lea rdx, [wszStaticClass]
    lea r8, [lbl_tbl_style]
    mov r9d, 50000000h
    mov dword [rsp+20h], 232
    mov dword [rsp+28h], 228
    mov dword [rsp+30h], 200
    mov dword [rsp+38h], 18
    mov rax, [hWndTblDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], 3104
    call CreateCtrlExUtf8
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    xor ecx, ecx
    lea rdx, [wszComboClass]
    xor r8, r8
    mov r9d, 50200003h
    mov dword [rsp+20h], 232
    mov dword [rsp+28h], 246
    mov dword [rsp+30h], 274
    mov dword [rsp+38h], 140
    mov rax, [hWndTblDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], ID_TBL_CB_STYLE
    call CreateCtrlExUtf8
    mov [hTblCbStyle], rax
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    mov rcx, [hTblCbStyle]
    lea rdx, [tbl_opt_sty_blue]
    call ComboAddUtf8
    mov rcx, [hTblCbStyle]
    lea rdx, [tbl_opt_sty_gray]
    call ComboAddUtf8
    mov rcx, [hTblCbStyle]
    lea rdx, [tbl_opt_sty_green]
    call ComboAddUtf8
    mov rcx, [hTblCbStyle]
    lea rdx, [tbl_opt_sty_slate]
    call ComboAddUtf8
    mov rcx, [hTblCbStyle]
    mov edx, CB_SETCURSEL
    mov r8d, [tbl_cur_style]
    xor r9d, r9d
    call [SendMessageA]

    ; 13. Checkboxes ("Строка заголовка" & "Сетка Word (при скрытых линиях)")
    xor ecx, ecx
    lea rdx, [wszButtonClass]
    lea r8, [lbl_tbl_header_opt]
    mov r9d, 50000003h              ; WS_CHILD | WS_VISIBLE | BS_AUTOCHECKBOX
    mov dword [rsp+20h], 232
    mov dword [rsp+28h], 280
    mov dword [rsp+30h], 274
    mov dword [rsp+38h], 22
    mov rax, [hWndTblDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], ID_TBL_CHK_HEADER
    call CreateCtrlExUtf8
    mov [hTblChkHeader], rax
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]
    mov rcx, [hTblChkHeader]
    mov edx, BM_SETCHECK
    mov r8d, [tbl_cur_header]
    xor r9d, r9d
    call [SendMessageA]

    xor ecx, ecx
    lea rdx, [wszButtonClass]
    lea r8, [lbl_tbl_grid_opt]
    mov r9d, 50000003h              ; WS_CHILD | WS_VISIBLE | BS_AUTOCHECKBOX
    mov dword [rsp+20h], 232
    mov dword [rsp+28h], 304
    mov dword [rsp+30h], 274
    mov dword [rsp+38h], 22
    mov rax, [hWndTblDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], ID_TBL_CHK_GRID
    call CreateCtrlExUtf8
    mov [hTblChkGrid], rax
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]
    mov rcx, [hTblChkGrid]
    mov edx, BM_SETCHECK
    mov r8d, [tbl_cur_gridlines]
    xor r9d, r9d
    call [SendMessageA]

    ; 14. Insert and Cancel Buttons
    xor ecx, ecx
    lea rdx, [wszButtonClass]
    lea r8, [btn_tbl_insert_txt]
    mov r9d, 50000001h              ; WS_CHILD | WS_VISIBLE | BS_DEFPUSHBUTTON
    mov dword [rsp+20h], 274
    mov dword [rsp+28h], 346
    mov dword [rsp+30h], 146
    mov dword [rsp+38h], 32
    mov rax, [hWndTblDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], ID_TBL_BTN_INSERT
    call CreateCtrlExUtf8
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontBold]
    mov r9d, 1
    call [SendMessageA]

    xor ecx, ecx
    lea rdx, [wszButtonClass]
    lea r8, [btn_tbl_cancel_txt]
    mov r9d, 50000000h
    mov dword [rsp+20h], 428
    mov dword [rsp+28h], 346
    mov dword [rsp+30h], 92
    mov dword [rsp+38h], 32
    mov rax, [hWndTblDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], ID_TBL_BTN_CANCEL
    call CreateCtrlExUtf8
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    ; 15. Initialize spin/edit values & summary
    mov dword [bUpdatingTbl], 1
    lea rcx, [szTemp]
    lea rdx, [fmt_int_d]
    mov r8d, [tbl_cur_rows]
    call [sprintf]
    mov rcx, [hTblEditRows]
    lea rdx, [szTemp]
    call [SetWindowTextA]

    lea rcx, [szTemp]
    lea rdx, [fmt_int_d]
    mov r8d, [tbl_cur_cols]
    call [sprintf]
    mov rcx, [hTblEditCols]
    lea rdx, [szTemp]
    call [SetWindowTextA]
    mov dword [bUpdatingTbl], 0

    call UpdateTableDialogSummary

    ; 16. Modal message loop
.tbl_modal_loop:
    lea rcx, [msgbuf]
    xor edx, edx
    xor r8d, r8d
    xor r9d, r9d
    call [GetMessageA]
    test eax, eax
    jle .tbl_modal_end

    lea rcx, [msgbuf]
    call [TranslateMessage]
    lea rcx, [msgbuf]
    call [DispatchMessageA]

    cmp qword [hWndTblDlg], 0
    jne .tbl_modal_loop

.tbl_modal_end:
    ; 17. Re-enable main window
    mov rcx, [hWnd]
    mov edx, 1
    call [EnableWindow]
    mov rcx, [hWnd]
    call [SetForegroundWindow]
    mov rcx, [hEditor]
    call [SetFocus]

    mov rbx, [rbp-08h]
    mov r12, [rbp-10h]
    mov r13, [rbp-18h]
    mov r14, [rbp-20h]
    mov r15, [rbp-28h]
    mov rsi, [rbp-30h]
    mov rdi, [rbp-38h]
    leave
    ret


; =============================================================================
; ParagraphDialogProc
; Window procedure for Word 365 Paragraph Formatting Dialog
; =============================================================================
ParagraphDialogProc:
    push rbp
    mov rbp, rsp
    sub rsp, 50h

    cmp edx, WM_COMMAND
    je .para_command
    cmp edx, WM_CLOSE
    je .para_close
    cmp edx, WM_DESTROY
    je .para_destroy

    leave
    jmp [DefWindowProcA]

.para_close:
    mov rcx, [hWndParaDlg]
    call [DestroyWindow]
    xor eax, eax
    leave
    ret

.para_destroy:
    mov qword [hWndParaDlg], 0
    xor eax, eax
    leave
    ret

.para_command:
    movzx eax, r8w          ; command ID
    cmp eax, ID_PARA_BTN_OK
    je .para_on_ok
    cmp eax, ID_PARA_BTN_CANCEL
    je .para_close
    xor eax, eax
    leave
    ret

.para_on_ok:
    ; 1. Alignment
    mov rcx, [hParaCbAlign]
    mov edx, CB_GETCURSEL
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]
    mov r10d, PFA_LEFT
    cmp eax, 1
    jne @f
    mov r10d, PFA_CENTER
    jmp .align_got
@@:
    cmp eax, 2
    jne @f
    mov r10d, PFA_RIGHT
    jmp .align_got
@@:
    cmp eax, 3
    jne @f
    mov r10d, PFA_JUSTIFY
.align_got:
    mov [rbp-10h], r10d     ; wAlignment

    ; 2. Left Indent
    mov rcx, [hParaCbIndL]
    mov edx, CB_GETCURSEL
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]
    cmp eax, 0
    jge @f
    xor eax, eax
@@:
    cmp eax, 6
    jle @f
    mov eax, 6
@@:
    lea rdx, [para_indent_vals]
    mov edx, [rdx + rax*4]
    mov [rbp-14h], edx     ; dxStartIndent

    ; 3. Right Indent
    mov rcx, [hParaCbIndR]
    mov edx, CB_GETCURSEL
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]
    cmp eax, 0
    jge @f
    xor eax, eax
@@:
    cmp eax, 6
    jle @f
    mov eax, 6
@@:
    lea rdx, [para_indent_vals]
    mov edx, [rdx + rax*4]
    mov [rbp-18h], edx     ; dxRightIndent

    ; 4. Special Indent (0=none, 1=first line 1.25cm (709 twips), 2=hanging 1.25cm (-709 twips))
    mov rcx, [hParaCbSpecial]
    mov edx, CB_GETCURSEL
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]
    xor edx, edx
    cmp eax, 1
    jne @f
    mov edx, 709            ; First line +709 twips (1.25cm)
    jmp .spec_got
@@:
    cmp eax, 2
    jne @f
    mov edx, -709           ; Hanging -709 twips
.spec_got:
    mov [rbp-1Ch], edx     ; dxOffset

    ; 5. Space Before
    mov rcx, [hParaCbSpcBef]
    mov edx, CB_GETCURSEL
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]
    cmp eax, 0
    jge @f
    xor eax, eax
@@:
    cmp eax, 4
    jle @f
    mov eax, 4
@@:
    lea rdx, [para_spc_bef_vals]
    mov edx, [rdx + rax*4]
    mov [rbp-20h], edx     ; dySpaceBefore

    ; 6. Space After
    mov rcx, [hParaCbSpcAft]
    mov edx, CB_GETCURSEL
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]
    cmp eax, 0
    jge @f
    xor eax, eax
@@:
    cmp eax, 5
    jle @f
    mov eax, 5
@@:
    lea rdx, [para_spc_aft_vals]
    mov edx, [rdx + rax*4]
    mov [rbp-24h], edx     ; dySpaceAfter

    ; 7. Line Spacing Mode (0..5)
    mov rcx, [hParaCbLspc]
    mov edx, CB_GETCURSEL
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]
    cmp eax, 0
    jge @f
    xor eax, eax
@@:
    cmp eax, 5
    jle @f
    mov eax, 5
@@:
    mov [rbp-28h], eax     ; lspcMode

    ; Call EditorApplyParagraphSettings:
    ; ECX = wAlignment, EDX = dxStartIndent, R8D = dxRightIndent, R9D = dxOffset
    ; Stack: [rsp+30h] = dySpaceBefore, [rsp+38h] = dySpaceAfter, [rsp+40h] = lspcMode
    sub rsp, 48h
    mov ecx, [rbp-10h]
    mov edx, [rbp-14h]
    mov r8d, [rbp-18h]
    mov r9d, [rbp-1Ch]
    mov eax, [rbp-20h]
    mov [rsp+30h], eax
    mov eax, [rbp-24h]
    mov [rsp+38h], eax
    mov eax, [rbp-28h]
    mov [rsp+40h], eax
    call EditorApplyParagraphSettings
    add rsp, 48h

    mov rcx, [hWndParaDlg]
    call [DestroyWindow]
    xor eax, eax
    leave
    ret


; =============================================================================
; ShowParagraphDialog
; Opens the Microsoft Word 365 Paragraph Dialog (modal).
; =============================================================================
ShowParagraphDialog:
    push rbp
    mov rbp, rsp
    sub rsp, 80h
    mov [rbp-08h], rbx
    mov [rbp-10h], r12
    mov [rbp-18h], r13

    ; 1. Disable main window for modal dialog behavior
    mov rcx, [hWnd]
    xor edx, edx
    call [EnableWindow]

    ; 2. Register window class if not already registered
    lea rdi, [wc]
    xor eax, eax
    mov ecx, 80
    rep stosb

    mov dword [wc], 80
    mov dword [wc+4], 0003h         ; CS_HREDRAW | CS_VREDRAW
    lea rax, [ParagraphDialogProc]
    mov qword [wc+8], rax
    mov rax, [hInst]
    mov qword [wc+24], rax
    mov rax, [hAppIconSm]
    mov qword [wc+32], rax
    mov rax, [hCursorArrow]
    mov qword [wc+40], rax
    mov rax, [hBrDeskBg]
    mov qword [wc+48], rax
    lea rax, [dlg_para_class]
    mov qword [wc+64], rax

    lea rcx, [wc]
    call [RegisterClassExA]

    ; 3. Center dialog relative to main window (w=480, h=430)
    lea rdx, [rbp-40h]              ; RECT
    mov rcx, [hWnd]
    call [GetWindowRect]

    mov eax, [rbp-38h]              ; rc.right
    sub eax, [rbp-40h]              ; rc.right - rc.left
    sub eax, 480
    sar eax, 1
    add eax, [rbp-40h]
    mov r12d, eax

    mov eax, [rbp-34h]              ; rc.bottom
    sub eax, [rbp-3Ch]              ; rc.bottom - rc.top
    sub eax, 430
    sar eax, 1
    add eax, [rbp-3Ch]
    mov r13d, eax

    ; 4. Create dialog window
    sub rsp, 60h
    mov ecx, 00010000h              ; WS_EX_CONTROLPARENT
    lea rdx, [dlg_para_class]
    lea r8, [dlg_para_title]
    mov r9d, 90C80000h              ; WS_POPUP | WS_CAPTION | WS_SYSMENU | WS_VISIBLE
    movsxd rax, r12d
    mov [rsp+20h], rax              ; x
    movsxd rax, r13d
    mov [rsp+28h], rax              ; y
    mov qword [rsp+30h], 480        ; width
    mov qword [rsp+38h], 430        ; height
    mov rax, [hWnd]
    mov [rsp+40h], rax              ; hWndParent
    mov qword [rsp+48h], 0          ; hMenu
    mov rax, [hInst]
    mov [rsp+50h], rax
    mov qword [rsp+58h], 0
    call [CreateWindowExA]
    add rsp, 60h
    mov [hWndParaDlg], rax

    ; Set Unicode title
    mov rcx, [hWndParaDlg]
    lea rdx, [wszParaTitle]
    call [SetWindowTextW]

    ; Set icons
    mov rcx, [hWndParaDlg]
    mov edx, WM_SETICON
    mov r8d, 1
    mov r9, [hAppIcon]
    call [SendMessageA]
    mov rcx, [hWndParaDlg]
    mov edx, WM_SETICON
    xor r8d, r8d
    mov r9, [hAppIconSm]
    call [SendMessageA]

    ; --- Group 1: General (Общие параметры) ---
    xor ecx, ecx
    lea rdx, [wszButtonClass]
    lea r8, [lbl_para_general]
    mov r9d, 50000007h              ; WS_CHILD | WS_VISIBLE | BS_GROUPBOX
    mov dword [rsp+20h], 14
    mov dword [rsp+28h], 10
    mov dword [rsp+30h], 440
    mov dword [rsp+38h], 65
    mov rax, [hWndParaDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], 4210
    call CreateCtrlExUtf8
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontBold]
    mov r9d, 1
    call [SendMessageA]

    xor ecx, ecx
    lea rdx, [wszStaticClass]
    lea r8, [lbl_para_align]
    mov r9d, 50000000h
    mov dword [rsp+20h], 28
    mov dword [rsp+28h], 36
    mov dword [rsp+30h], 120
    mov dword [rsp+38h], 20
    mov rax, [hWndParaDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], 4211
    call CreateCtrlExUtf8
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    xor ecx, ecx
    lea rdx, [wszComboClass]
    xor r8, r8
    mov r9d, 50200003h              ; WS_CHILD | WS_VISIBLE | WS_VSCROLL | CBS_DROPDOWNLIST
    mov dword [rsp+20h], 155
    mov dword [rsp+28h], 33
    mov dword [rsp+30h], 280
    mov dword [rsp+38h], 140
    mov rax, [hWndParaDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], ID_PARA_COMBO_ALIGN
    call CreateCtrlExUtf8
    mov [hParaCbAlign], rax
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    mov rcx, [hParaCbAlign]
    lea rdx, [para_opt_align_l]
    call ComboAddUtf8
    mov rcx, [hParaCbAlign]
    lea rdx, [para_opt_align_c]
    call ComboAddUtf8
    mov rcx, [hParaCbAlign]
    lea rdx, [para_opt_align_r]
    call ComboAddUtf8
    mov rcx, [hParaCbAlign]
    lea rdx, [para_opt_align_j]
    call ComboAddUtf8

    ; Select current alignment
    mov eax, [cur_align_mode]
    xor r8d, r8d
    cmp eax, PFA_CENTER
    jne .chk_pal_r
    mov r8d, 1
    jmp .set_al_cur
.chk_pal_r:
    cmp eax, PFA_RIGHT
    jne .chk_pal_j
    mov r8d, 2
    jmp .set_al_cur
.chk_pal_j:
    cmp eax, PFA_JUSTIFY
    jne .set_al_cur
    mov r8d, 3
.set_al_cur:
    mov rcx, [hParaCbAlign]
    mov edx, CB_SETCURSEL
    xor r9d, r9d
    call [SendMessageA]

    ; --- Group 2: Indents (Отступы) ---
    xor ecx, ecx
    lea rdx, [wszButtonClass]
    lea r8, [lbl_para_indent_grp]
    mov r9d, 50000007h
    mov dword [rsp+20h], 14
    mov dword [rsp+28h], 85
    mov dword [rsp+30h], 440
    mov dword [rsp+38h], 115
    mov rax, [hWndParaDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], 4212
    call CreateCtrlExUtf8
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontBold]
    mov r9d, 1
    call [SendMessageA]

    ; Left Indent
    xor ecx, ecx
    lea rdx, [wszStaticClass]
    lea r8, [lbl_para_ind_l]
    mov r9d, 50000000h
    mov dword [rsp+20h], 28
    mov dword [rsp+28h], 110
    mov dword [rsp+30h], 70
    mov dword [rsp+38h], 20
    mov rax, [hWndParaDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], 4213
    call CreateCtrlExUtf8
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    xor ecx, ecx
    lea rdx, [wszComboClass]
    xor r8, r8
    mov r9d, 50200003h
    mov dword [rsp+20h], 100
    mov dword [rsp+28h], 107
    mov dword [rsp+30h], 105
    mov dword [rsp+38h], 160
    mov rax, [hWndParaDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], ID_PARA_COMBO_IND_L
    call CreateCtrlExUtf8
    mov [hParaCbIndL], rax
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    mov rcx, [hParaCbIndL]
    lea rdx, [para_opt_ind_0]
    call ComboAddUtf8
    mov rcx, [hParaCbIndL]
    lea rdx, [para_opt_ind_05]
    call ComboAddUtf8
    mov rcx, [hParaCbIndL]
    lea rdx, [para_opt_ind_10]
    call ComboAddUtf8
    mov rcx, [hParaCbIndL]
    lea rdx, [para_opt_ind_125]
    call ComboAddUtf8
    mov rcx, [hParaCbIndL]
    lea rdx, [para_opt_ind_15]
    call ComboAddUtf8
    mov rcx, [hParaCbIndL]
    lea rdx, [para_opt_ind_20]
    call ComboAddUtf8
    mov rcx, [hParaCbIndL]
    lea rdx, [para_opt_ind_25]
    call ComboAddUtf8
    mov rcx, [hParaCbIndL]
    mov edx, CB_SETCURSEL
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]

    ; Right Indent
    xor ecx, ecx
    lea rdx, [wszStaticClass]
    lea r8, [lbl_para_ind_r]
    mov r9d, 50000000h
    mov dword [rsp+20h], 230
    mov dword [rsp+28h], 110
    mov dword [rsp+30h], 70
    mov dword [rsp+38h], 20
    mov rax, [hWndParaDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], 4214
    call CreateCtrlExUtf8
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    xor ecx, ecx
    lea rdx, [wszComboClass]
    xor r8, r8
    mov r9d, 50200003h
    mov dword [rsp+20h], 305
    mov dword [rsp+28h], 107
    mov dword [rsp+30h], 130
    mov dword [rsp+38h], 160
    mov rax, [hWndParaDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], ID_PARA_COMBO_IND_R
    call CreateCtrlExUtf8
    mov [hParaCbIndR], rax
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    mov rcx, [hParaCbIndR]
    lea rdx, [para_opt_ind_0]
    call ComboAddUtf8
    mov rcx, [hParaCbIndR]
    lea rdx, [para_opt_ind_05]
    call ComboAddUtf8
    mov rcx, [hParaCbIndR]
    lea rdx, [para_opt_ind_10]
    call ComboAddUtf8
    mov rcx, [hParaCbIndR]
    lea rdx, [para_opt_ind_15]
    call ComboAddUtf8
    mov rcx, [hParaCbIndR]
    lea rdx, [para_opt_ind_20]
    call ComboAddUtf8
    mov rcx, [hParaCbIndR]
    mov edx, CB_SETCURSEL
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]

    ; Special Indent (First-line / Hanging)
    xor ecx, ecx
    lea rdx, [wszStaticClass]
    lea r8, [lbl_para_special]
    mov r9d, 50000000h
    mov dword [rsp+20h], 28
    mov dword [rsp+28h], 155
    mov dword [rsp+30h], 120
    mov dword [rsp+38h], 20
    mov rax, [hWndParaDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], 4215
    call CreateCtrlExUtf8
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    xor ecx, ecx
    lea rdx, [wszComboClass]
    xor r8, r8
    mov r9d, 50200003h
    mov dword [rsp+20h], 155
    mov dword [rsp+28h], 152
    mov dword [rsp+30h], 280
    mov dword [rsp+38h], 140
    mov rax, [hWndParaDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], ID_PARA_COMBO_SPECIAL
    call CreateCtrlExUtf8
    mov [hParaCbSpecial], rax
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    mov rcx, [hParaCbSpecial]
    lea rdx, [para_opt_spec_none]
    call ComboAddUtf8
    mov rcx, [hParaCbSpecial]
    lea rdx, [para_opt_spec_first]
    call ComboAddUtf8
    mov rcx, [hParaCbSpecial]
    lea rdx, [para_opt_spec_hang]
    call ComboAddUtf8
    mov rcx, [hParaCbSpecial]
    mov edx, CB_SETCURSEL
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]

    ; --- Group 3: Spacing (Интервалы) ---
    xor ecx, ecx
    lea rdx, [wszButtonClass]
    lea r8, [lbl_para_spc_grp]
    mov r9d, 50000007h
    mov dword [rsp+20h], 14
    mov dword [rsp+28h], 210
    mov dword [rsp+30h], 440
    mov dword [rsp+38h], 125
    mov rax, [hWndParaDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], 4216
    call CreateCtrlExUtf8
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontBold]
    mov r9d, 1
    call [SendMessageA]

    ; Spacing Before
    xor ecx, ecx
    lea rdx, [wszStaticClass]
    lea r8, [lbl_para_spc_bef]
    mov r9d, 50000000h
    mov dword [rsp+20h], 28
    mov dword [rsp+28h], 238
    mov dword [rsp+30h], 110
    mov dword [rsp+38h], 20
    mov rax, [hWndParaDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], 4217
    call CreateCtrlExUtf8
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    xor ecx, ecx
    lea rdx, [wszComboClass]
    xor r8, r8
    mov r9d, 50200003h
    mov dword [rsp+20h], 145
    mov dword [rsp+28h], 235
    mov dword [rsp+30h], 70
    mov dword [rsp+38h], 140
    mov rax, [hWndParaDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], ID_PARA_COMBO_SPC_BEF
    call CreateCtrlExUtf8
    mov [hParaCbSpcBef], rax
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    mov rcx, [hParaCbSpcBef]
    lea rdx, [para_opt_spc_0]
    call ComboAddUtf8
    mov rcx, [hParaCbSpcBef]
    lea rdx, [para_opt_spc_6]
    call ComboAddUtf8
    mov rcx, [hParaCbSpcBef]
    lea rdx, [para_opt_spc_12]
    call ComboAddUtf8
    mov rcx, [hParaCbSpcBef]
    lea rdx, [para_opt_spc_18]
    call ComboAddUtf8
    mov rcx, [hParaCbSpcBef]
    lea rdx, [para_opt_spc_24]
    call ComboAddUtf8
    mov rcx, [hParaCbSpcBef]
    mov edx, CB_SETCURSEL
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]

    ; Spacing After
    xor ecx, ecx
    lea rdx, [wszStaticClass]
    lea r8, [lbl_para_spc_aft]
    mov r9d, 50000000h
    mov dword [rsp+20h], 230
    mov dword [rsp+28h], 238
    mov dword [rsp+30h], 110
    mov dword [rsp+38h], 20
    mov rax, [hWndParaDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], 4218
    call CreateCtrlExUtf8
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    xor ecx, ecx
    lea rdx, [wszComboClass]
    xor r8, r8
    mov r9d, 50200003h
    mov dword [rsp+20h], 345
    mov dword [rsp+28h], 235
    mov dword [rsp+30h], 90
    mov dword [rsp+38h], 140
    mov rax, [hWndParaDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], ID_PARA_COMBO_SPC_AFT
    call CreateCtrlExUtf8
    mov [hParaCbSpcAft], rax
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    mov rcx, [hParaCbSpcAft]
    lea rdx, [para_opt_spca_0]
    call ComboAddUtf8
    mov rcx, [hParaCbSpcAft]
    lea rdx, [para_opt_spca_6]
    call ComboAddUtf8
    mov rcx, [hParaCbSpcAft]
    lea rdx, [para_opt_spca_8]
    call ComboAddUtf8
    mov rcx, [hParaCbSpcAft]
    lea rdx, [para_opt_spca_10]
    call ComboAddUtf8
    mov rcx, [hParaCbSpcAft]
    lea rdx, [para_opt_spca_12]
    call ComboAddUtf8
    mov rcx, [hParaCbSpcAft]
    lea rdx, [para_opt_spca_18]
    call ComboAddUtf8
    mov rcx, [hParaCbSpcAft]
    mov edx, CB_SETCURSEL
    mov r8d, 2              ; Default 8 pt (index 2)
    xor r9d, r9d
    call [SendMessageA]

    ; Line Spacing
    xor ecx, ecx
    lea rdx, [wszStaticClass]
    lea r8, [lbl_para_lspc]
    mov r9d, 50000000h
    mov dword [rsp+20h], 28
    mov dword [rsp+28h], 282
    mov dword [rsp+30h], 120
    mov dword [rsp+38h], 20
    mov rax, [hWndParaDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], 4219
    call CreateCtrlExUtf8
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    xor ecx, ecx
    lea rdx, [wszComboClass]
    xor r8, r8
    mov r9d, 50200003h
    mov dword [rsp+20h], 155
    mov dword [rsp+28h], 279
    mov dword [rsp+30h], 280
    mov dword [rsp+38h], 160
    mov rax, [hWndParaDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], ID_PARA_COMBO_LSPC
    call CreateCtrlExUtf8
    mov [hParaCbLspc], rax
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    mov rcx, [hParaCbLspc]
    lea rdx, [para_opt_lspc_10]
    call ComboAddUtf8
    mov rcx, [hParaCbLspc]
    lea rdx, [para_opt_lspc_115]
    call ComboAddUtf8
    mov rcx, [hParaCbLspc]
    lea rdx, [para_opt_lspc_15]
    call ComboAddUtf8
    mov rcx, [hParaCbLspc]
    lea rdx, [para_opt_lspc_20]
    call ComboAddUtf8
    mov rcx, [hParaCbLspc]
    lea rdx, [para_opt_lspc_25]
    call ComboAddUtf8
    mov rcx, [hParaCbLspc]
    lea rdx, [para_opt_lspc_30]
    call ComboAddUtf8
    mov rcx, [hParaCbLspc]
    mov edx, CB_SETCURSEL
    mov r8d, [cur_line_spacing_mode] ; Default 1 (1.15)
    xor r9d, r9d
    call [SendMessageA]

    ; --- Action Buttons (Bottom) ---
    xor ecx, ecx
    lea rdx, [wszButtonClass]
    lea r8, [btn_para_ok_txt]
    mov r9d, 50000001h              ; WS_CHILD | WS_VISIBLE | BS_DEFPUSHBUTTON
    mov dword [rsp+20h], 255
    mov dword [rsp+28h], 350
    mov dword [rsp+30h], 95
    mov dword [rsp+38h], 28
    mov rax, [hWndParaDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], ID_PARA_BTN_OK
    call CreateCtrlExUtf8
    mov [hParaBtnOk], rax
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    xor ecx, ecx
    lea rdx, [wszButtonClass]
    lea r8, [btn_para_cancel_txt]
    mov r9d, 50000000h              ; WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON
    mov dword [rsp+20h], 360
    mov dword [rsp+28h], 350
    mov dword [rsp+30h], 95
    mov dword [rsp+38h], 28
    mov rax, [hWndParaDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], ID_PARA_BTN_CANCEL
    call CreateCtrlExUtf8
    mov [hParaBtnCancel], rax
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    ; 5. Modal loop
.para_modal_loop:
    lea rcx, [msgbuf]
    xor edx, edx
    xor r8d, r8d
    xor r9d, r9d
    call [GetMessageA]
    test eax, eax
    jle .para_modal_end

    lea rcx, [msgbuf]
    call [TranslateMessage]
    lea rcx, [msgbuf]
    call [DispatchMessageA]

    cmp qword [hWndParaDlg], 0
    jne .para_modal_loop

.para_modal_end:
    ; 6. Re-enable main window
    mov rcx, [hWnd]
    mov edx, 1
    call [EnableWindow]
    mov rcx, [hWnd]
    call [SetForegroundWindow]
    mov rcx, [hEditor]
    call [SetFocus]

    mov rbx, [rbp-08h]
    mov r12, [rbp-10h]
    mov r13, [rbp-18h]
    leave
    ret


; =============================================================================
; FontDialogProc
; Window procedure for Word 365 Font Settings Dialog
; =============================================================================
FontDialogProc:
    push rbp
    mov rbp, rsp
    sub rsp, 50h

    cmp edx, WM_COMMAND
    je .font_command
    cmp edx, WM_CLOSE
    je .font_close
    cmp edx, WM_DESTROY
    je .font_destroy

    leave
    jmp [DefWindowProcA]

.font_close:
    mov rcx, [hWndFontDlg]
    call [DestroyWindow]
    xor eax, eax
    leave
    ret

.font_destroy:
    mov qword [hWndFontDlg], 0
    xor eax, eax
    leave
    ret

.font_command:
    movzx eax, r8w          ; command ID
    cmp eax, ID_FONT_BTN_OK
    je .font_on_ok
    cmp eax, ID_FONT_BTN_CANCEL
    je .font_close
    cmp eax, ID_FONT_BTN_COLOR
    je .font_on_color
    xor eax, eax
    leave
    ret

.font_on_color:
    lea rdi, [choose_clr]
    xor eax, eax
    mov ecx, 72
    rep stosb

    mov dword [choose_clr], 72
    mov rax, [hWndFontDlg]
    mov qword [choose_clr+8], rax
    mov eax, [cur_dlg_font_color]
    mov dword [choose_clr+24], eax
    lea rax, [custom_colors]
    mov qword [choose_clr+32], rax
    mov dword [choose_clr+40], 00000103h

    lea rcx, [choose_clr]
    call [ChooseColorA]
    test eax, eax
    jz .col_done
    mov eax, dword [choose_clr+24]
    mov [cur_dlg_font_color], eax
.col_done:
    xor eax, eax
    leave
    ret

.font_on_ok:
    ; 1. Font Family
    mov rcx, [hFontCbFamily]
    mov edx, CB_GETCURSEL
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]
    cmp eax, 0
    jl @f
    mov r8d, eax
    mov rcx, [hFontCbFamily]
    mov edx, CB_GETLBTEXT
    lea r9, [szTemp]
    call [SendMessageA]
    lea rcx, [szTemp]
    call EditorSetFontFamily
@@:
    ; 2. Font Size
    mov rcx, [hFontCbSize]
    mov edx, CB_GETCURSEL
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]
    cmp eax, 0
    jl .skip_size
    cmp eax, 15
    jg .skip_size
    lea rdx, [font_size_vals]
    mov ecx, [rdx + rax*4]
    call EditorSetFontSizePt
.skip_size:

    ; 3. Font Style (0=Regular, 1=Italic, 2=Bold, 3=Bold Italic)
    mov rcx, [hFontCbStyle]
    mov edx, CB_GETCURSEL
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]
    mov ebx, eax

    ; 4. Checkboxes: Underline & Strike
    mov rcx, [hFontChkUnder]
    mov edx, BM_GETCHECK
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]
    mov r12d, eax

    mov rcx, [hFontChkStrike]
    mov edx, BM_GETCHECK
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]
    mov r13d, eax

    ; Apply character format (bold, italic, underline, strike, color)
    lea rdi, [charfmt]
    xor eax, eax
    mov ecx, 116
    rep stosb

    mov dword [charfmt], 116
    mov dword [charfmt+4], CFM_BOLD or CFM_ITALIC or CFM_UNDERLINE or CFM_STRIKEOUT or CFM_COLOR
    mov eax, [cur_dlg_font_color]
    mov dword [charfmt+20], eax

    xor eax, eax
    cmp ebx, 2              ; Bold
    je .st_bold
    cmp ebx, 3              ; Bold Italic
    je .st_bi
    cmp ebx, 1              ; Italic
    je .st_it
    jmp .st_chk_effects
.st_bold:
    or eax, CFE_BOLD
    jmp .st_chk_effects
.st_it:
    or eax, CFE_ITALIC
    jmp .st_chk_effects
.st_bi:
    or eax, CFE_BOLD or CFE_ITALIC

.st_chk_effects:
    test r12d, r12d
    jz @f
    or eax, CFE_UNDERLINE
@@:
    test r13d, r13d
    jz @f
    or eax, CFE_STRIKEOUT
@@:
    mov dword [charfmt+8], eax

    mov rcx, [hEditor]
    mov edx, EM_SETCHARFORMAT
    mov r8d, SCF_SELECTION
    lea r9, [charfmt]
    call [SendMessageA]

    mov rcx, [hEditor]
    call [SetFocus]

    lea rcx, [msg_font_applied]
    call ShowInfoStatus

    mov rcx, [hWndFontDlg]
    call [DestroyWindow]
    xor eax, eax
    leave
    ret


; =============================================================================
; ShowFontDialog
; Opens the Microsoft Word 365 Font Settings Dialog (modal).
; =============================================================================
ShowFontDialog:
    push rbp
    mov rbp, rsp
    sub rsp, 80h
    mov [rbp-08h], rbx
    mov [rbp-10h], r12
    mov [rbp-18h], r13
    mov [rbp-20h], rsi

    ; 1. Disable main window
    mov rcx, [hWnd]
    xor edx, edx
    call [EnableWindow]

    ; 2. Register window class
    lea rdi, [wc]
    xor eax, eax
    mov ecx, 80
    rep stosb

    mov dword [wc], 80
    mov dword [wc+4], 0003h
    lea rax, [FontDialogProc]
    mov qword [wc+8], rax
    mov rax, [hInst]
    mov qword [wc+24], rax
    mov rax, [hAppIconSm]
    mov qword [wc+32], rax
    mov rax, [hCursorArrow]
    mov qword [wc+40], rax
    mov rax, [hBrDeskBg]
    mov qword [wc+48], rax
    lea rax, [dlg_font_class]
    mov qword [wc+64], rax

    lea rcx, [wc]
    call [RegisterClassExA]

    ; 3. Center dialog relative to main window (w=495, h=480)
    lea rdx, [rbp-40h]
    mov rcx, [hWnd]
    call [GetWindowRect]

    mov eax, [rbp-38h]
    sub eax, [rbp-40h]
    sub eax, 495
    sar eax, 1
    add eax, [rbp-40h]
    mov r12d, eax

    mov eax, [rbp-34h]
    sub eax, [rbp-3Ch]
    sub eax, 480
    sar eax, 1
    add eax, [rbp-3Ch]
    mov r13d, eax

    ; 4. Create dialog window
    sub rsp, 60h
    mov ecx, 00010000h
    lea rdx, [dlg_font_class]
    lea r8, [dlg_font_title]
    mov r9d, 90C80000h
    movsxd rax, r12d
    mov [rsp+20h], rax
    movsxd rax, r13d
    mov [rsp+28h], rax
    mov qword [rsp+30h], 495
    mov qword [rsp+38h], 480
    mov rax, [hWnd]
    mov [rsp+40h], rax
    mov qword [rsp+48h], 0
    mov rax, [hInst]
    mov [rsp+50h], rax
    mov qword [rsp+58h], 0
    call [CreateWindowExA]
    add rsp, 60h
    mov [hWndFontDlg], rax

    ; Set Unicode title
    mov rcx, [hWndFontDlg]
    lea rdx, [wszFontTitle]
    call [SetWindowTextW]

    mov rcx, [hWndFontDlg]
    mov edx, WM_SETICON
    mov r8d, 1
    mov r9, [hAppIcon]
    call [SendMessageA]
    mov rcx, [hWndFontDlg]
    mov edx, WM_SETICON
    xor r8d, r8d
    mov r9, [hAppIconSm]
    call [SendMessageA]

    ; --- Controls ---
    ; 1. Font Family
    xor ecx, ecx
    lea rdx, [wszStaticClass]
    lea r8, [lbl_font_family]
    mov r9d, 50000000h
    mov dword [rsp+20h], 20
    mov dword [rsp+28h], 15
    mov dword [rsp+30h], 180
    mov dword [rsp+38h], 20
    mov rax, [hWndFontDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], 4240
    call CreateCtrlExUtf8
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    xor ecx, ecx
    lea rdx, [wszComboClass]
    xor r8, r8
    mov r9d, 50200003h
    mov dword [rsp+20h], 20
    mov dword [rsp+28h], 38
    mov dword [rsp+30h], 190
    mov dword [rsp+38h], 240
    mov rax, [hWndFontDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], ID_FONT_COMBO_FAMILY
    call CreateCtrlExUtf8
    mov [hFontCbFamily], rax
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    ; Add all 24 fonts
    lea rsi, [font_names_table]
.loop_fd_fnt:
    mov rdx, [rsi]
    test rdx, rdx
    jz .done_fd_fnt
    mov rcx, [hFontCbFamily]
    call ComboAddUtf8
    add rsi, 8
    jmp .loop_fd_fnt
.done_fd_fnt:
    mov rcx, [hFontCbFamily]
    mov edx, CB_SETCURSEL
    mov r8d, 2              ; Calibri
    xor r9d, r9d
    call [SendMessageA]

    ; 2. Font Style
    xor ecx, ecx
    lea rdx, [wszStaticClass]
    lea r8, [lbl_font_style]
    mov r9d, 50000000h
    mov dword [rsp+20h], 225
    mov dword [rsp+28h], 15
    mov dword [rsp+30h], 140
    mov dword [rsp+38h], 20
    mov rax, [hWndFontDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], 4241
    call CreateCtrlExUtf8
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    xor ecx, ecx
    lea rdx, [wszComboClass]
    xor r8, r8
    mov r9d, 50200003h
    mov dword [rsp+20h], 225
    mov dword [rsp+28h], 38
    mov dword [rsp+30h], 150
    mov dword [rsp+38h], 160
    mov rax, [hWndFontDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], ID_FONT_COMBO_STYLE
    call CreateCtrlExUtf8
    mov [hFontCbStyle], rax
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    mov rcx, [hFontCbStyle]
    lea rdx, [fnt_style_reg]
    call ComboAddUtf8
    mov rcx, [hFontCbStyle]
    lea rdx, [fnt_style_it]
    call ComboAddUtf8
    mov rcx, [hFontCbStyle]
    lea rdx, [fnt_style_b]
    call ComboAddUtf8
    mov rcx, [hFontCbStyle]
    lea rdx, [fnt_style_bi]
    call ComboAddUtf8
    mov rcx, [hFontCbStyle]
    mov edx, CB_SETCURSEL
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]

    ; 3. Font Size
    xor ecx, ecx
    lea rdx, [wszStaticClass]
    lea r8, [lbl_font_size]
    mov r9d, 50000000h
    mov dword [rsp+20h], 390
    mov dword [rsp+28h], 15
    mov dword [rsp+30h], 70
    mov dword [rsp+38h], 20
    mov rax, [hWndFontDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], 4242
    call CreateCtrlExUtf8
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    xor ecx, ecx
    lea rdx, [wszComboClass]
    xor r8, r8
    mov r9d, 50200003h
    mov dword [rsp+20h], 390
    mov dword [rsp+28h], 38
    mov dword [rsp+30h], 70
    mov dword [rsp+38h], 240
    mov rax, [hWndFontDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], ID_FONT_COMBO_SIZE
    call CreateCtrlExUtf8
    mov [hFontCbSize], rax
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    ; Add all 16 sizes
    lea rsi, [font_sizes_table]
.loop_fd_sz:
    mov rdx, [rsi]
    test rdx, rdx
    jz .done_fd_sz
    mov rcx, [hFontCbSize]
    call ComboAddUtf8
    add rsi, 8
    jmp .loop_fd_sz
.done_fd_sz:
    mov rcx, [hFontCbSize]
    mov edx, CB_SETCURSEL
    mov r8d, 3              ; Default 11 pt
    xor r9d, r9d
    call [SendMessageA]

    ; --- Group: Effects (Видоизменение) ---
    xor ecx, ecx
    lea rdx, [wszButtonClass]
    lea r8, [lbl_font_effects_grp]
    mov r9d, 50000007h
    mov dword [rsp+20h], 20
    mov dword [rsp+28h], 190
    mov dword [rsp+30h], 440
    mov dword [rsp+38h], 85
    mov rax, [hWndFontDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], 4243
    call CreateCtrlExUtf8
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontBold]
    mov r9d, 1
    call [SendMessageA]

    ; Checkboxes
    xor ecx, ecx
    lea rdx, [wszButtonClass]
    lea r8, [chk_font_strike_txt]
    mov r9d, 50000003h
    mov dword [rsp+20h], 35
    mov dword [rsp+28h], 215
    mov dword [rsp+30h], 210
    mov dword [rsp+38h], 22
    mov rax, [hWndFontDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], ID_FONT_CHK_STRIKE
    call CreateCtrlExUtf8
    mov [hFontChkStrike], rax
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    xor ecx, ecx
    lea rdx, [wszButtonClass]
    lea r8, [chk_font_under_txt]
    mov r9d, 50000003h
    mov dword [rsp+20h], 35
    mov dword [rsp+28h], 242
    mov dword [rsp+30h], 210
    mov dword [rsp+38h], 22
    mov rax, [hWndFontDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], ID_FONT_CHK_UNDER
    call CreateCtrlExUtf8
    mov [hFontChkUnder], rax
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    ; Color button
    xor ecx, ecx
    lea rdx, [wszButtonClass]
    lea r8, [btn_font_color_txt]
    mov r9d, 50000000h
    mov dword [rsp+20h], 270
    mov dword [rsp+28h], 225
    mov dword [rsp+30h], 170
    mov dword [rsp+38h], 28
    mov rax, [hWndFontDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], ID_FONT_BTN_COLOR
    call CreateCtrlExUtf8
    mov [hFontBtnColor], rax
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    ; --- Group: Preview (Образец) ---
    xor ecx, ecx
    lea rdx, [wszButtonClass]
    lea r8, [lbl_font_preview_grp]
    mov r9d, 50000007h
    mov dword [rsp+20h], 20
    mov dword [rsp+28h], 285
    mov dword [rsp+30h], 440
    mov dword [rsp+38h], 95
    mov rax, [hWndFontDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], 4244
    call CreateCtrlExUtf8
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontBold]
    mov r9d, 1
    call [SendMessageA]

    xor ecx, ecx
    lea rdx, [wszStaticClass]
    lea r8, [lbl_font_sample_txt]
    mov r9d, 50000081h              ; WS_CHILD | WS_VISIBLE | SS_CENTER | SS_NOPREFIX
    mov dword [rsp+20h], 35
    mov dword [rsp+28h], 315
    mov dword [rsp+30h], 410
    mov dword [rsp+38h], 50
    mov rax, [hWndFontDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], ID_FONT_STATIC_PREVIEW
    call CreateCtrlExUtf8
    mov [hFontStaticPreview], rax
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontStyleH2]
    mov r9d, 1
    call [SendMessageA]

    ; --- Action Buttons ---
    xor ecx, ecx
    lea rdx, [wszButtonClass]
    lea r8, [btn_font_ok_txt]
    mov r9d, 50000001h
    mov dword [rsp+20h], 265
    mov dword [rsp+28h], 395
    mov dword [rsp+30h], 95
    mov dword [rsp+38h], 28
    mov rax, [hWndFontDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], ID_FONT_BTN_OK
    call CreateCtrlExUtf8
    mov [hFontBtnOk], rax
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    xor ecx, ecx
    lea rdx, [wszButtonClass]
    lea r8, [btn_font_cancel_txt]
    mov r9d, 50000000h
    mov dword [rsp+20h], 370
    mov dword [rsp+28h], 395
    mov dword [rsp+30h], 95
    mov dword [rsp+38h], 28
    mov rax, [hWndFontDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], ID_FONT_BTN_CANCEL
    call CreateCtrlExUtf8
    mov [hFontBtnCancel], rax
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    ; 5. Modal loop
.font_modal_loop:
    lea rcx, [msgbuf]
    xor edx, edx
    xor r8d, r8d
    xor r9d, r9d
    call [GetMessageA]
    test eax, eax
    jle .font_modal_end

    lea rcx, [msgbuf]
    call [TranslateMessage]
    lea rcx, [msgbuf]
    call [DispatchMessageA]

    cmp qword [hWndFontDlg], 0
    jne .font_modal_loop

.font_modal_end:
    mov rcx, [hWnd]
    mov edx, 1
    call [EnableWindow]
    mov rcx, [hWnd]
    call [SetForegroundWindow]
    mov rcx, [hEditor]
    call [SetFocus]

    mov rbx, [rbp-08h]
    mov r12, [rbp-10h]
    mov r13, [rbp-18h]
    mov rsi, [rbp-20h]
    leave
    ret


; =============================================================================
; ImageDialogWndProc
; Window procedure for Word 365 Image Properties & Text Wrapping Dialog
; =============================================================================
ImageDialogWndProc:
    push rbp
    mov rbp, rsp
    sub rsp, 50h

    cmp edx, WM_COMMAND
    je .img_command
    cmp edx, WM_CTLCOLORSTATIC
    je .img_ctlcolor
    cmp edx, WM_CTLCOLORBTN
    je .img_ctlcolor
    cmp edx, WM_CLOSE
    je .img_close
    cmp edx, WM_DESTROY
    je .img_destroy

    leave
    jmp [DefWindowProcA]

.img_ctlcolor:
    mov rax, [hBrWhite]
    leave
    ret

.img_command:
    mov eax, r8d
    and eax, 0FFFFh                     ; LOWORD(wParam)
    cmp eax, 1                          ; IDOK
    je .img_ok
    cmp eax, 2                          ; IDCANCEL
    je .img_cancel
    leave
    jmp [DefWindowProcA]

.img_ok:
    ; 1. Read wrapping selection
    mov rcx, [hImgCbWrap]
    test rcx, rcx
    jz @f
    mov edx, CB_GETCURSEL
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]
    cmp eax, -1
    je @f
    mov [img_cur_wrapping], eax
@@:

    ; 2. Read alignment selection
    mov rcx, [hImgCbAlign]
    test rcx, rcx
    jz @f
    mov edx, CB_GETCURSEL
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]
    cmp eax, -1
    je @f
    mov [img_cur_align], eax
@@:

    ; 3. Read custom Width
    mov rcx, [hImgEditW]
    test rcx, rcx
    jz @f
    lea rdx, [szImgDimBuf]
    mov r8d, 30
    call [GetWindowTextA]
    lea rcx, [szImgDimBuf]
    call [atoi]
    cmp eax, 10
    jl @f
    mov [picCurW], eax
@@:

    ; 4. Read custom Height
    mov rcx, [hImgEditH]
    test rcx, rcx
    jz @f
    lea rdx, [szImgDimBuf]
    mov r8d, 30
    call [GetWindowTextA]
    lea rcx, [szImgDimBuf]
    call [atoi]
    cmp eax, 10
    jl @f
    mov [picCurH], eax
@@:

    ; 5. Read caption text
    mov rcx, [hImgEditCaption]
    test rcx, rcx
    jz @f
    lea rdx, [szWideTemp]
    mov r8d, 250
    call [GetWindowTextW]
    mov ecx, 65001              ; CP_UTF8
    xor edx, edx
    lea r8, [szWideTemp]
    mov r9d, -1
    lea rax, [szImgCaptionBuf]
    mov [rsp+20h], rax
    mov dword [rsp+28h], 250
    mov qword [rsp+30h], 0
    mov qword [rsp+38h], 0
    call [WideCharToMultiByte]
@@:

    mov dword [img_dialog_result], 1
    mov rcx, [hWndImgDlg]
    call [DestroyWindow]
    mov qword [hWndImgDlg], 0
    xor eax, eax
    leave
    ret

.img_cancel:
    mov dword [img_dialog_result], 0
    mov rcx, [hWndImgDlg]
    call [DestroyWindow]
    mov qword [hWndImgDlg], 0
    xor eax, eax
    leave
    ret

.img_close:
    mov dword [img_dialog_result], 0
    mov rcx, [hWndImgDlg]
    call [DestroyWindow]
    mov qword [hWndImgDlg], 0
    xor eax, eax
    leave
    ret

.img_destroy:
    mov qword [hWndImgDlg], 0
    xor eax, eax
    leave
    ret


; =============================================================================
; ShowImagePropertiesDialog
; Interactive Microsoft Word 365 Image Properties & Text Wrapping Dialog (Win64 Native).
; =============================================================================
ShowImagePropertiesDialog:
    push rbp
    mov rbp, rsp
    sub rsp, 90h
    mov [rbp-08h], rbx
    mov [rbp-10h], r12
    mov [rbp-18h], r13
    mov [rbp-20h], rsi

    mov dword [img_dialog_result], 0

    ; 1. Disable main window for modal dialog behavior
    mov rcx, [hWnd]
    xor edx, edx
    call [EnableWindow]

    ; 2. Register window class if not already registered
    cmp dword [imgClassRegistered], 0
    jne .img_class_ready

    lea rdi, [wcexImg]
    xor eax, eax
    mov ecx, 80
    rep stosb

    mov dword [wcexImg], 80          ; cbSize
    mov dword [wcexImg+4], 3         ; CS_HREDRAW | CS_VREDRAW
    lea rax, [ImageDialogWndProc]
    mov qword [wcexImg+8], rax       ; lpfnWndProc
    mov rax, [hInst]
    mov qword [wcexImg+24], rax      ; hInstance
    mov rax, [hAppIcon]
    mov qword [wcexImg+32], rax      ; hIcon
    xor ecx, ecx
    mov edx, 32512                  ; IDC_ARROW
    call [LoadCursorA]
    mov qword [wcexImg+40], rax      ; hCursor
    mov rax, [hBrWhite]
    mov qword [wcexImg+48], rax      ; hbrBackground
    lea rax, [szImgDlgClass]
    mov qword [wcexImg+64], rax      ; lpszClassName
    mov rax, [hAppIconSm]
    mov qword [wcexImg+72], rax      ; hIconSm

    lea rcx, [wcexImg]
    call [RegisterClassExA]
    mov dword [imgClassRegistered], 1

.img_class_ready:
    ; 3. Center dialog relative to main window (w=560, h=440)
    lea rdx, [rbp-40h]
    mov rcx, [hWnd]
    call [GetWindowRect]

    mov eax, [rbp-38h]              ; rect.right
    sub eax, [rbp-40h]              ; rect.left
    sub eax, 560
    sar eax, 1
    add eax, [rbp-40h]
    cmp eax, 20
    jge @f
    mov eax, 20
@@:
    mov r12d, eax                   ; posX

    mov eax, [rbp-34h]              ; rect.bottom
    sub eax, [rbp-3Ch]              ; rect.top
    sub eax, 440
    sar eax, 1
    add eax, [rbp-3Ch]
    cmp eax, 20
    jge @f
    mov eax, 20
@@:
    mov r13d, eax                   ; posY

    ; 4. Create dialog window
    sub rsp, 60h
    mov ecx, 00010000h              ; WS_EX_CONTROLPARENT
    lea rdx, [szImgDlgClass]
    lea r8, [szImgDlgTitle]
    mov r9d, 90C80000h              ; WS_POPUP | WS_CAPTION | WS_SYSMENU | WS_VISIBLE
    movsxd rax, r12d
    mov [rsp+20h], rax              ; x
    movsxd rax, r13d
    mov [rsp+28h], rax              ; y
    mov qword [rsp+30h], 560        ; width
    mov qword [rsp+38h], 440        ; height
    mov rax, [hWnd]
    mov [rsp+40h], rax              ; hWndParent
    mov qword [rsp+48h], 0          ; hMenu
    mov rax, [hInst]
    mov [rsp+50h], rax
    mov qword [rsp+58h], 0
    call [CreateWindowExA]
    add rsp, 60h
    mov [hWndImgDlg], rax

    ; Set Unicode title
    lea rcx, [szImgDlgTitle]
    call Utf8ToWide
    mov rcx, [hWndImgDlg]
    lea rdx, [szWideTemp]
    call [SetWindowTextW]

    ; Set icons
    mov rcx, [hWndImgDlg]
    mov edx, WM_SETICON
    mov r8d, 1
    mov r9, [hAppIcon]
    call [SendMessageA]
    mov rcx, [hWndImgDlg]
    mov edx, WM_SETICON
    xor r8d, r8d
    mov r9, [hAppIconSm]
    call [SendMessageA]

    ; Format image info strings
    lea rcx, [szPicInfoFile]
    lea rdx, [fmt_img_info_file]
    lea r8, [szPicBaseName]
    call [sprintf]

    lea rcx, [szPicInfoDims]
    lea rdx, [fmt_img_info_dims]
    mov r8d, [picOrigW]
    mov r9d, [picOrigH]
    call [sprintf]

    ; --- Group 1: Image Information (Сведения об изображении) ---
    xor ecx, ecx
    lea rdx, [wszButtonClass]
    lea r8, [szImgGrpInfo]
    mov r9d, 50000007h              ; WS_CHILD | WS_VISIBLE | BS_GROUPBOX
    mov dword [rsp+20h], 16
    mov dword [rsp+28h], 10
    mov dword [rsp+30h], 515
    mov dword [rsp+38h], 68
    mov rax, [hWndImgDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], 5201
    call CreateCtrlExUtf8
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontBold]
    mov r9d, 1
    call [SendMessageA]

    xor ecx, ecx
    lea rdx, [wszStaticClass]
    lea r8, [szPicInfoFile]
    mov r9d, 50000000h
    mov dword [rsp+20h], 32
    mov dword [rsp+28h], 28
    mov dword [rsp+30h], 480
    mov dword [rsp+38h], 18
    mov rax, [hWndImgDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], 5202
    call CreateCtrlExUtf8
    mov [hImgStaticFile], rax
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    xor ecx, ecx
    lea rdx, [wszStaticClass]
    lea r8, [szPicInfoDims]
    mov r9d, 50000000h
    mov dword [rsp+20h], 32
    mov dword [rsp+28h], 48
    mov dword [rsp+30h], 480
    mov dword [rsp+38h], 18
    mov rax, [hWndImgDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], 5203
    call CreateCtrlExUtf8
    mov [hImgStaticDims], rax
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    ; --- Group 2: Text Wrapping Style (Стиль обтекания текстом) ---
    xor ecx, ecx
    lea rdx, [wszButtonClass]
    lea r8, [szImgGrpWrap]
    mov r9d, 50000007h
    mov dword [rsp+20h], 16
    mov dword [rsp+28h], 86
    mov dword [rsp+30h], 515
    mov dword [rsp+38h], 65
    mov rax, [hWndImgDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], 5210
    call CreateCtrlExUtf8
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontBold]
    mov r9d, 1
    call [SendMessageA]

    xor ecx, ecx
    lea rdx, [wszComboClass]
    xor r8, r8
    mov r9d, 50200003h              ; WS_CHILD | WS_VISIBLE | WS_VSCROLL | CBS_DROPDOWNLIST
    mov dword [rsp+20h], 32
    mov dword [rsp+28h], 110
    mov dword [rsp+30h], 480
    mov dword [rsp+38h], 180
    mov rax, [hWndImgDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], 5211
    call CreateCtrlExUtf8
    mov [hImgCbWrap], rax
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    ; Populate 6 Text Wrapping Modes
    mov rcx, [hImgCbWrap]
    lea rdx, [szImgWrap0]
    call ComboAddUtf8
    mov rcx, [hImgCbWrap]
    lea rdx, [szImgWrap1]
    call ComboAddUtf8
    mov rcx, [hImgCbWrap]
    lea rdx, [szImgWrap2]
    call ComboAddUtf8
    mov rcx, [hImgCbWrap]
    lea rdx, [szImgWrap3]
    call ComboAddUtf8
    mov rcx, [hImgCbWrap]
    lea rdx, [szImgWrap4]
    call ComboAddUtf8
    mov rcx, [hImgCbWrap]
    lea rdx, [szImgWrap5]
    call ComboAddUtf8

    mov rcx, [hImgCbWrap]
    mov edx, CB_SETCURSEL
    mov r8d, [img_cur_wrapping]
    xor r9d, r9d
    call [SendMessageA]

    ; --- Group 3: Alignment (Выравнивание на странице) ---
    xor ecx, ecx
    lea rdx, [wszButtonClass]
    lea r8, [szImgGrpAlign]
    mov r9d, 50000007h
    mov dword [rsp+20h], 16
    mov dword [rsp+28h], 160
    mov dword [rsp+30h], 245
    mov dword [rsp+38h], 65
    mov rax, [hWndImgDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], 5220
    call CreateCtrlExUtf8
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontBold]
    mov r9d, 1
    call [SendMessageA]

    xor ecx, ecx
    lea rdx, [wszComboClass]
    xor r8, r8
    mov r9d, 50200003h
    mov dword [rsp+20h], 32
    mov dword [rsp+28h], 186
    mov dword [rsp+30h], 215
    mov dword [rsp+38h], 120
    mov rax, [hWndImgDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], 5221
    call CreateCtrlExUtf8
    mov [hImgCbAlign], rax
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    mov rcx, [hImgCbAlign]
    lea rdx, [szImgAlign0]
    call ComboAddUtf8
    mov rcx, [hImgCbAlign]
    lea rdx, [szImgAlign1]
    call ComboAddUtf8
    mov rcx, [hImgCbAlign]
    lea rdx, [szImgAlign2]
    call ComboAddUtf8

    mov rcx, [hImgCbAlign]
    mov edx, CB_SETCURSEL
    mov r8d, [img_cur_align]
    xor r9d, r9d
    call [SendMessageA]

    ; --- Group 4: Dimensions (Размеры в документе) ---
    xor ecx, ecx
    lea rdx, [wszButtonClass]
    lea r8, [szImgGrpSize]
    mov r9d, 50000007h
    mov dword [rsp+20h], 275
    mov dword [rsp+28h], 160
    mov dword [rsp+30h], 256
    mov dword [rsp+38h], 65
    mov rax, [hWndImgDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], 5230
    call CreateCtrlExUtf8
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontBold]
    mov r9d, 1
    call [SendMessageA]

    ; Width label & edit
    xor ecx, ecx
    lea rdx, [wszStaticClass]
    lea r8, [szImgLblW]
    mov r9d, 50000000h
    mov dword [rsp+20h], 288
    mov dword [rsp+28h], 188
    mov dword [rsp+30h], 55
    mov dword [rsp+38h], 18
    mov rax, [hWndImgDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], 5231
    call CreateCtrlExUtf8
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    xor ecx, ecx
    lea rdx, [wszEditClass]
    xor r8, r8
    mov r9d, 50802000h              ; WS_CHILD | WS_VISIBLE | WS_BORDER | ES_NUMBER
    mov dword [rsp+20h], 345
    mov dword [rsp+28h], 186
    mov dword [rsp+30h], 50
    mov dword [rsp+38h], 22
    mov rax, [hWndImgDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], 5232
    call CreateCtrlExUtf8
    mov [hImgEditW], rax
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    ; Height label & edit
    xor ecx, ecx
    lea rdx, [wszStaticClass]
    lea r8, [szImgLblH]
    mov r9d, 50000000h
    mov dword [rsp+20h], 408
    mov dword [rsp+28h], 188
    mov dword [rsp+30h], 55
    mov dword [rsp+38h], 18
    mov rax, [hWndImgDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], 5233
    call CreateCtrlExUtf8
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    xor ecx, ecx
    lea rdx, [wszEditClass]
    xor r8, r8
    mov r9d, 50802000h              ; WS_CHILD | WS_VISIBLE | WS_BORDER | ES_NUMBER
    mov dword [rsp+20h], 465
    mov dword [rsp+28h], 186
    mov dword [rsp+30h], 50
    mov dword [rsp+38h], 22
    mov rax, [hWndImgDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], 5234
    call CreateCtrlExUtf8
    mov [hImgEditH], rax
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    ; Populate W and H edits
    lea rcx, [szImgDimBuf]
    lea rdx, [fmt_int_d]
    mov r8d, [picCurW]
    call [sprintf]
    mov rcx, [hImgEditW]
    lea rdx, [szImgDimBuf]
    call [SetWindowTextA]

    lea rcx, [szImgDimBuf]
    lea rdx, [fmt_int_d]
    mov r8d, [picCurH]
    call [sprintf]
    mov rcx, [hImgEditH]
    lea rdx, [szImgDimBuf]
    call [SetWindowTextA]

    ; --- Group 5: Caption (Подпись к рисунку) ---
    xor ecx, ecx
    lea rdx, [wszButtonClass]
    lea r8, [szImgGrpCaption]
    mov r9d, 50000007h
    mov dword [rsp+20h], 16
    mov dword [rsp+28h], 234
    mov dword [rsp+30h], 515
    mov dword [rsp+38h], 65
    mov rax, [hWndImgDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], 5240
    call CreateCtrlExUtf8
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontBold]
    mov r9d, 1
    call [SendMessageA]

    xor ecx, ecx
    lea rdx, [wszEditClass]
    xor r8, r8
    mov r9d, 50800080h              ; WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL
    mov dword [rsp+20h], 32
    mov dword [rsp+28h], 258
    mov dword [rsp+30h], 480
    mov dword [rsp+38h], 24
    mov rax, [hWndImgDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], 5241
    call CreateCtrlExUtf8
    mov [hImgEditCaption], rax
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    lea rcx, [szImgCaptionBuf]
    call Utf8ToWide
    mov rcx, [hImgEditCaption]
    mov edx, WM_SETTEXT
    xor r8d, r8d
    lea r9, [szWideTemp]
    call [SendMessageW]

    ; --- Action Buttons ---
    ; [ Вставить рисунок ] (ID = 1)
    xor ecx, ecx
    lea rdx, [wszButtonClass]
    lea r8, [szImgBtnOkText]
    mov r9d, 50000001h              ; WS_CHILD | WS_VISIBLE | BS_DEFPUSHBUTTON
    mov dword [rsp+20h], 210
    mov dword [rsp+28h], 318
    mov dword [rsp+30h], 180
    mov dword [rsp+38h], 32
    mov rax, [hWndImgDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], 1          ; IDOK
    call CreateCtrlExUtf8
    mov [hImgBtnOk], rax
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontBold]
    mov r9d, 1
    call [SendMessageA]

    ; [ Отмена ] (ID = 2)
    xor ecx, ecx
    lea rdx, [wszButtonClass]
    lea r8, [szImgBtnCancelText]
    mov r9d, 50000000h              ; WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON
    mov dword [rsp+20h], 405
    mov dword [rsp+28h], 318
    mov dword [rsp+30h], 125
    mov dword [rsp+38h], 32
    mov rax, [hWndImgDlg]
    mov [rsp+40h], rax
    mov qword [rsp+48h], 2          ; IDCANCEL
    call CreateCtrlExUtf8
    mov [hImgBtnCancel], rax
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    ; 5. Modal loop
.img_modal_loop:
    lea rcx, [msgbuf]
    xor edx, edx
    xor r8d, r8d
    xor r9d, r9d
    call [GetMessageA]
    test eax, eax
    jle .img_modal_end

    lea rcx, [msgbuf]
    call [TranslateMessage]
    lea rcx, [msgbuf]
    call [DispatchMessageA]

    cmp qword [hWndImgDlg], 0
    jne .img_modal_loop

.img_modal_end:
    ; 6. Re-enable main window
    mov rcx, [hWnd]
    mov edx, 1
    call [EnableWindow]
    mov rcx, [hWnd]
    call [SetForegroundWindow]
    mov rcx, [hEditor]
    call [SetFocus]

    mov rbx, [rbp-08h]
    mov r12, [rbp-10h]
    mov r13, [rbp-18h]
    mov rsi, [rbp-20h]
    leave
    ret


