; ============================================================================
; Excel Viewer Pro — File I/O, Multi-Sheets & Status Bar
; ============================================================================



; =============================================================================
; Build Bottom Sheet Tabs & Status Bar
; =============================================================================
BuildSheetTabsAndStatus:
    push rbp
    mov rbp, rsp
    sub rsp, 60h

    ; Sheet Tabs Control
    xor ecx, ecx
    lea rdx, [tab_class]
    xor r8, r8
    mov r9d, WS_CHILD or WS_VISIBLE
    mov dword [rsp+20h], 6
    mov dword [rsp+28h], 728
    mov dword [rsp+30h], 1254
    mov dword [rsp+38h], 28
    mov rax, [hWnd]
    mov qword [rsp+40h], rax
    mov qword [rsp+48h], ID_SHEET_TABS
    mov rax, [hInst]
    mov qword [rsp+50h], rax
    mov qword [rsp+58h], 0
    call [CreateWindowExA]
    mov [hSheetTabs], rax
    mov rcx, rax
    mov edx, WM_SETFONT
    mov r8, [hFontUI]
    mov r9d, 1
    call [SendMessageA]

    ; Add Sheets
    lea rdi, [tcitem]
    xor eax, eax
    mov ecx, 48
    rep stosb
    mov dword [tcitem], TCIF_TEXT

    lea rax, [tab_sh1_txt]
    mov qword [tcitem+16], rax
    mov rcx, [hSheetTabs]
    mov edx, TCM_INSERTITEMA
    mov r8d, 0
    lea r9, [tcitem]
    call [SendMessageA]

    lea rax, [tab_sh2_txt]
    mov qword [tcitem+16], rax
    mov rcx, [hSheetTabs]
    mov edx, TCM_INSERTITEMA
    mov r8d, 1
    lea r9, [tcitem]
    call [SendMessageA]

    lea rax, [tab_sh3_txt]
    mov qword [tcitem+16], rax
    mov rcx, [hSheetTabs]
    mov edx, TCM_INSERTITEMA
    mov r8d, 2
    lea r9, [tcitem]
    call [SendMessageA]

    lea rax, [tab_sh_add_txt]
    mov qword [tcitem+16], rax
    mov rcx, [hSheetTabs]
    mov edx, TCM_INSERTITEMA
    mov r8d, 3
    lea r9, [tcitem]
    call [SendMessageA]

    ; Status Bar
    xor ecx, ecx
    lea rdx, [statusbar_class]
    xor r8, r8
    mov r9d, WS_CHILD or WS_VISIBLE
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
    mov r8d, 0
    lea r9, [sb_ready_txt]
    call [SendMessageA]

    mov rcx, [hStatusBar]
    mov edx, SB_SETTEXTA
    mov r8d, 1
    lea r9, [sb_cell_txt]
    call [SendMessageA]

    mov rcx, [hStatusBar]
    mov edx, SB_SETTEXTA
    mov r8d, 2
    lea r9, [sb_stats_fmt]
    call [SendMessageA]

    mov rcx, [hStatusBar]
    mov edx, SB_SETTEXTA
    mov r8d, 3
    lea r9, [sb_zoom_txt]
    call [SendMessageA]

    lea rcx, [szTemp]
    lea rdx, [sb_dim_fmt]
    mov r8d, [total_rows]
    call [sprintf]

    mov rcx, [hStatusBar]
    mov edx, SB_SETTEXTA
    mov r8d, 4
    lea r9, [szTemp]
    call [SendMessageA]

    leave
    ret


; =============================================================================
; Update Real-time SIMD Status Bar Stats (SUM, AVG, COUNT)
; =============================================================================
UpdateStatusStats:
    push rbp
    mov rbp, rsp
    sub rsp, 90h
    mov [rbp-08h], rbx
    mov [rbp-10h], rsi
    mov [rbp-18h], rdi
    mov [rbp-20h], r12
    mov [rbp-28h], r13

    ; Local variables strictly in [rbp-30h] .. [rbp-48h]
    ; Outgoing calls use [rsp]..[rsp+28h] = [rbp-90h]..[rbp-68h]
    xor rax, rax
    mov [rbp-30h], rax       ; sum = 0.0 (qword)
    xor ebx, ebx            ; count = 0

    ; Compute min_row, max_row, min_col, max_col
    mov eax, [sel_start_row]
    mov edx, [sel_end_row]
    cmp eax, edx
    jle @f
    xchg eax, edx
@@:
    mov r12d, eax           ; r12d = min_row
    mov [rbp-38h], edx      ; [rbp-38h] = max_row

    mov eax, [sel_start_col]
    mov edx, [sel_end_col]
    cmp eax, edx
    jle @f
    xchg eax, edx
@@:
    mov [rbp-40h], eax      ; [rbp-40h] = min_col
    mov [rbp-48h], edx      ; [rbp-48h] = max_col

.row_loop:
    cmp r12d, [rbp-38h]
    jg .stats_done

    mov r13d, [rbp-40h]
.col_loop:
    cmp r13d, [rbp-48h]
    jg .next_row

    ; Get cell text
    mov dword [lvitem], LVIF_TEXT
    mov dword [lvitem+4], r12d
    mov dword [lvitem+8], r13d
    lea rax, [szCellVal]
    mov qword [lvitem+24], rax
    mov dword [lvitem+32], 1000
    mov rcx, [hGrid]
    mov edx, LVM_GETITEMTEXTA
    mov r8d, r12d
    lea r9, [lvitem]
    call [SendMessageA]
    test eax, eax
    jz .next_col

    ; Parse number with strtod
    lea rcx, [szCellVal]
    xor edx, edx
    call [strtod]
    xorpd xmm1, xmm1
    ucomisd xmm0, xmm1
    jp .is_num
    jne .is_num
    cmp byte [szCellVal], '0'
    jne .next_col

.is_num:
    inc ebx
    movsd xmm2, [rbp-30h]
    addsd xmm2, xmm0
    movsd [rbp-30h], xmm2

.next_col:
    inc r13d
    jmp .col_loop

.next_row:
    inc r12d
    jmp .row_loop

.stats_done:
    movsd xmm0, [rbp-30h]   ; SUM

    ; AVG
    xorpd xmm1, xmm1
    test ebx, ebx
    jz .set_avg
    cvtsi2sd xmm2, ebx
    movsd xmm1, xmm0
    divsd xmm1, xmm2
.set_avg:

    ; Format: SUM: %.2f | AVG: %.2f | COUNT: %d
    lea rcx, [szBuffer]
    lea rdx, [sb_stats_fmt]
    movq r8, xmm0
    movq r9, xmm1
    mov [rsp+20h], rbx
    call [sprintf]

    mov rcx, [hStatusBar]
    mov edx, SB_SETTEXTA
    mov r8d, 2
    lea r9, [szBuffer]
    call [SendMessageA]

    mov rbx, [rbp-08h]
    mov rsi, [rbp-10h]
    mov rdi, [rbp-18h]
    mov r12, [rbp-20h]
    mov r13, [rbp-28h]
    leave
    ret


; =============================================================================
; Action: Load Demo Worksheet Data
; =============================================================================
LoadDemoData:
    push rbp
    mov rbp, rsp
    sub rsp, 60h

    ; Row 0
    mov r8d, 0
    mov r9d, 1
    lea rax, [d1_A]
    call SetCellVal
    mov r8d, 0
    mov r9d, 2
    lea rax, [d1_B]
    call SetCellVal
    mov r8d, 0
    mov r9d, 3
    lea rax, [d1_C]
    call SetCellVal
    mov r8d, 0
    mov r9d, 4
    lea rax, [d1_D]
    call SetCellVal

    ; Row 1
    mov r8d, 1
    mov r9d, 1
    lea rax, [d2_A]
    call SetCellVal
    mov r8d, 1
    mov r9d, 2
    lea rax, [d2_B]
    call SetCellVal
    mov r8d, 1
    mov r9d, 3
    lea rax, [d2_C]
    call SetCellVal
    mov r8d, 1
    mov r9d, 4
    lea rax, [d2_D]
    call SetCellVal

    ; Row 2
    mov r8d, 2
    mov r9d, 1
    lea rax, [d3_A]
    call SetCellVal
    mov r8d, 2
    mov r9d, 2
    lea rax, [d3_B]
    call SetCellVal
    mov r8d, 2
    mov r9d, 3
    lea rax, [d3_C]
    call SetCellVal
    mov r8d, 2
    mov r9d, 4
    lea rax, [d3_D]
    call SetCellVal

    ; Row 3 (Total Revenue)
    mov r8d, 3
    mov r9d, 1
    lea rax, [d4_A]
    call SetCellVal
    mov r8d, 3
    mov r9d, 2
    lea rax, [d4_B]
    call SetCellVal
    mov r8d, 3
    mov r9d, 3
    lea rax, [d4_C]
    call SetCellVal
    mov r8d, 3
    mov r9d, 4
    lea rax, [d4_D]
    call SetCellVal

    ; Row 4 (R&D)
    mov r8d, 4
    mov r9d, 1
    lea rax, [d5_A]
    call SetCellVal
    mov r8d, 4
    mov r9d, 2
    lea rax, [d5_B]
    call SetCellVal
    mov r8d, 4
    mov r9d, 3
    lea rax, [d5_C]
    call SetCellVal
    mov r8d, 4
    mov r9d, 4
    lea rax, [d5_D]
    call SetCellVal

    ; Row 5 (Net Profit)
    mov r8d, 5
    mov r9d, 1
    lea rax, [d6_A]
    call SetCellVal
    mov r8d, 5
    mov r9d, 2
    lea rax, [d6_B]
    call SetCellVal
    mov r8d, 5
    mov r9d, 3
    lea rax, [d6_C]
    call SetCellVal
    mov r8d, 5
    mov r9d, 4
    lea rax, [d6_D]
    call SetCellVal

    call UpdateStatusStats

    mov rcx, [hWnd]
    lea rdx, [open_demo_msg]
    lea r8, [wnd_title]
    xor r9d, r9d
    call [MessageBoxA]

    call SaveActiveSheetToBuffer
    leave
    ret

SetCellVal:
    push rbp
    mov rbp, rsp
    sub rsp, 40h
    mov dword [lvitem], LVIF_TEXT
    mov dword [lvitem+4], r8d
    mov dword [lvitem+8], r9d
    mov qword [lvitem+24], rax
    mov rcx, [hGrid]
    mov edx, LVM_SETITEMTEXTA
    lea r9, [lvitem]
    call [SendMessageA]
    leave
    ret

; =============================================================================
; Multi-Sheet Cell Persistence: Save & Load active sheet buffer
; =============================================================================
SaveActiveSheetToBuffer:
    push rbp
    mov rbp, rsp
    sub rsp, 60h
    mov [rbp-8], rbx
    mov [rbp-16], r12
    mov [rbp-24], r13
    mov [rbp-32], r14
    mov [rbp-40], r15

    mov r12d, [cur_sheet]
    cmp r12d, 15
    ja .save_done

    xor r13d, r13d          ; row = 0..29
.save_row_loop:
    cmp r13d, [total_rows]
    jge .save_done
    cmp r13d, 30
    jge .save_done

    mov r14d, 1             ; col = 1..10
.save_col_loop:
    cmp r14d, 10
    jg .save_next_row

    ; Get cell text from ListView
    mov dword [lvitem], LVIF_TEXT
    mov dword [lvitem+4], r13d
    mov dword [lvitem+8], r14d
    lea rax, [szCellVal]
    mov qword [lvitem+24], rax
    mov dword [lvitem+32], 120
    mov rcx, [hGrid]
    mov edx, LVM_GETITEMTEXTA
    mov r8d, r13d
    lea r9, [lvitem]
    call [SendMessageA]

    ; Compute offset: ((sheet * 30 + row) * 11 + col) * 128
    mov eax, r12d
    imul eax, 30
    add eax, r13d
    imul eax, 11
    add eax, r14d
    shl rax, 7
    lea rdi, [sheet_cells + rax]
    lea rsi, [szCellVal]
    mov ecx, 127
.copy_c:
    lodsb
    stosb
    test al, al
    jz .copy_end
    dec ecx
    jnz .copy_c
    mov byte [rdi], 0
.copy_end:

    inc r14d
    jmp .save_col_loop

.save_next_row:
    inc r13d
    jmp .save_row_loop

.save_done:
    mov rbx, [rbp-8]
    mov r12, [rbp-16]
    mov r13, [rbp-24]
    mov r14, [rbp-32]
    mov r15, [rbp-40]
    leave
    ret

LoadSheetFromBuffer:
    push rbp
    mov rbp, rsp
    sub rsp, 60h
    mov [rbp-8], rbx
    mov [rbp-16], r12
    mov [rbp-24], r13
    mov [rbp-32], r14
    mov [rbp-40], r15

    mov r12d, [cur_sheet]
    cmp r12d, 15
    ja .load_done

    xor r13d, r13d          ; row = 0..29
.load_row_loop:
    cmp r13d, [total_rows]
    jge .load_finish
    cmp r13d, 30
    jge .load_finish

    mov r14d, 1             ; col = 1..10
.load_col_loop:
    cmp r14d, 10
    jg .load_next_row

    ; Compute offset: ((sheet * 30 + row) * 11 + col) * 128
    mov eax, r12d
    imul eax, 30
    add eax, r13d
    imul eax, 11
    add eax, r14d
    shl rax, 7
    lea rax, [sheet_cells + rax]

    mov dword [lvitem], LVIF_TEXT
    mov dword [lvitem+4], r13d
    mov dword [lvitem+8], r14d
    mov qword [lvitem+24], rax
    mov rcx, [hGrid]
    mov edx, LVM_SETITEMTEXTA
    mov r8d, r13d
    lea r9, [lvitem]
    call [SendMessageA]

    inc r14d
    jmp .load_col_loop

.load_next_row:
    inc r13d
    jmp .load_row_loop

.load_finish:
    call RenumberGridRows
    call UpdateStatusStats

    ; Update Formula Bar with active cell content in this sheet
    mov dword [lvitem], LVIF_TEXT
    mov eax, [cur_row]
    mov dword [lvitem+4], eax
    mov eax, [cur_col]
    mov dword [lvitem+8], eax
    lea rax, [szCellVal]
    mov qword [lvitem+24], rax
    mov dword [lvitem+32], 1000
    mov rcx, [hGrid]
    mov edx, LVM_GETITEMTEXTA
    mov r8d, [cur_row]
    lea r9, [lvitem]
    call [SendMessageA]

    ; Check if active cell has a formula
    mov ecx, [cur_row]
    mov edx, [cur_col]
    call GetCellFormula
    test rax, rax
    jz .use_cell_text_buf
    mov rcx, [hFormulaEdit]
    mov rdx, rax
    call [SetWindowTextA]
    jmp .load_done

.use_cell_text_buf:
    mov rcx, [hFormulaEdit]
    lea rdx, [szCellVal]
    call [SetWindowTextA]

.load_done:
    mov rbx, [rbp-8]
    mov r12, [rbp-16]
    mov r13, [rbp-24]
    mov r14, [rbp-32]
    mov r15, [rbp-40]
    leave
    ret

LoadSheetData:
    jmp LoadSheetFromBuffer


; =============================================================================
; Action: Real CSV File Open and Save
; =============================================================================
DoFileOpen:
    push rbp
    mov rbp, rsp
    sub rsp, 80h
    mov [rbp-8], rbx
    mov [rbp-16], rsi
    mov [rbp-24], rdi
    mov [rbp-32], r12
    mov [rbp-40], r13

    mov byte [szFileName], 0

    lea rdi, [ofn]
    xor eax, eax
    mov ecx, 152
    rep stosb

    mov dword [ofn], 152
    mov rax, [hWnd]
    mov qword [ofn+8], rax
    lea rax, [csv_filter]
    mov qword [ofn+24], rax
    lea rax, [szFileName]
    mov qword [ofn+48], rax
    mov dword [ofn+56], 512
    lea rax, [ofn_title_open]
    mov qword [ofn+88], rax
    mov dword [ofn+96], 00001808h ; OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR
    lea rax, [def_ext_csv]
    mov qword [ofn+104], rax

    lea rcx, [ofn]
    call [GetOpenFileNameA]
    test eax, eax
    jz .open_cancelled

    mov rbx, [rbp-8]
    mov rsi, [rbp-16]
    mov rdi, [rbp-24]
    mov r12, [rbp-32]
    mov r13, [rbp-40]
    leave
    jmp DoFileOpenDirect

.open_cancelled:
    mov rbx, [rbp-8]
    mov rsi, [rbp-16]
    mov rdi, [rbp-24]
    mov r12, [rbp-32]
    mov r13, [rbp-40]
CopyStrHelper:
.csh_loop:
    lodsb
    stosb
    test al, al
    jnz .csh_loop
    ret

CleanupTempFiles:
    push rbp
    mov rbp, rsp
    sub rsp, 40h
    mov [rbp-8], rbx

    cmp byte [is_temp_file], 1
    jne .clean_done

    lea rcx, [szTempCsv]
    call [remove]
    lea rcx, [szTempStyle]
    call [remove]
    lea rcx, [szTempFormula]
    call [remove]
    lea rcx, [szTempSheets]
    call [remove]

    xor ebx, ebx
.clean_loop:
    inc ebx
    cmp ebx, 16
    jge .clean_done

    lea rcx, [szCurCsvPath]
    lea rdx, [fmt_sheet_csv]
    lea r8, [szTempCsv]
    mov r9d, ebx
    call [sprintf]
    lea rcx, [szCurCsvPath]
    call [remove]

    lea rcx, [szCurStylePath]
    lea rdx, [fmt_sheet_style]
    lea r8, [szTempStyle]
    mov r9d, ebx
    call [sprintf]
    lea rcx, [szCurStylePath]
    call [remove]

    lea rcx, [szCurFormulaPath]
    lea rdx, [fmt_sheet_formula]
    lea r8, [szTempCsv]
    mov r9d, ebx
    call [sprintf]
    lea rcx, [szCurFormulaPath]
    call [remove]

    jmp .clean_loop

.clean_done:
    mov rbx, [rbp-8]
    leave
    ret

SetupSheetTabsFromManifest:
    push rbp
    mov rbp, rsp
    sub rsp, 40h
    mov [rbp-8], rbx
    mov [rbp-16], r14

    ; Check if szTempSheets exists
    lea rcx, [szTempSheets]
    lea rdx, [fmt_temp_sheets]
    lea r8, [szTempCsv]
    call [sprintf]

    lea rcx, [szTempSheets]
    lea rdx, [mode_rb]
    call [fopen]
    test rax, rax
    jz .sstm_no_manifest
    mov r14, rax

    ; Read magic and count (8 bytes)
    sub rsp, 40h
    lea rcx, [rsp+20h]
    mov edx, 1
    mov r8d, 8
    mov r9, r14
    call [fread]
    cmp eax, 8
    jne .sstm_close_err
    cmp dword [rsp+20h], 53544C58h ; 'XLTS'
    jne .sstm_close_err
    mov eax, dword [rsp+24h]
    add rsp, 40h
    cmp eax, 0
    jle .sstm_close_err
    cmp eax, 16
    jle @f
    mov eax, 16
@@:
    mov [sheet_count], eax

    ; Delete all existing tabs in hSheetTabs (TCM_DELETEALLITEMS = 1309h)
    mov rcx, [hSheetTabs]
    mov edx, 1309h
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]

    xor ebx, ebx
.sstm_tab_loop:
    cmp ebx, [sheet_count]
    jge .sstm_tabs_done

    mov eax, ebx
    shl eax, 7 ; ebx * 128
    lea rsi, [g_sheet_names + rax]

    sub rsp, 40h
    mov rcx, rsi
    mov edx, 1
    mov r8d, 128
    mov r9, r14
    call [fread]
    add rsp, 40h

    ; Insert tab in hSheetTabs
    lea rdi, [tcitem]
    xor eax, eax
    mov ecx, 48
    rep stosb
    mov dword [tcitem], TCIF_TEXT
    mov qword [tcitem+16], rsi
    mov rcx, [hSheetTabs]
    mov edx, TCM_INSERTITEMA
    mov r8d, ebx
    lea r9, [tcitem]
    call [SendMessageA]

    inc ebx
    jmp .sstm_tab_loop

.sstm_tabs_done:
    ; Append [+] tab
    lea rdi, [tcitem]
    xor eax, eax
    mov ecx, 48
    rep stosb
    mov dword [tcitem], TCIF_TEXT
    lea rax, [tab_sh_add_txt]
    mov qword [tcitem+16], rax
    mov rcx, [hSheetTabs]
    mov edx, TCM_INSERTITEMA
    mov r8d, [sheet_count]
    lea r9, [tcitem]
    call [SendMessageA]

    ; Select tab 0
    mov rcx, [hSheetTabs]
    mov edx, TCM_SETCURSEL
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]
    mov dword [cur_sheet], 0

    mov rcx, r14
    call [fclose]
    jmp .sstm_ret

.sstm_close_err:
    add rsp, 40h
    mov rcx, r14
    call [fclose]

.sstm_no_manifest:
    ; Update first tab text to loaded filename
    lea rsi, [szFileName]
    mov r8, rsi
.find_fn_base_sstm:
    lodsb
    test al, al
    jz .got_fn_base_sstm
    cmp al, '\'
    cmove r8, rsi
    cmp al, '/'
    cmove r8, rsi
    jmp .find_fn_base_sstm
.got_fn_base_sstm:
    lea rdi, [tcitem]
    xor eax, eax
    mov ecx, 48
    rep stosb
    mov dword [tcitem], TCIF_TEXT
    mov qword [tcitem+16], r8
    mov rcx, [hSheetTabs]
    mov edx, 1306h ; TCM_SETITEMA
    xor r8d, r8d
    lea r9, [tcitem]
    call [SendMessageA]

.sstm_ret:
    mov rbx, [rbp-8]
    mov r14, [rbp-16]
    leave
    ret

DoLoadSheetByIndex:
    push rbp
    mov rbp, rsp
    sub rsp, 80h
    mov [rbp-8], rbx
    mov [rbp-16], rsi
    mov [rbp-24], rdi
    mov [rbp-32], r12
    mov [rbp-40], r13
    mov [rbp-48], r14
    mov [rbp-56], r15

    mov ebx, ecx ; ebx = sheet_idx (0, 1, 2, ...)

    cmp byte [is_temp_file], 1
    je .dls_temp_paths

    ; Non-temp (plain CSV):
    lea rsi, [szFileName]
    lea rdi, [szCurCsvPath]
    call CopyStrHelper
    mov byte [szCurStylePath], 0
    mov byte [szCurFormulaPath], 0
    jmp .dls_open_csv

.dls_temp_paths:
    test ebx, ebx
    jnz .dls_idx_gt0

    ; Sheet 0:
    lea rsi, [szTempCsv]
    lea rdi, [szCurCsvPath]
    call CopyStrHelper

    lea rsi, [szTempStyle]
    lea rdi, [szCurStylePath]
    call CopyStrHelper

    lea rcx, [szCurFormulaPath]
    lea rdx, [fmt_temp_formula]
    lea r8, [szTempCsv]
    call [sprintf]

    lea rcx, [szCurMetaPath]
    lea rdx, [fmt_temp_meta]
    lea r8, [szTempCsv]
    call [sprintf]
    jmp .dls_open_csv

.dls_idx_gt0:
    lea rcx, [szCurCsvPath]
    lea rdx, [fmt_sheet_csv]
    lea r8, [szTempCsv]
    mov r9d, ebx
    call [sprintf]

    lea rcx, [szCurStylePath]
    lea rdx, [fmt_sheet_style]
    lea r8, [szTempStyle]
    mov r9d, ebx
    call [sprintf]

    lea rcx, [szCurFormulaPath]
    lea rdx, [fmt_sheet_formula]
    lea r8, [szTempCsv]
    mov r9d, ebx
    call [sprintf]

    lea rcx, [szCurMetaPath]
    lea rdx, [fmt_sheet_meta]
    lea r8, [szTempCsv]
    mov r9d, ebx
    call [sprintf]

.dls_open_csv:
    lea rcx, [szCurCsvPath]
    lea rdx, [mode_r]
    call [fopen]
    test rax, rax
    jz .dls_done
    mov r12, rax ; r12 = CSV file handle

    ; 1. Clear styles table
    mov rdi, [pCellStyleTable]
    test rdi, rdi
    jz .dls_skip_st
    mov rcx, 10000 * 32 * 2
    xor eax, eax
    rep stosq
.dls_skip_st:

    ; 2. Clear formulas table and recreate heap
    mov rdi, [pCellFormulaTable]
    test rdi, rdi
    jz .dls_skip_fm
    mov rcx, 10000 * 32
    xor eax, eax
    rep stosq

    mov rcx, [hFormulaHeap]
    test rcx, rcx
    jz @f
    call [HeapDestroy]
@@:
    xor ecx, ecx
    xor edx, edx
    xor r8d, r8d
    call [HeapCreate]
    mov [hFormulaHeap], rax
.dls_skip_fm:

    ; 3. Load companion style file
    cmp byte [szCurStylePath], 0
    je .dls_style_done

    lea rcx, [szCurStylePath]
    lea rdx, [mode_rb]
    call [fopen]
    test rax, rax
    jz .dls_style_done
    mov r15, rax ; style handle

    sub rsp, 40h
    lea rcx, [rsp+20h]
    mov edx, 1
    mov r8d, 8
    mov r9, r15
    call [fread]
    cmp eax, 8
    jne .dls_close_st_hdr
    cmp dword [rsp+20h], 53534C58h ; 'XLSS'
    jne .dls_close_st_hdr
    mov r14d, dword [rsp+24h]
    add rsp, 40h

.dls_read_st_rec:
    test r14d, r14d
    jz .dls_close_st_done
    sub rsp, 40h
    lea rcx, [rsp+20h]
    mov edx, 1
    mov r8d, 12
    mov r9, r15
    call [fread]
    cmp eax, 12
    jne .dls_close_st_err

    movzx r8d, word [rsp+20h]    ; row
    movzx r9d, byte [rsp+22h]   ; col
    movzx r10d, byte [rsp+23h]  ; flags
    mov eax, dword [rsp+24h]    ; clrBk
    mov edx, dword [rsp+28h]    ; clrFg
    add rsp, 40h

    cmp r8d, 10000
    jae .dls_next_st_rec
    cmp r9d, 32
    jae .dls_next_st_rec

    mov ecx, r8d
    shl ecx, 5
    add ecx, r9d
    shl rcx, 4
    add rcx, [pCellStyleTable]

    mov dword [rcx], eax
    mov dword [rcx+4], edx
    mov dword [rcx+8], r10d

.dls_next_st_rec:
    dec r14d
    jmp .dls_read_st_rec

.dls_close_st_err:
    add rsp, 40h
    jmp .dls_close_st_done
.dls_close_st_hdr:
    add rsp, 40h
.dls_close_st_done:
    mov rcx, r15
    call [fclose]

.dls_style_done:

    ; 4. Load companion formula file
    cmp byte [szCurFormulaPath], 0
    je .dls_formula_done

    lea rcx, [szCurFormulaPath]
    lea rdx, [mode_rb]
    call [fopen]
    test rax, rax
    jz .dls_formula_done
    mov r15, rax

    sub rsp, 40h
    lea rcx, [rsp+20h]
    mov edx, 1
    mov r8d, 8
    mov r9, r15
    call [fread]
    cmp eax, 8
    jne .dls_close_fm_hdr
    cmp dword [rsp+20h], 46534C58h ; 'XLSF'
    jne .dls_close_fm_hdr
    mov r14d, dword [rsp+24h]
    add rsp, 40h

.dls_read_fm_rec:
    test r14d, r14d
    jz .dls_close_fm_done
    sub rsp, 280h
    lea rcx, [rsp+20h]
    mov edx, 1
    mov r8d, 260
    mov r9, r15
    call [fread]
    cmp eax, 260
    jne .dls_close_fm_err

    movzx r8d, word [rsp+20h]    ; row
    movzx r9d, byte [rsp+22h]    ; col
    lea r10, [rsp+24h]           ; formula string

    mov ecx, r8d
    mov edx, r9d
    mov r8, r10
    call SetCellFormula

    add rsp, 280h
    dec r14d
    jmp .dls_read_fm_rec

.dls_close_fm_err:
    add rsp, 280h
    jmp .dls_close_fm_done
.dls_close_fm_hdr:
    add rsp, 40h
.dls_close_fm_done:
    mov rcx, r15
    call [fclose]

.dls_formula_done:
    ; Load companion .meta file for sheet
    mov dword [g_has_custom_col_widths], 0
    mov dword [g_merge_count], 0
    lea rdi, [g_col_widths]
    xor eax, eax
    mov ecx, 32
    rep stosd
    lea rdi, [g_merge_records]
    mov ecx, 512 * 8 / 8
    rep stosq

    cmp byte [szCurMetaPath], 0
    je .dls_meta_done
    lea rcx, [szCurMetaPath]
    call LoadMetaFile
.dls_meta_done:

    ; 5. Read CSV rows into ListView
    mov rcx, [hGrid]
    mov edx, LVM_DELETEALLITEMS
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]

    xor r13d, r13d
.dls_read_csv_loop:
    lea rcx, [szLineBuf]
    mov edx, 2040
    mov r8, r12
    call [fgets]
    test rax, rax
    jz .dls_read_csv_eof

    ; Strip newline
    lea rsi, [szLineBuf]
.dls_str_nl:
    lodsb
    test al, al
    jz .dls_str_nl_done
    cmp al, 10
    je .dls_str_nl_term
    cmp al, 13
    jne .dls_str_nl
.dls_str_nl_term:
    mov byte [rsi-1], 0
.dls_str_nl_done:

    ; Insert Row Number (col 0: 1-based "1", "2", ...)
    mov eax, r13d
    inc eax
    lea rcx, [szTemp]
    lea rdx, [fmt_d]
    mov r8d, eax
    call [sprintf]

    mov dword [lvitem], LVIF_TEXT
    mov dword [lvitem+4], r13d
    mov dword [lvitem+8], 0
    lea rdi, [szTemp]
    mov qword [lvitem+24], rdi
    mov rcx, [hGrid]
    mov edx, LVM_INSERTITEMA
    xor r8d, r8d
    lea r9, [lvitem]
    call [SendMessageA]

    ; Split line by comma, semicolon or tab (columns 1..26)
    lea rsi, [szLineBuf]
    mov ebx, 1
.dls_next_tok:
    cmp ebx, 26
    jg .dls_tok_line_done
    cmp byte [rsi], 0
    je .dls_tok_line_done

    mov rdi, rsi
    mov byte [rsp+10h], 0 ; in_quote = 0
.dls_scan_cm:
    mov al, byte [rsi]
    test al, al
    jz .dls_tok_end
    cmp al, '"'
    jne .dls_not_q
    xor byte [rsp+10h], 1
    inc rsi
    jmp .dls_scan_cm
.dls_not_q:
    cmp byte [rsp+10h], 1
    je .dls_in_q
    cmp al, ','
    je .dls_found_cm
    cmp al, ';'
    je .dls_found_cm
    cmp al, 9
    je .dls_found_cm
.dls_in_q:
    inc rsi
    jmp .dls_scan_cm

.dls_found_cm:
    mov byte [rsi], 0
    inc rsi
.dls_tok_end:
    cmp byte [rdi], '"'
    jne .dls_check_tr
    inc rdi
.dls_check_tr:
    mov rax, rdi
.dls_find_t_end:
    cmp byte [rax], 0
    je .dls_found_t_end
    inc rax
    jmp .dls_find_t_end
.dls_found_t_end:
    cmp rax, rdi
    jle .dls_do_st_text
    cmp byte [rax-1], '"'
    jne .dls_do_st_text
    mov byte [rax-1], 0

.dls_do_st_text:
    mov dword [lvitem], LVIF_TEXT
    mov dword [lvitem+4], r13d
    mov dword [lvitem+8], ebx
    mov qword [lvitem+24], rdi
    mov rcx, [hGrid]
    mov edx, LVM_SETITEMTEXTA
    mov r8d, r13d
    lea r9, [lvitem]
    call [SendMessageA]

    inc ebx
    jmp .dls_next_tok

.dls_tok_line_done:
    inc r13d
    cmp r13d, 10000
    jge .dls_read_csv_eof
    jmp .dls_read_csv_loop

.dls_read_csv_eof:
    mov rcx, r12
    call [fclose]

    mov [total_rows], r13d
    call UpdateStatusStats

    ; Auto-fit columns 0..26 with minimum 85px
    mov rcx, [hGrid]
    mov edx, 101Eh ; LVM_SETCOLUMNWIDTH
    mov r8d, 0
    mov r9d, -2 ; LVSCW_AUTOSIZE_USEHEADER
    call [SendMessageA]

    cmp dword [g_has_custom_col_widths], 1
    je .dls_as_done

    mov ebx, 1
.dls_as_loop:
    cmp ebx, 26
    jg .dls_as_done
    mov rcx, [hGrid]
    mov edx, 101Eh
    mov r8d, ebx
    mov r9d, -1 ; LVSCW_AUTOSIZE
    call [SendMessageA]

    mov rcx, [hGrid]
    mov edx, 101Dh
    mov r8d, ebx
    xor r9d, r9d
    call [SendMessageA]
    cmp eax, 85
    jge @f
    mov rcx, [hGrid]
    mov edx, 101Eh
    mov r8d, ebx
    mov r9d, 85
    call [SendMessageA]
@@:
    inc ebx
    jmp .dls_as_loop
.dls_as_done:

    ; Reset selection to A1
    mov dword [cur_row], 0
    mov dword [cur_col], 1
    mov dword [sel_start_row], 0
    mov dword [sel_start_col], 1
    mov dword [sel_end_row], 0
    mov dword [sel_end_col], 1

    call UpdateCellSelectionDisplay
    call SyncListViewItemState

    ; Redraw grid
    mov rcx, [hGrid]
    xor edx, edx
    mov r8d, 1
    call [InvalidateRect]

.dls_done:
    mov rbx, [rbp-8]
    mov rsi, [rbp-16]
    mov rdi, [rbp-24]
    mov r12, [rbp-32]
    mov r13, [rbp-40]
    mov r14, [rbp-48]
    mov r15, [rbp-56]
    leave
    ret

DoFileOpenDirect:
    push rbp
    mov rbp, rsp
    sub rsp, 0B0h
    mov [rbp-8], rbx
    mov [rbp-16], rsi
    mov [rbp-24], rdi
    mov [rbp-32], r12
    mov [rbp-40], r13
    mov [rbp-48], r14
    mov [rbp-56], r15

    ; Sniff first 4 bytes via pure Win32 KERNEL32.CreateFileA (zero MSVCRT fopen)
    lea rcx, [szFileName]
    mov edx, 80000000h          ; GENERIC_READ
    mov r8d, 1                  ; FILE_SHARE_READ
    xor r9d, r9d
    mov qword [rsp+20h], 3      ; OPEN_EXISTING
    mov qword [rsp+28h], 80h
    mov qword [rsp+30h], 0
    call [CreateFileA]
    cmp rax, -1
    je .direct_done
    test rax, rax
    jz .direct_done
    mov r12, rax

    mov dword [rbp-64], 0
    mov dword [rbp-68], 0
    mov rcx, r12
    lea rdx, [rbp-64]
    mov r8d, 4
    lea r9, [rbp-68]
    mov qword [rsp+20h], 0
    call [ReadFile]

    mov rcx, r12
    call [CloseHandle]

    ; Check .xlsx ZIP signature (PK\x03\x04 -> 04034B50h)
    cmp dword [rbp-64], 04034B50h
    je .open_xlsx_native_sdk

    ; Check legacy binary .xls signature (D0 CF 11 E0 -> 0E011CFD0h)
    cmp dword [rbp-64], 0E011CFD0h
    je .xls_legacy_unsupported

    ; Plain CSV / TSV
    mov byte [g_xlsx_mode], 0
    mov byte [is_temp_file], 0
    call SetupSheetTabsFromManifest
    xor ecx, ecx
    call DoLoadSheetByIndex
    jmp .finish_open_ui

.xls_legacy_unsupported:
    mov rcx, [hStatusBar]
    mov edx, SB_SETTEXTA
    xor r8d, r8d
    lea r9, [g_xlsx_err_xls]
    call [SendMessageA]
    jmp .direct_done

.open_xlsx_native_sdk:
    ; 100% pure FASM Modern SDK in-memory .xlsx loader:
    ; Zero xlsx_native.dll, zero tar.exe, zero temp .csv/.style/.formula/.meta/.sheets!
    call CleanupTempFiles
    call XlsxFreeInMemory

    lea rcx, [szFileName]
    mov edx, 80000000h
    mov r8d, 1
    xor r9d, r9d
    mov qword [rsp+20h], 3
    mov qword [rsp+28h], 80h
    mov qword [rsp+30h], 0
    call [CreateFileA]
    cmp rax, -1
    je .xlsx_sdk_fail
    test rax, rax
    jz .xlsx_sdk_fail
    mov rbx, rax

    mov rcx, rbx
    xor edx, edx
    call [GetFileSize]
    cmp eax, -1
    je .xlsx_close_fail
    test eax, eax
    jz .xlsx_close_fail
    mov r12d, eax
    cmp r12, 64 * 1024 * 1024
    ja .xlsx_close_fail

    mov ecx, GMEM_ZEROINIT
    lea rdx, [r12 + 16]
    call [GlobalAlloc]
    test rax, rax
    jz .xlsx_close_fail
    mov [g_xlsx_zip_buf], rax

    mov dword [rbp-68], 0
    mov rcx, rbx
    mov rdx, rax
    mov r8d, r12d
    lea r9, [rbp-68]
    mov qword [rsp+20h], 0
    call [ReadFile]
    mov eax, [rbp-68]
    mov [g_xlsx_zip_len], rax

    mov rcx, rbx
    call [CloseHandle]
    cmp qword [g_xlsx_zip_len], 0
    je .xlsx_sdk_fail

    ; Extract xl/workbook.xml
    mov qword [rbp-72], 0
    lea rcx, [g_xlsx_e_wb]
    mov edx, 15
    lea r8, [rbp-72]
    call XlsxExtractEntryAlloc
    test rax, rax
    jz .xlsx_sdk_fail
    mov r12, rax                ; wbBuf
    mov r14, [rbp-72]           ; wbLen

    ; Extract xl/_rels/workbook.xml.rels
    mov qword [rbp-80], 0
    lea rcx, [g_xlsx_e_rels]
    mov edx, 26
    lea r8, [rbp-80]
    call XlsxExtractEntryAlloc
    mov r13, rax                ; relsBuf (nullable)
    mov r15, [rbp-80]           ; relsLen

    ; Parse workbook sheets
    lea rax, [g_xlsx_sheet_names]
    mov [rsp+20h], rax
    lea rax, [g_xlsx_sheet_paths]
    mov [rsp+28h], rax
    mov qword [rsp+30h], 16
    mov rcx, r12
    mov rdx, r14
    mov r8, r13
    mov r9, r15
    call FasmXlsxParseWorkbookSheets
    mov ebx, eax

    mov rcx, r12
    call [GlobalFree]
    test r13, r13
    jz @f
    mov rcx, r13
    call [GlobalFree]
@@:
    test ebx, ebx
    jz .xlsx_sdk_fail
    cmp ebx, 16
    jle @f
    mov ebx, 16
@@:
    mov [sheet_count], ebx

    ; Populate hSheetTabs with CP_ACP sheet names + [+] tab
    mov rcx, [hSheetTabs]
    mov edx, 1309h              ; TCM_DELETEALLITEMS
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]

    xor r12d, r12d
.xlsx_tab_loop:
    cmp r12d, [sheet_count]
    jge .xlsx_tabs_done
    mov eax, r12d
    shl eax, 7
    lea rcx, [g_xlsx_sheet_names + rax]
    lea rdx, [g_sheet_names + rax]
    mov r8d, 128
    call XlsxUtf8ToAcp

    lea rdi, [tcitem]
    xor eax, eax
    mov ecx, 48
    rep stosb
    mov eax, r12d
    shl eax, 7
    lea rsi, [g_sheet_names + rax]
    mov dword [tcitem], TCIF_TEXT
    mov qword [tcitem+16], rsi
    mov rcx, [hSheetTabs]
    mov edx, TCM_INSERTITEMA
    mov r8d, r12d
    lea r9, [tcitem]
    call [SendMessageA]

    inc r12d
    jmp .xlsx_tab_loop

.xlsx_tabs_done:
    lea rdi, [tcitem]
    xor eax, eax
    mov ecx, 48
    rep stosb
    mov dword [tcitem], TCIF_TEXT
    lea rax, [tab_sh_add_txt]
    mov qword [tcitem+16], rax
    mov rcx, [hSheetTabs]
    mov edx, TCM_INSERTITEMA
    mov r8d, [sheet_count]
    lea r9, [tcitem]
    call [SendMessageA]

    mov rcx, [hSheetTabs]
    mov edx, TCM_SETCURSEL
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]
    mov dword [cur_sheet], 0

    ; Parse optional xl/styles.xml
    mov dword [g_xlsx_fill_count], 0
    mov dword [g_xlsx_font_count], 0
    mov dword [g_xlsx_xf_count], 0
    mov qword [rbp-72], 0
    lea rcx, [g_xlsx_e_styles]
    mov edx, 13
    lea r8, [rbp-72]
    call XlsxExtractEntryAlloc
    test rax, rax
    jz .xlsx_skip_styles
    mov r12, rax
    mov r14, [rbp-72]

    mov rcx, r12
    mov rdx, r14
    lea r8, [g_xlsx_fills]
    mov r9d, 128
    call FasmXlsxParseFills
    mov [g_xlsx_fill_count], eax

    mov rcx, r12
    mov rdx, r14
    lea r8, [g_xlsx_fonts]
    mov r9d, 128
    call FasmXlsxParseFonts
    mov [g_xlsx_font_count], eax

    mov rcx, r12
    mov rdx, r14
    lea r8, [g_xlsx_xfs]
    mov r9d, 256
    call FasmXlsxParseCellXfs
    mov [g_xlsx_xf_count], eax

    mov rcx, r12
    call [GlobalFree]
.xlsx_skip_styles:

    ; Parse optional xl/sharedStrings.xml
    mov qword [rbp-72], 0
    lea rcx, [g_xlsx_e_ss]
    mov edx, 20
    lea r8, [rbp-72]
    call XlsxExtractEntryAlloc
    test rax, rax
    jz .xlsx_skip_ss
    mov r12, rax
    mov r14, [rbp-72]

    mov ecx, GMEM_ZEROINIT
    lea rdx, [r14 + 64]
    call [GlobalAlloc]
    test rax, rax
    jz .xlsx_ss_free_xml
    mov [g_xlsx_ss_buf], rax

    mov ecx, GMEM_ZEROINIT
    mov edx, 65536 * 4
    call [GlobalAlloc]
    test rax, rax
    jz .xlsx_ss_free_xml
    mov [g_xlsx_ss_offs], rax

    lea r9, [r14 + 32]
    mov rax, [g_xlsx_ss_offs]
    mov [rsp+20h], rax
    mov qword [rsp+28h], 65536
    mov rcx, r12
    mov rdx, r14
    mov r8, [g_xlsx_ss_buf]
    call FasmXlsxParseSharedStrings
    mov [g_xlsx_ss_count], eax

.xlsx_ss_free_xml:
    mov rcx, r12
    call [GlobalFree]
.xlsx_skip_ss:

    mov byte [g_xlsx_mode], 1
    mov byte [is_temp_file], 0
    xor ecx, ecx
    call XlsxLoadSheetInMemory
    jmp .finish_open_ui

.xlsx_close_fail:
    mov rcx, rbx
    call [CloseHandle]
.xlsx_sdk_fail:
    call XlsxFreeInMemory
    mov rcx, [hStatusBar]
    mov edx, SB_SETTEXTA
    xor r8d, r8d
    lea r9, [g_xlsx_err_open]
    call [SendMessageA]
    jmp .direct_done

.open_temp_csv:

    ; Open the converted temp CSV
    lea rcx, [szTempCsv]
    lea rdx, [mode_r]
    call [fopen]
    test rax, rax
    jz .direct_done
    mov r12, rax
    mov byte [is_temp_file], 1

.start_read_grid:
    ; Clear existing styles table
    mov rdi, [pCellStyleTable]
    test rdi, rdi
    jz .skip_clear_styles
    mov rcx, 10000 * 32 * 2 ; (640,000 qwords)
    xor eax, eax
    rep stosq
.skip_clear_styles:

    ; Clear existing formulas table & heap
    mov rdi, [pCellFormulaTable]
    test rdi, rdi
    jz .skip_clear_formulas
    mov rcx, 10000 * 32 ; (320,000 qwords)
    xor eax, eax
    rep stosq

    mov rcx, [hFormulaHeap]
    test rcx, rcx
    jz .recreate_heap
    call [HeapDestroy]
.recreate_heap:
    xor ecx, ecx
    xor edx, edx
    xor r8d, r8d
    call [HeapCreate]
    mov [hFormulaHeap], rax
.skip_clear_formulas:

    ; If is_temp_file, load companion .style file
    cmp byte [is_temp_file], 1
    jne .skip_load_style

    lea rcx, [szTempStyle]
    lea rdx, [fmt_temp_style]
    lea r8, [szTempCsv]
    call [sprintf]

    lea rcx, [szTempStyle]
    lea rdx, [mode_rb]
    call [fopen]
    test rax, rax
    jz .skip_load_style
    mov r15, rax ; r15 = style file handle

    ; Read header (8 bytes: 4 bytes magic 'XLSS', 4 bytes count)
    sub rsp, 40h
    lea rcx, [rsp+20h]
    mov edx, 1
    mov r8d, 8
    mov r9, r15
    call [fread]
    cmp eax, 8
    jne .close_style_hdr
    cmp dword [rsp+20h], 53534C58h ; 'XLSS'
    jne .close_style_hdr
    mov r14d, dword [rsp+24h] ; r14d = record count
    add rsp, 40h

.read_record_loop:
    test r14d, r14d
    jz .close_style_done
    sub rsp, 40h
    lea rcx, [rsp+20h]
    mov edx, 1
    mov r8d, 12
    mov r9, r15
    call [fread]
    cmp eax, 12
    jne .close_style_err

    movzx r8d, word [rsp+20h]    ; row
    movzx r9d, byte [rsp+22h]   ; col
    movzx r10d, byte [rsp+23h]  ; flags
    mov eax, dword [rsp+24h]    ; clrBk
    mov edx, dword [rsp+28h]    ; clrFg
    add rsp, 40h

    cmp r8d, 10000
    jae .next_rec
    cmp r9d, 32
    jae .next_rec

    ; edx = (row * 32 + col) * 16
    mov ecx, r8d
    shl ecx, 5
    add ecx, r9d
    shl rcx, 4
    add rcx, [pCellStyleTable]

    mov dword [rcx], eax    ; clrBk
    mov dword [rcx+4], edx  ; clrFg
    mov dword [rcx+8], r10d ; flags

.next_rec:
    dec r14d
    jmp .read_record_loop

.close_style_err:
    add rsp, 40h
    jmp .close_style_done

.close_style_hdr:
    add rsp, 40h
.close_style_done:
    mov rcx, r15
    call [fclose]
    lea rcx, [szTempStyle]
    call [remove]

.skip_load_style:

    ; If is_temp_file, load companion .formula file
    cmp byte [is_temp_file], 1
    jne .skip_load_formula

    lea rcx, [szTempFormula]
    lea rdx, [fmt_temp_formula]
    lea r8, [szTempCsv]
    call [sprintf]

    lea rcx, [szTempFormula]
    lea rdx, [mode_rb]
    call [fopen]
    test rax, rax
    jz .skip_load_formula
    mov r15, rax ; r15 = formula file handle

    ; Read header (8 bytes: 4 bytes magic 'XLSF', 4 bytes count)
    sub rsp, 40h
    lea rcx, [rsp+20h]
    mov edx, 1
    mov r8d, 8
    mov r9, r15
    call [fread]
    cmp eax, 8
    jne .close_formula_hdr
    cmp dword [rsp+20h], 46534C58h ; 'XLSF'
    jne .close_formula_hdr
    mov r14d, dword [rsp+24h]      ; formula count
    add rsp, 40h

.read_formula_loop:
    test r14d, r14d
    jz .close_formula_done
    sub rsp, 280h
    lea rcx, [rsp+20h]
    mov edx, 1
    mov r8d, 260
    mov r9, r15
    call [fread]
    cmp eax, 260
    jne .close_formula_err

    movzx r8d, word [rsp+20h]    ; row
    movzx r9d, byte [rsp+22h]    ; col
    lea r10, [rsp+24h]           ; formula string

    mov ecx, r8d
    mov edx, r9d
    mov r8, r10
    call SetCellFormula

    add rsp, 280h
    dec r14d
    jmp .read_formula_loop

.close_formula_err:
    add rsp, 280h
    jmp .close_formula_done

.close_formula_hdr:
    add rsp, 40h
.close_formula_done:
    mov rcx, r15
    call [fclose]
.skip_load_formula:
    ; Reset custom column widths and merge records
    mov dword [g_has_custom_col_widths], 0
    mov dword [g_merge_count], 0
    lea rdi, [g_col_widths]
    xor eax, eax
    mov ecx, 32
    rep stosd
    lea rdi, [g_merge_records]
    mov ecx, 512 * 8 / 8
    rep stosq

    ; If is_temp_file, load companion .meta file
    cmp byte [is_temp_file], 1
    jne .skip_load_meta

    lea rcx, [szTempMeta]
    lea rdx, [fmt_temp_meta]
    lea r8, [szTempCsv]
    call [sprintf]

    lea rcx, [szTempMeta]
    call LoadMetaFile

    lea rcx, [szTempMeta]
    call [remove]

.skip_load_meta:
    mov rcx, [hGrid]
    mov edx, LVM_DELETEALLITEMS
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]

    xor r13d, r13d
.read_loop:
    lea rcx, [szLineBuf]
    mov edx, 2040
    mov r8, r12
    call [fgets]
    test rax, rax
    jz .eof_reached

    ; Strip newline
    lea rsi, [szLineBuf]
.strip_nl:
    lodsb
    test al, al
    jz .nl_stripped
    cmp al, 13
    je .terminate_line
    cmp al, 10
    je .terminate_line
    jmp .strip_nl
.terminate_line:
    mov byte [rsi-1], 0
.nl_stripped:

    ; Insert Row
    mov eax, r13d
    inc eax
    lea rdi, [szTemp+8]
    mov byte [rdi], 0
    mov ecx, 10
.itos_open:
    xor edx, edx
    div ecx
    add dl, '0'
    dec rdi
    mov [rdi], dl
    test eax, eax
    jnz .itos_open

    mov dword [lvitem], LVIF_TEXT
    mov dword [lvitem+4], r13d
    mov dword [lvitem+8], 0
    mov qword [lvitem+24], rdi
    mov rcx, [hGrid]
    mov edx, LVM_INSERTITEMA
    xor r8d, r8d
    lea r9, [lvitem]
    call [SendMessageA]

    ; Split line by comma, semicolon or tab (columns 1..26)
    lea rsi, [szLineBuf]
    mov ebx, 1
.next_token:
    cmp ebx, 26
    jg .line_done
    cmp byte [rsi], 0
    je .line_done

    mov rdi, rsi
    mov byte [rsp+10h], 0 ; in_quote = 0
.scan_comma:
    mov al, byte [rsi]
    test al, al
    jz .token_end
    cmp al, '"'
    jne .not_quote
    xor byte [rsp+10h], 1 ; toggle in_quote flag
    inc rsi
    jmp .scan_comma
.not_quote:
    cmp byte [rsp+10h], 1
    je .char_in_quote
    cmp al, ','
    je .found_comma
    cmp al, ';'
    je .found_comma
    cmp al, 9
    je .found_comma
.char_in_quote:
    inc rsi
    jmp .scan_comma

.found_comma:
    mov byte [rsi], 0
    inc rsi
.token_end:
    ; Trim leading quote if present
    cmp byte [rdi], '"'
    jne .check_trail
    inc rdi
.check_trail:
    mov rax, rdi
.find_tok_end:
    cmp byte [rax], 0
    je .found_tok_end
    inc rax
    jmp .find_tok_end
.found_tok_end:
    cmp rax, rdi
    jle .do_set_text
    cmp byte [rax-1], '"'
    jne .do_set_text
    mov byte [rax-1], 0

.do_set_text:
    mov dword [lvitem], LVIF_TEXT
    mov dword [lvitem+4], r13d
    mov dword [lvitem+8], ebx
    mov qword [lvitem+24], rdi
    mov rcx, [hGrid]
    mov edx, LVM_SETITEMTEXTA
    mov r8d, r13d
    lea r9, [lvitem]
    call [SendMessageA]

    inc ebx
    jmp .next_token

.line_done:
    inc r13d
    cmp r13d, 10000
    jge .eof_reached
    jmp .read_loop

.eof_reached:
    mov rcx, r12
    call [fclose]

    cmp byte [is_temp_file], 1
    jne @f
    lea rcx, [szTempCsv]
    call [remove]
    lea rcx, [szTempStyle]
    call [remove]
@@:
    mov [total_rows], r13d
    call SaveActiveSheetToBuffer
    call UpdateStatusStats

    ; Auto-fit columns 0..26 with minimum 85px so cell text is never truncated
    mov rcx, [hGrid]
    mov edx, 101Eh ; LVM_SETCOLUMNWIDTH
    mov r8d, 0
    mov r9d, -2 ; LVSCW_AUTOSIZE_USEHEADER
    call [SendMessageA]

    cmp dword [g_has_custom_col_widths], 1
    je .autosize_done

    mov ebx, 1
.autosize_loop:
    cmp ebx, 26
    jg .autosize_done
    mov rcx, [hGrid]
    mov edx, 101Eh ; LVM_SETCOLUMNWIDTH
    mov r8d, ebx
    mov r9d, -1 ; LVSCW_AUTOSIZE
    call [SendMessageA]

    mov rcx, [hGrid]
    mov edx, 101Dh ; LVM_GETCOLUMNWIDTH
    mov r8d, ebx
    xor r9d, r9d
    call [SendMessageA]
    cmp eax, 85
    jge @f
    mov rcx, [hGrid]
    mov edx, 101Eh ; LVM_SETCOLUMNWIDTH
    mov r8d, ebx
    mov r9d, 85
    call [SendMessageA]
@@:
    inc ebx
    jmp .autosize_loop
.autosize_done:

    ; Find basename for Window Title and Sheet Tab
    lea rsi, [szFileName]
    mov r8, rsi
.find_fn_base:
    lodsb
    test al, al
    jz .got_fn_base
    cmp al, '\'
    cmove r8, rsi
    cmp al, '/'
    cmove r8, rsi
    jmp .find_fn_base
.got_fn_base:
    ; Update first tab text to loaded filename
    lea rdi, [tcitem]
    xor eax, eax
    mov ecx, 48
    rep stosb
    mov dword [tcitem], TCIF_TEXT
    mov qword [tcitem+16], r8
    mov rcx, [hSheetTabs]
    mov edx, 1306h ; TCM_SETITEMA
    xor r8d, r8d
    lea r9, [tcitem]
    call [SendMessageA]

.finish_open_ui:
    ; Update Window Title to: "Excel Viewer Pro - [filename] [x64 FASM Native Edition]"
    lea rsi, [szFileName]
    mov r8, rsi
.find_fn_base2:
    lodsb
    test al, al
    jz .got_fn_base2
    cmp al, '\'
    cmove r8, rsi
    cmp al, '/'
    cmove r8, rsi
    jmp .find_fn_base2
.got_fn_base2:
    lea rcx, [szTemp]
    lea rdx, [fmt_title_opened]
    call [sprintf]

    mov rcx, [hWnd]
    lea rdx, [szTemp]
    call [SetWindowTextA]

    mov rcx, [hStatusBar]
    mov edx, SB_SETTEXTA
    mov r8d, 0
    lea r9, [szFileName]
    call [SendMessageA]

    ; Reset active cell and selection to A1
    mov dword [cur_row], 0
    mov dword [cur_col], 1
    mov dword [sel_start_row], 0
    mov dword [sel_start_col], 1
    mov dword [sel_end_row], 0
    mov dword [sel_end_col], 1

    call UpdateCellSelectionDisplay
    call SyncListViewItemState

    ; Ensure keyboard focus is on grid so navigation keys work immediately
    mov rcx, [hGrid]
    call [SetFocus]

    ; Force full redraw of grid
    mov rcx, [hGrid]
    xor edx, edx
    mov r8d, 1
    call [InvalidateRect]

.direct_done:
    mov rbx, [rbp-8]
    mov rsi, [rbp-16]
    mov rdi, [rbp-24]
    mov r12, [rbp-32]
    mov r13, [rbp-40]
    mov r14, [rbp-48]
    mov r15, [rbp-56]
    leave
    ret

.open_done:
    mov rbx, [rbp-8]
    mov rsi, [rbp-16]
    mov rdi, [rbp-24]
    mov r12, [rbp-32]
    mov r13, [rbp-40]
    mov r14, [rbp-48]
    mov r15, [rbp-56]
    leave
    ret

DoFileSaveAs:
    push rbp
    mov rbp, rsp
    sub rsp, 80h

    lea rdi, [ofn]
    xor eax, eax
    mov ecx, 152
    rep stosb

    mov dword [ofn], 152
    mov rax, [hWnd]
    mov qword [ofn+8], rax
    lea rax, [csv_filter]
    mov qword [ofn+24], rax
    lea rax, [szFileName]
    mov qword [ofn+48], rax
    mov dword [ofn+56], 512
    lea rax, [ofn_title_save]
    mov qword [ofn+88], rax
    mov dword [ofn+96], 0000080Ah ; OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR
    lea rax, [def_ext_csv]
    mov qword [ofn+104], rax

    lea rcx, [ofn]
    call [GetSaveFileNameA]
    test eax, eax
    jz .save_done

    call DoFileSaveInternal

.save_done:
    leave
    ret

DoFileSave:
    push rbp
    mov rbp, rsp
    sub rsp, 20h
    cmp byte [szFileName], 0
    je .ask_name
    call DoFileSaveInternal
    leave
    ret
.ask_name:
    leave
    jmp DoFileSaveAs

DoFileSaveInternal:
    push rbp
    mov rbp, rsp
    sub rsp, 60h
    mov [rbp-8], rbx
    mov [rbp-16], rsi
    mov [rbp-24], rdi
    mov [rbp-32], r12
    mov [rbp-40], r13

    lea rcx, [szFileName]
    lea rdx, [mode_w]
    call [fopen]
    test rax, rax
    jz .err_save
    mov r12, rax

    mov r13d, 0
.save_row:
    cmp r13d, [total_rows]
    jge .save_close

    mov ebx, 1
.save_col:
    cmp ebx, 26
    jg .row_nl

    mov dword [lvitem], LVIF_TEXT
    mov dword [lvitem+4], r13d
    mov dword [lvitem+8], ebx
    lea rax, [szCellVal]
    mov qword [lvitem+24], rax
    mov dword [lvitem+32], 500
    mov rcx, [hGrid]
    mov edx, LVM_GETITEMTEXTA
    mov r8d, r13d
    lea r9, [lvitem]
    call [SendMessageA]

    mov rcx, r12
    lea rdx, [fmt_s]
    lea r8, [szCellVal]
    call [fprintf]

    cmp ebx, 26
    je .skip_comma
    mov rcx, r12
    lea rdx, [fmt_comma_char]
    call [fprintf]
.skip_comma:
    inc ebx
    jmp .save_col

.row_nl:
    mov rcx, r12
    lea rdx, [fmt_newline]
    call [fprintf]

    inc r13d
    jmp .save_row

.save_close:
    mov rcx, r12
    call [fclose]

    mov rcx, [hStatusBar]
    mov edx, SB_SETTEXTA
    mov r8d, 0
    lea r9, [saved_msg]
    call [SendMessageA]

.err_save:
    mov rbx, [rbp-8]
    mov rsi, [rbp-16]
    mov rdi, [rbp-24]
    mov r12, [rbp-32]
    mov r13, [rbp-40]
    leave
    ret

; =============================================================================
; LoadMetaFile
; Loads companion .meta binary file: column widths, merged ranges, alignments
; Argument: rcx = szMetaPath
; =============================================================================
LoadMetaFile:
    push rbp
    mov rbp, rsp
    sub rsp, 80h
    mov [rbp-08h], rbx
    mov [rbp-10h], rsi
    mov [rbp-18h], rdi
    mov [rbp-20h], r12
    mov [rbp-28h], r13
    mov [rbp-30h], r14
    mov [rbp-38h], r15

    lea rdx, [mode_rb]
    call [fopen]
    test rax, rax
    jz .lmf_done
    mov r12, rax ; r12 = file handle

    ; Read magic (4 bytes)
    sub rsp, 20h
    lea rcx, [rbp-40h]
    mov edx, 1
    mov r8d, 4
    mov r9, r12
    call [fread]
    add rsp, 20h
    cmp eax, 4
    jne .lmf_close
    cmp dword [rbp-40h], 4D534C58h ; 'XLSM'
    jne .lmf_close

    ; Read 32 column widths (uint16_t each = 64 bytes)
    sub rsp, 60h
    lea rcx, [rsp+20h]
    mov edx, 1
    mov r8d, 64
    mov r9, r12
    call [fread]
    cmp eax, 64
    jne .lmf_close_sub

    xor ebx, ebx
    xor esi, esi
.lmf_cw_loop:
    cmp ebx, 32
    jge .lmf_cw_done
    movzx eax, word [rsp+20h+rbx*2]
    mov [g_col_widths+rbx*4], eax
    test eax, eax
    jz @f
    mov esi, 1
@@:
    inc ebx
    jmp .lmf_cw_loop
.lmf_cw_done:
    add rsp, 60h
    mov [g_has_custom_col_widths], esi

    ; Read merge_count (4 bytes)
    sub rsp, 20h
    lea rcx, [rbp-40h]
    mov edx, 1
    mov r8d, 4
    mov r9, r12
    call [fread]
    add rsp, 20h
    cmp eax, 4
    jne .lmf_close

    mov r13d, dword [rbp-40h] ; r13d = merge_count
    cmp r13d, 512
    jle @f
    mov r13d, 512
@@:
    mov [g_merge_count], r13d

    ; Read merge records if r13d > 0
    test r13d, r13d
    jz .lmf_read_aligns

    mov edx, r13d
    shl edx, 3 ; r13d * 8 bytes
    sub rsp, 20h
    lea rcx, [g_merge_records]
    mov r8d, edx
    mov edx, 1
    mov r9, r12
    call [fread]
    add rsp, 20h

    ; Apply merges to pCellStyleTable
    mov rax, [pCellStyleTable]
    test rax, rax
    jz .lmf_read_aligns

    xor ebx, ebx
.lmf_apply_merge_loop:
    cmp ebx, [g_merge_count]
    jge .lmf_read_aligns

    lea rsi, [g_merge_records+rbx*8]
    movzx r8d, word [rsi]      ; r1 (0-based)
    movzx r9d, word [rsi+2]    ; r2 (0-based)
    movzx r10d, byte [rsi+4]   ; c1 (1-based)
    movzx r11d, byte [rsi+5]   ; c2 (1-based)
    movzx r14d, byte [rsi+6]   ; align

    cmp r8d, 10000
    jae .lmf_next_m
    cmp r9d, 10000
    jae .lmf_next_m
    cmp r10d, 32
    jae .lmf_next_m
    cmp r11d, 32
    jae .lmf_next_m

    ; Master cell pointer = pCellStyleTable + ((r1 * 32 + c1) * 16)
    mov ecx, r8d
    shl ecx, 5
    add ecx, r10d
    shl rcx, 4
    add rcx, [pCellStyleTable]

    or dword [rcx+8], 40h      ; FLAG_MERGE_MASTER
    mov [rcx+12], r14b         ; align
    mov eax, r11d
    sub eax, r10d
    inc eax
    mov [rcx+15], al           ; span_cols = c2 - c1 + 1

    mov edi, dword [rcx]       ; master clrBk
    mov r15d, dword [rcx+4]    ; master clrFg

    ; Mark slave cells: mr = r1..r2, mc = c1..c2
    mov edx, r8d
.lmf_slave_row_loop:
    cmp edx, r9d
    jg .lmf_next_m

    mov ecx, r10d
.lmf_slave_col_loop:
    cmp ecx, r11d
    jg .lmf_slave_row_next

    cmp edx, r8d
    jne @f
    cmp ecx, r10d
    je .lmf_slave_col_next
@@:
    push rdx
    push rcx
    mov eax, edx
    shl eax, 5
    add eax, ecx
    shl rax, 4
    add rax, [pCellStyleTable]

    or dword [rax+8], 20h      ; FLAG_MERGE_SLAVE
    test edi, edi
    jz .lmf_skip_sbk
    mov dword [rax], edi
    or dword [rax+8], 2        ; has_bk
.lmf_skip_sbk:
    test r15d, r15d
    jz .lmf_skip_sfg
    mov dword [rax+4], r15d
    or dword [rax+8], 4        ; has_fg
.lmf_skip_sfg:
    pop rcx
    pop rdx

.lmf_slave_col_next:
    inc ecx
    jmp .lmf_slave_col_loop

.lmf_slave_row_next:
    inc edx
    jmp .lmf_slave_row_loop

.lmf_next_m:
    inc ebx
    jmp .lmf_apply_merge_loop

.lmf_read_aligns:
    ; Read align_count (4 bytes)
    sub rsp, 20h
    lea rcx, [rbp-40h]
    mov edx, 1
    mov r8d, 4
    mov r9, r12
    call [fread]
    add rsp, 20h
    cmp eax, 4
    jne .lmf_close
    mov r13d, dword [rbp-40h] ; r13d = align_count

.lmf_align_loop:
    test r13d, r13d
    jz .lmf_close
    sub rsp, 20h
    lea rcx, [rbp-40h]
    mov edx, 1
    mov r8d, 4 ; AlignRecord = row(w), col(b), align(b)
    mov r9, r12
    call [fread]
    add rsp, 20h
    cmp eax, 4
    jne .lmf_close

    movzx r8d, word [rbp-40h]   ; row
    movzx r9d, byte [rbp-3Eh]   ; col
    movzx r10d, byte [rbp-3Dh]  ; align

    cmp r8d, 10000
    jae .lmf_next_align
    cmp r9d, 32
    jae .lmf_next_align

    mov ecx, r8d
    shl ecx, 5
    add ecx, r9d
    shl rcx, 4
    add rcx, [pCellStyleTable]
    mov [rcx+12], r10b

.lmf_next_align:
    dec r13d
    jmp .lmf_align_loop

.lmf_close_sub:
    add rsp, 60h
.lmf_close:
    mov rcx, r12
    call [fclose]

.lmf_done:
    ; Apply custom column widths to hGrid
    cmp dword [g_has_custom_col_widths], 1
    jne .lmf_ret

    mov ebx, 1
.lmf_apply_cw_loop:
    cmp ebx, 26
    jg .lmf_ret
    mov eax, [g_col_widths+rbx*4]
    test eax, eax
    jz @f
    mov rcx, [hGrid]
    mov edx, 101Eh ; LVM_SETCOLUMNWIDTH
    mov r8d, ebx
    mov r9d, eax
    call [SendMessageA]
@@:
    inc ebx
    jmp .lmf_apply_cw_loop

.lmf_ret:
    mov rbx, [rbp-08h]
    mov rsi, [rbp-10h]
    mov rdi, [rbp-18h]
    mov r12, [rbp-20h]
    mov r13, [rbp-28h]
    mov r14, [rbp-30h]
    mov r15, [rbp-38h]
    mov rsp, rbp
    pop rbp
    ret

; =============================================================================
; Pure FASM Modern SDK In-Memory OOXML (.xlsx) Helpers
; =============================================================================
XlsxFreeInMemory:
    push rbp
    mov rbp, rsp
    sub rsp, 20h
    mov rcx, [g_xlsx_zip_buf]
    test rcx, rcx
    jz @f
    call [GlobalFree]
    mov qword [g_xlsx_zip_buf], 0
@@:
    mov rcx, [g_xlsx_ss_buf]
    test rcx, rcx
    jz @f
    call [GlobalFree]
    mov qword [g_xlsx_ss_buf], 0
@@:
    mov rcx, [g_xlsx_ss_offs]
    test rcx, rcx
    jz @f
    call [GlobalFree]
    mov qword [g_xlsx_ss_offs], 0
@@:
    mov qword [g_xlsx_zip_len], 0
    mov dword [g_xlsx_ss_count], 0
    mov byte [g_xlsx_mode], 0
    leave
    ret

; XlsxUtf8ToAcp(rcx=pUtf8, rdx=pAcp, r8d=acpCap)
XlsxUtf8ToAcp:
    push rbp
    mov rbp, rsp
    sub rsp, 60h
    mov [rbp-8], rsi
    mov [rbp-16], rdi
    mov [rbp-24], rbx
    mov rsi, rcx
    mov rdi, rdx
    mov ebx, r8d
    test rdi, rdi
    jz .u2a_done
    test ebx, ebx
    jz .u2a_done
    mov byte [rdi], 0
    test rsi, rsi
    jz .u2a_done
    cmp byte [rsi], 0
    je .u2a_done

    mov ecx, 65001              ; CP_UTF8
    xor edx, edx
    mov r8, rsi
    mov r9d, -1
    lea rax, [g_xlsx_tmp_w]
    mov [rsp+20h], rax
    mov dword [rsp+28h], 1024
    call [MultiByteToWideChar]
    test eax, eax
    jle .u2a_done

    ; Normalize special punctuation to ASCII/CP1251 equivalents
    lea rcx, [g_xlsx_tmp_w]
    mov edx, eax
.u2a_norm:
    test edx, edx
    jz .u2a_norm_done
    mov ax, [rcx]
    cmp ax, 2192h               ; right arrow
    jne @f
    mov word [rcx], '>'
    jmp .u2a_nnext
@@:
    cmp ax, 2014h               ; em-dash
    je .u2a_dash
    cmp ax, 2013h               ; en-dash
    jne .u2a_nnext
.u2a_dash:
    mov word [rcx], '-'
.u2a_nnext:
    add rcx, 2
    dec edx
    jmp .u2a_norm
.u2a_norm_done:

    xor ecx, ecx                ; CP_ACP
    xor edx, edx
    lea r8, [g_xlsx_tmp_w]
    mov r9d, -1
    mov [rsp+20h], rdi
    mov dword [rsp+28h], ebx
    lea rax, [g_xlsx_qmark]
    mov [rsp+30h], rax
    mov qword [rsp+38h], 0
    call [WideCharToMultiByte]
    mov byte [rdi + rbx - 1], 0
.u2a_done:
    mov rbx, [rbp-24]
    mov rdi, [rbp-16]
    mov rsi, [rbp-8]
    leave
    ret

; XlsxExtractEntryAlloc(rcx=pName, rdx=nameLen, r8=pOutLen) -> rax=GlobalAlloc buf or 0
XlsxExtractEntryAlloc:
    push rbp
    mov rbp, rsp
    sub rsp, 90h
    mov [rbp-8], rbx
    mov [rbp-16], r12
    mov [rbp-24], r13
    mov [rbp-32], r14
    mov r12, rcx
    mov r13, rdx
    mov r14, r8

    mov qword [rbp-40], 0       ; pData
    mov qword [rbp-48], 0       ; compSize
    mov qword [rbp-56], 0       ; uncompSize
    mov qword [rbp-64], 0       ; method

    lea rax, [rbp-40]
    mov [rsp+20h], rax
    lea rax, [rbp-48]
    mov [rsp+28h], rax
    lea rax, [rbp-56]
    mov [rsp+30h], rax
    lea rax, [rbp-64]
    mov [rsp+38h], rax
    mov rcx, [g_xlsx_zip_buf]
    mov rdx, [g_xlsx_zip_len]
    mov r8, r12
    mov r9, r13
    call FasmZipFindEntry
    test eax, eax
    jnz .xea_fail

    mov rbx, [rbp-56]           ; uncompSize
    cmp rbx, 64 * 1024 * 1024
    ja .xea_fail
    add rbx, 64

    mov ecx, GMEM_ZEROINIT
    mov rdx, rbx
    call [GlobalAlloc]
    test rax, rax
    jz .xea_fail
    mov [rbp-72], rax           ; outBuf

    mov [rsp+20h], rax
    mov [rsp+28h], rbx
    mov [rsp+30h], r14
    mov rcx, [g_xlsx_zip_buf]
    mov rdx, [g_xlsx_zip_len]
    mov r8, r12
    mov r9, r13
    call FasmZipExtractEntry
    test eax, eax
    jnz .xea_free_fail
    mov rax, [rbp-72]
    jmp .xea_ret

.xea_free_fail:
    mov rcx, [rbp-72]
    call [GlobalFree]
.xea_fail:
    xor eax, eax
.xea_ret:
    mov r14, [rbp-32]
    mov r13, [rbp-24]
    mov r12, [rbp-16]
    mov rbx, [rbp-8]
    leave
    ret

; Callback pass 1: find maximum 0-based row index
XlsxCountRowsCb:
    mov eax, [rdx]              ; row (0-based)
    cmp eax, 10000
    jae .xcr_done
    cmp eax, [g_xlsx_max_row]
    jle .xcr_done
    mov [g_xlsx_max_row], eax
.xcr_done:
    ret

; Callback pass 2: populate cell style, formula, and ListView display text
XlsxFillCellCb:
    push rbp
    mov rbp, rsp
    sub rsp, 60h
    mov [rbp-8], rbx
    mov [rbp-16], rsi
    mov [rbp-24], rdi
    mov [rbp-32], r12
    mov [rbp-40], r13
    mov [rbp-48], r14
    mov [rbp-56], r15

    mov r12d, [rdx]             ; row (0-based)
    mov r13d, [rdx+4]           ; col (0-based)
    inc r13d                    ; 1-based col (A=1)
    mov r14d, [rdx+8]           ; styleIdx
    mov r15d, [rdx+12]          ; flags
    mov rsi, [rdx+16]           ; pValUtf8
    mov rdi, [rdx+24]           ; pFormUtf8

    cmp r12d, 10000
    jae .xfc_done
    cmp r13d, 32
    jae .xfc_done

    ; Apply style from g_xlsx_xfs[styleIdx]
    mov rax, [pCellStyleTable]
    test rax, rax
    jz .xfc_skip_style
    cmp r14d, [g_xlsx_xf_count]
    jae .xfc_skip_style
    mov ecx, r12d
    shl ecx, 5
    add ecx, r13d
    shl rcx, 4
    add rcx, rax                ; rcx = style entry ptr
    lea rbx, [g_xlsx_xfs + r14*8]

    movzx eax, byte [rbx+6]     ; align
    test al, al
    jz @f
    mov [rcx+12], al
@@:
    movzx eax, word [rbx]       ; fillId
    cmp eax, [g_xlsx_fill_count]
    jae @f
    mov edx, [g_xlsx_fills + rax*4]
    test edx, 80000000h
    jz @f
    and edx, 00FFFFFFh
    mov [rcx], edx
    or dword [rcx+8], 2         ; has_bk
@@:
    movzx eax, word [rbx+2]     ; fontId
    cmp eax, [g_xlsx_font_count]
    jae .xfc_skip_style
    mov edx, [g_xlsx_fonts + rax*4]
    test edx, 40000000h         ; bold
    jz @f
    or dword [rcx+8], 1
@@:
    test edx, 80000000h         ; has_fg
    jz .xfc_skip_style
    and edx, 00FFFFFFh
    mov [rcx+4], edx
    or dword [rcx+8], 4
.xfc_skip_style:

    ; Save formula if present (bit 1)
    test r15d, 2
    jz .xfc_chk_val
    test rdi, rdi
    jz .xfc_chk_val
    cmp byte [rdi], 0
    je .xfc_chk_val
    lea rdx, [g_xlsx_tmp_form]
    mov r8d, 518
    cmp byte [rdi], '='
    je @f
    mov byte [rdx], '='
    inc rdx
    dec r8d
@@:
    mov rcx, rdi
    call XlsxUtf8ToAcp
    mov ecx, r12d
    mov edx, r13d
    lea r8, [g_xlsx_tmp_form]
    call SetCellFormula

.xfc_chk_val:
    cmp r13d, 26
    jg .xfc_done
    test r15d, 1                ; has_val?
    jz .xfc_val_from_form
    mov rcx, rsi
    lea rdx, [g_xlsx_tmp_acp]
    mov r8d, 1024
    call XlsxUtf8ToAcp
    lea rax, [g_xlsx_tmp_acp]
    jmp .xfc_set_lv

.xfc_val_from_form:
    test r15d, 2
    jz .xfc_done
    lea rax, [g_xlsx_tmp_form]

.xfc_set_lv:
    mov dword [lvitem], LVIF_TEXT
    mov dword [lvitem+4], r12d
    mov dword [lvitem+8], r13d
    mov qword [lvitem+24], rax
    mov rcx, [hGrid]
    mov edx, LVM_SETITEMTEXTA
    mov r8d, r12d
    lea r9, [lvitem]
    call [SendMessageA]

.xfc_done:
    mov r15, [rbp-56]
    mov r14, [rbp-48]
    mov r13, [rbp-40]
    mov r12, [rbp-32]
    mov rdi, [rbp-24]
    mov rsi, [rbp-16]
    mov rbx, [rbp-8]
    leave
    ret

; XlsxLoadSheetInMemory(ecx=sheetIdx)
XlsxLoadSheetInMemory:
    push rbp
    mov rbp, rsp
    sub rsp, 80h
    mov [rbp-8], rbx
    mov [rbp-16], rsi
    mov [rbp-24], rdi
    mov [rbp-32], r12
    mov [rbp-40], r13
    mov [rbp-48], r14
    mov [rbp-56], r15

    cmp byte [g_xlsx_mode], 1
    jne .xlm_done
    cmp ecx, [sheet_count]
    jae .xlm_done

    mov eax, ecx
    shl eax, 7
    lea r12, [g_xlsx_sheet_paths + rax]
    xor edx, edx
.xlm_plen:
    cmp byte [r12 + rdx], 0
    je .xlm_plen_ok
    inc edx
    cmp edx, 128
    jb .xlm_plen
.xlm_plen_ok:
    mov qword [rbp-64], 0
    mov rcx, r12
    lea r8, [rbp-64]
    call XlsxExtractEntryAlloc
    test rax, rax
    jz .xlm_done
    mov r13, rax                ; sheetXmlBuf
    mov r14, [rbp-64]           ; sheetXmlLen

    ; Clear styles table
    mov rdi, [pCellStyleTable]
    test rdi, rdi
    jz @f
    mov rcx, 10000 * 32 * 2
    xor eax, eax
    rep stosq
@@:
    ; Clear formulas table and recreate heap
    mov rdi, [pCellFormulaTable]
    test rdi, rdi
    jz @f
    mov rcx, 10000 * 32
    xor eax, eax
    rep stosq
    mov rcx, [hFormulaHeap]
    test rcx, rcx
    jz .xlm_new_heap
    call [HeapDestroy]
.xlm_new_heap:
    xor ecx, ecx
    xor edx, edx
    xor r8d, r8d
    call [HeapCreate]
    mov [hFormulaHeap], rax
@@:
    ; Reset col widths, merges, max row
    mov dword [g_has_custom_col_widths], 0
    mov dword [g_merge_count], 0
    mov dword [g_xlsx_max_row], 0
    lea rdi, [g_col_widths]
    xor eax, eax
    mov ecx, 32
    rep stosd
    lea rdi, [g_merge_records]
    mov ecx, 512
    rep stosq

    ; Parse column widths
    mov rcx, r13
    mov rdx, r14
    lea r8, [g_col_widths]
    mov r9d, 32
    call FasmXlsxParseCols
    test rax, rax
    jz @f
    mov dword [g_has_custom_col_widths], 1
@@:
    ; Parse merges
    mov rcx, r13
    mov rdx, r14
    lea r8, [g_merge_records]
    mov r9d, 512
    call FasmXlsxParseMerges
    mov [g_merge_count], eax

    ; Pass 1: compute max row
    mov eax, [g_xlsx_ss_count]
    mov [rsp+20h], rax
    lea rax, [XlsxCountRowsCb]
    mov [rsp+28h], rax
    mov qword [rsp+30h], 0
    mov rcx, r13
    mov rdx, r14
    mov r8, [g_xlsx_ss_buf]
    mov r9, [g_xlsx_ss_offs]
    call FasmXlsxParseSheetCells

    mov r15d, [g_xlsx_max_row]
    inc r15d
    cmp r15d, 10000
    jle @f
    mov r15d, 10000
@@:
    mov [total_rows], r15d

    ; Reset grid and insert row headers 1..total_rows
    mov rcx, [hGrid]
    mov edx, LVM_DELETEALLITEMS
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]

    xor ebx, ebx
.xlm_ins_rows:
    cmp ebx, r15d
    jge .xlm_rows_ready
    mov eax, ebx
    inc eax
    lea rdi, [szTemp + 12]
    mov byte [rdi], 0
    mov ecx, 10
.xlm_itos:
    xor edx, edx
    div ecx
    add dl, '0'
    dec rdi
    mov [rdi], dl
    test eax, eax
    jnz .xlm_itos
    mov dword [lvitem], LVIF_TEXT
    mov dword [lvitem+4], ebx
    mov dword [lvitem+8], 0
    mov qword [lvitem+24], rdi
    mov rcx, [hGrid]
    mov edx, LVM_INSERTITEMA
    xor r8d, r8d
    lea r9, [lvitem]
    call [SendMessageA]
    inc ebx
    jmp .xlm_ins_rows
.xlm_rows_ready:

    ; Pass 2: fill cells, formulas, and styles
    mov eax, [g_xlsx_ss_count]
    mov [rsp+20h], rax
    lea rax, [XlsxFillCellCb]
    mov [rsp+28h], rax
    mov qword [rsp+30h], 0
    mov rcx, r13
    mov rdx, r14
    mov r8, [g_xlsx_ss_buf]
    mov r9, [g_xlsx_ss_offs]
    call FasmXlsxParseSheetCells

    ; Free sheet XML buffer
    mov rcx, r13
    call [GlobalFree]

    ; Apply merges to pCellStyleTable
    mov rax, [pCellStyleTable]
    test rax, rax
    jz .xlm_merges_done
    xor ebx, ebx
.xlm_m_loop:
    cmp ebx, [g_merge_count]
    jge .xlm_merges_done
    lea rsi, [g_merge_records + rbx*8]
    movzx r8d, word [rsi]
    movzx r9d, word [rsi+2]
    movzx r10d, byte [rsi+4]
    movzx r11d, byte [rsi+5]
    cmp r8d, 10000
    jae .xlm_m_next
    cmp r9d, 10000
    jae .xlm_m_next
    cmp r10d, 32
    jae .xlm_m_next
    cmp r11d, 32
    jae .xlm_m_next
    mov ecx, r8d
    shl ecx, 5
    add ecx, r10d
    shl rcx, 4
    add rcx, [pCellStyleTable]
    or dword [rcx+8], 40h       ; FLAG_MERGE_MASTER
    cmp byte [rcx+12], 0
    jne @f
    mov byte [rcx+12], 2        ; default center
@@:
    mov eax, r11d
    sub eax, r10d
    inc eax
    mov [rcx+15], al
    mov edi, [rcx]
    mov r15d, [rcx+4]
    mov edx, r8d
.xlm_sr:
    cmp edx, r9d
    jg .xlm_m_next
    mov ecx, r10d
.xlm_sc:
    cmp ecx, r11d
    jg .xlm_sr_next
    cmp edx, r8d
    jne @f
    cmp ecx, r10d
    je .xlm_sc_next
@@:
    push rdx
    push rcx
    mov eax, edx
    shl eax, 5
    add eax, ecx
    shl rax, 4
    add rax, [pCellStyleTable]
    or dword [rax+8], 20h       ; FLAG_MERGE_SLAVE
    test edi, edi
    jz @f
    mov [rax], edi
    or dword [rax+8], 2
@@:
    test r15d, r15d
    jz @f
    mov [rax+4], r15d
    or dword [rax+8], 4
@@:
    pop rcx
    pop rdx
.xlm_sc_next:
    inc ecx
    jmp .xlm_sc
.xlm_sr_next:
    inc edx
    jmp .xlm_sr
.xlm_m_next:
    inc ebx
    jmp .xlm_m_loop
.xlm_merges_done:

    call UpdateStatusStats

    ; Apply column widths or autosize
    mov rcx, [hGrid]
    mov edx, 101Eh
    xor r8d, r8d
    mov r9d, -2
    call [SendMessageA]

    cmp dword [g_has_custom_col_widths], 1
    jne .xlm_autosize
    mov ebx, 1
.xlm_cw:
    cmp ebx, 26
    jg .xlm_ui
    mov eax, [g_col_widths + rbx*4]
    test eax, eax
    jz @f
    mov rcx, [hGrid]
    mov edx, 101Eh
    mov r8d, ebx
    mov r9d, eax
    call [SendMessageA]
@@:
    inc ebx
    jmp .xlm_cw

.xlm_autosize:
    mov ebx, 1
.xlm_as:
    cmp ebx, 26
    jg .xlm_ui
    mov rcx, [hGrid]
    mov edx, 101Eh
    mov r8d, ebx
    mov r9d, -1
    call [SendMessageA]
    mov rcx, [hGrid]
    mov edx, 101Dh
    mov r8d, ebx
    xor r9d, r9d
    call [SendMessageA]
    cmp eax, 85
    jge @f
    mov rcx, [hGrid]
    mov edx, 101Eh
    mov r8d, ebx
    mov r9d, 85
    call [SendMessageA]
@@:
    inc ebx
    jmp .xlm_as

.xlm_ui:
    mov dword [cur_row], 0
    mov dword [cur_col], 1
    mov dword [sel_start_row], 0
    mov dword [sel_start_col], 1
    mov dword [sel_end_row], 0
    mov dword [sel_end_col], 1
    call UpdateCellSelectionDisplay
    call SyncListViewItemState
    mov rcx, [hGrid]
    xor edx, edx
    mov r8d, 1
    call [InvalidateRect]

.xlm_done:
    mov r15, [rbp-56]
    mov r14, [rbp-48]
    mov r13, [rbp-40]
    mov r12, [rbp-32]
    mov rdi, [rbp-24]
    mov rsi, [rbp-16]
    mov rbx, [rbp-8]
    leave
    ret

