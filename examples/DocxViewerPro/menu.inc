; ============================================================================
; Word Viewer Pro — Menu Bar & Right-Click Context Menu
; ============================================================================

; =============================================================================
; BuildAppMenu
; Creates the top menu bar (File, Edit, View, Insert, Format, Tools, Help)
; and the right-click context menu for the document editor.
; =============================================================================
BuildAppMenu:
    push rbp
    mov rbp, rsp
    sub rsp, 40h
    mov [rbp-08h], rbx
    mov [rbp-10h], r12

    call [CreateMenu]
    mov [hMenu], rax

    ; 1. File Menu
    call [CreatePopupMenu]
    mov [hSubMenuFile], rax
    mov rbx, rax

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_NEW
    lea r9, [m_new]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_OPEN
    lea r9, [m_open]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_OPEN_DEMO
    lea r9, [m_open_demo]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_SEPARATOR
    xor r8d, r8d
    xor r9, r9
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_SAVE
    lea r9, [m_save]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_SAVEAS
    lea r9, [m_save_as]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_EXPORT_PDF
    lea r9, [m_export_pdf]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_PRINT
    lea r9, [m_print]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_SEPARATOR
    xor r8d, r8d
    xor r9, r9
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_EXIT
    lea r9, [m_exit]
    call [AppendMenuA]

    mov rcx, [hMenu]
    mov edx, MF_POPUP
    mov r8, rbx
    lea r9, [m_file]
    call [AppendMenuA]

    ; 2. Edit Menu
    call [CreatePopupMenu]
    mov [hSubMenuEdit], rax
    mov rbx, rax

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_UNDO
    lea r9, [m_undo]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_REDO
    lea r9, [m_redo]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_SEPARATOR
    xor r8d, r8d
    xor r9, r9
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_CUT
    lea r9, [m_cut]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_COPY
    lea r9, [m_copy]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_PASTE
    lea r9, [m_paste]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_CLEAR
    lea r9, [m_clear]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_SEPARATOR
    xor r8d, r8d
    xor r9, r9
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_SELECT_ALL
    lea r9, [m_sel_all]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_FIND
    lea r9, [m_find]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_REPLACE
    lea r9, [m_replace]
    call [AppendMenuA]

    mov rcx, [hMenu]
    mov edx, MF_POPUP
    mov r8, rbx
    lea r9, [m_edit]
    call [AppendMenuA]

    ; 3. View Menu
    call [CreatePopupMenu]
    mov [hSubMenuView], rax
    mov rbx, rax

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_VIEW_RULER
    lea r9, [m_view_ruler]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_SEPARATOR
    xor r8d, r8d
    xor r9, r9
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_ZOOM_IN
    lea r9, [m_zoom_in]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_ZOOM_OUT
    lea r9, [m_zoom_out]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_ZOOM_100
    lea r9, [m_zoom100]
    call [AppendMenuA]

    mov rcx, [hMenu]
    mov edx, MF_POPUP
    mov r8, rbx
    lea r9, [m_view]
    call [AppendMenuA]

    ; 4. Insert Menu
    call [CreatePopupMenu]
    mov [hSubMenuInsert], rax
    mov rbx, rax

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_INS_BREAK
    lea r9, [m_ins_break]
    call [AppendMenuA]

    ; Table Styles & Borders Cascade
    call [CreatePopupMenu]
    mov [hSubMenuTable], rax
    mov r12, rax

    mov rcx, r12
    mov edx, MF_STRING
    mov r8d, ID_MENU_TBL_DIALOG
    lea r9, [m_tbl_dialog]
    call [AppendMenuA]

    mov rcx, r12
    mov edx, MF_SEPARATOR
    xor r8d, r8d
    xor r9, r9
    call [AppendMenuA]

    mov rcx, r12
    mov edx, MF_STRING
    mov r8d, ID_MENU_TBL_STANDARD
    lea r9, [m_tbl_standard]
    call [AppendMenuA]

    mov rcx, r12
    mov edx, MF_STRING
    mov r8d, ID_MENU_TBL_NO_BORDERS
    lea r9, [m_tbl_noborder]
    call [AppendMenuA]

    mov rcx, r12
    mov edx, MF_STRING
    mov r8d, ID_MENU_TBL_MERGED_HDR
    lea r9, [m_tbl_merged]
    call [AppendMenuA]

    mov rcx, r12
    mov edx, MF_STRING
    mov r8d, ID_MENU_TBL_MERGED_ROWS
    lea r9, [m_tbl_merged_rows]
    call [AppendMenuA]

    mov rcx, r12
    mov edx, MF_STRING
    mov r8d, ID_MENU_TBL_COMPLEX
    lea r9, [m_tbl_complex]
    call [AppendMenuA]

    mov rcx, r12
    mov edx, MF_STRING
    mov r8d, ID_MENU_TBL_ASYM_FORM
    lea r9, [m_tbl_asym]
    call [AppendMenuA]

    mov rcx, r12
    mov edx, MF_STRING
    mov r8d, ID_MENU_TBL_HORIZONTAL
    lea r9, [m_tbl_horiz]
    call [AppendMenuA]

    mov rcx, r12
    mov edx, MF_STRING
    mov r8d, ID_MENU_TBL_OUTLINE
    lea r9, [m_tbl_outline]
    call [AppendMenuA]

    mov rcx, r12
    mov edx, MF_STRING
    mov r8d, ID_MENU_TBL_DOUBLE
    lea r9, [m_tbl_double]
    call [AppendMenuA]

    mov rcx, r12
    mov edx, MF_STRING
    mov r8d, ID_MENU_TBL_DOTTED
    lea r9, [m_tbl_dotted]
    call [AppendMenuA]

    mov rcx, r12
    mov edx, MF_STRING
    mov r8d, ID_MENU_TBL_DASHED
    lea r9, [m_tbl_dashed]
    call [AppendMenuA]

    mov rcx, r12
    mov edx, MF_STRING
    mov r8d, ID_MENU_TBL_THICK
    lea r9, [m_tbl_thick]
    call [AppendMenuA]

    mov rcx, r12
    mov edx, MF_STRING
    mov r8d, ID_MENU_TBL_WAVY
    lea r9, [m_tbl_wavy]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_INS_TABLE
    lea r9, [m_tbl_dialog]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_POPUP
    mov r8, [hSubMenuTable]
    lea r9, [m_tbl_cascade]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_INS_PICTURE
    lea r9, [m_ins_picture]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_INS_TOC
    lea r9, [m_ins_toc]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_SEPARATOR
    xor r8d, r8d
    xor r9, r9
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_INS_DATE
    lea r9, [m_ins_date]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_INS_SYMBOL
    lea r9, [m_ins_symbol]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_INS_COMMENT
    lea r9, [m_ins_comment]
    call [AppendMenuA]

    ; Equation & LaTeX Formulas Cascade
    call [CreatePopupMenu]
    mov [hSubMenuEquation], rax
    mov r12, rax

    mov rcx, r12
    mov edx, MF_STRING
    mov r8d, ID_MENU_EDIT_EQUATION
    lea r9, [m_eq_edit]
    call [AppendMenuA]

    mov rcx, r12
    mov edx, MF_STRING
    mov r8d, ID_MENU_EQ_DIALOG
    lea r9, [m_eq_dialog]
    call [AppendMenuA]

    mov rcx, r12
    mov edx, MF_SEPARATOR
    xor r8d, r8d
    xor r9, r9
    call [AppendMenuA]

    mov rcx, r12
    mov edx, MF_STRING
    mov r8d, ID_MENU_EQ_QUADRATIC
    lea r9, [m_eq_quad]
    call [AppendMenuA]

    mov rcx, r12
    mov edx, MF_STRING
    mov r8d, ID_MENU_EQ_EULER
    lea r9, [m_eq_euler]
    call [AppendMenuA]

    mov rcx, r12
    mov edx, MF_STRING
    mov r8d, ID_MENU_EQ_CIRCLE
    lea r9, [m_eq_circle]
    call [AppendMenuA]

    mov rcx, r12
    mov edx, MF_STRING
    mov r8d, ID_MENU_EQ_PYTHAGORAS
    lea r9, [m_eq_pyth]
    call [AppendMenuA]

    mov rcx, r12
    mov edx, MF_STRING
    mov r8d, ID_MENU_EQ_ENERGY
    lea r9, [m_eq_energy]
    call [AppendMenuA]

    mov rcx, r12
    mov edx, MF_STRING
    mov r8d, ID_MENU_EQ_INTEGRAL
    lea r9, [m_eq_integ]
    call [AppendMenuA]

    mov rcx, r12
    mov edx, MF_STRING
    mov r8d, ID_MENU_EQ_SUM
    lea r9, [m_eq_sum]
    call [AppendMenuA]

    mov rcx, r12
    mov edx, MF_STRING
    mov r8d, ID_MENU_EQ_FRACTION
    lea r9, [m_eq_frac]
    call [AppendMenuA]

    mov rcx, r12
    mov edx, MF_STRING
    mov r8d, ID_MENU_EQ_RADICAL
    lea r9, [m_eq_rad]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_INS_EQUATION
    lea r9, [m_eq_dialog]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_POPUP
    mov r8, [hSubMenuEquation]
    lea r9, [m_eq_cascade]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_INS_FORMULA
    lea r9, [m_ins_formula]
    call [AppendMenuA]

    mov rcx, [hMenu]
    mov edx, MF_POPUP
    mov r8, rbx
    lea r9, [m_insert]
    call [AppendMenuA]

    ; 5. Format Menu
    call [CreatePopupMenu]
    mov [hSubMenuFormat], rax
    mov rbx, rax

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_FMT_BOLD
    lea r9, [m_fmt_bold]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_FMT_ITALIC
    lea r9, [m_fmt_italic]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_FMT_UNDER
    lea r9, [m_fmt_under]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_FMT_STRIKE
    lea r9, [m_fmt_strike]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_SEPARATOR
    xor r8d, r8d
    xor r9, r9
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_FMT_INC
    lea r9, [m_fmt_inc]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_FMT_DEC
    lea r9, [m_fmt_dec]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_SEPARATOR
    xor r8d, r8d
    xor r9, r9
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_ALIGN_L
    lea r9, [m_align_l]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_ALIGN_C
    lea r9, [m_align_c]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_ALIGN_R
    lea r9, [m_align_r]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_ALIGN_J
    lea r9, [m_align_j]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_BULLETS
    lea r9, [m_bullets]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_SEPARATOR
    xor r8d, r8d
    xor r9, r9
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_FONT_COLOR
    lea r9, [m_font_color]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_HIGHLIGHT
    lea r9, [m_highlight]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_HIGHLIGHT_CUSTOM
    lea r9, [m_highlight_custom]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_SEPARATOR
    xor r8d, r8d
    xor r9, r9
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_FONT_DLG
    lea r9, [m_font_dlg]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_PARA_DLG
    lea r9, [m_para_dlg]
    call [AppendMenuA]

    ; Line Spacing Submenu
    call [CreatePopupMenu]
    mov [hSubMenuLineSpacing], rax
    mov r12, rax

    mov rcx, r12
    mov edx, MF_STRING
    mov r8d, ID_MENU_LSPC_10
    lea r9, [m_lspc_10]
    call [AppendMenuA]

    mov rcx, r12
    mov edx, MF_STRING
    mov r8d, ID_MENU_LSPC_115
    lea r9, [m_lspc_115]
    call [AppendMenuA]

    mov rcx, r12
    mov edx, MF_STRING
    mov r8d, ID_MENU_LSPC_15
    lea r9, [m_lspc_15]
    call [AppendMenuA]

    mov rcx, r12
    mov edx, MF_STRING
    mov r8d, ID_MENU_LSPC_20
    lea r9, [m_lspc_20]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_POPUP
    mov r8, [hSubMenuLineSpacing]
    lea r9, [m_linespacing]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_SPC_BEF
    lea r9, [m_spc_bef]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_SPC_AFT
    lea r9, [m_spc_aft]
    call [AppendMenuA]

    mov rcx, [hMenu]
    mov edx, MF_POPUP
    mov r8, rbx
    lea r9, [m_format]
    call [AppendMenuA]

    ; 6. Layout Menu (Orientation & Margins)
    call [CreatePopupMenu]
    mov [hSubMenuOrient], rax
    mov r12, rax

    mov rcx, r12
    mov edx, MF_STRING
    mov r8d, ID_MENU_ORIENT_PORTRAIT
    lea r9, [m_orient_port]
    call [AppendMenuA]

    mov rcx, r12
    mov edx, MF_STRING
    mov r8d, ID_MENU_ORIENT_LANDSCAPE
    lea r9, [m_orient_land]
    call [AppendMenuA]

    call [CreatePopupMenu]
    mov [hSubMenuMargins], rax
    mov r12, rax

    mov rcx, r12
    mov edx, MF_STRING
    mov r8d, ID_MENU_MRG_NORMAL
    lea r9, [m_mrg_norm]
    call [AppendMenuA]

    mov rcx, r12
    mov edx, MF_STRING
    mov r8d, ID_MENU_MRG_NARROW
    lea r9, [m_mrg_narr]
    call [AppendMenuA]

    mov rcx, r12
    mov edx, MF_STRING
    mov r8d, ID_MENU_MRG_WIDE
    lea r9, [m_mrg_wide]
    call [AppendMenuA]

    call [CreatePopupMenu]
    mov [hSubMenuLayout], rax
    mov rbx, rax

    mov rcx, rbx
    mov edx, MF_POPUP
    mov r8, [hSubMenuOrient]
    lea r9, [m_orient_sub]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_POPUP
    mov r8, [hSubMenuMargins]
    lea r9, [m_margins_sub]
    call [AppendMenuA]

    mov rcx, [hMenu]
    mov edx, MF_POPUP
    mov r8, rbx
    lea r9, [m_layout]
    call [AppendMenuA]

    ; 7. Review & Tools Menu
    call [CreatePopupMenu]
    mov [hSubMenuTools], rax
    mov rbx, rax

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_WORD_COUNT
    lea r9, [m_word_count]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_ASM_BENCH
    lea r9, [m_asm_bench]
    call [AppendMenuA]

    mov rcx, [hMenu]
    mov edx, MF_POPUP
    mov r8, rbx
    lea r9, [m_tools]
    call [AppendMenuA]

    ; 7. Help Menu
    call [CreatePopupMenu]
    mov [hSubMenuHelp], rax
    mov rbx, rax

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_SHORTCUTS
    lea r9, [m_shortcuts]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_ASM_INFO
    lea r9, [m_asm_info]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_SEPARATOR
    xor r8d, r8d
    xor r9, r9
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_ABOUT
    lea r9, [m_about]
    call [AppendMenuA]

    mov rcx, [hMenu]
    mov edx, MF_POPUP
    mov r8, rbx
    lea r9, [m_help]
    call [AppendMenuA]

    mov rcx, [hWnd]
    mov rdx, [hMenu]
    call [SetMenu]

    ; 8. Right-Click Context Menu for Document Editor
    call [CreatePopupMenu]
    mov [hContextMenu], rax
    mov rbx, rax

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_CUT
    lea r9, [m_ctx_cut]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_COPY
    lea r9, [m_ctx_copy]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_PASTE
    lea r9, [m_ctx_paste]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_SELECT_ALL
    lea r9, [m_ctx_sel_all]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_SEPARATOR
    xor r8d, r8d
    xor r9, r9
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_FMT_BOLD
    lea r9, [m_ctx_bold]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_FMT_ITALIC
    lea r9, [m_ctx_italic]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_FMT_UNDER
    lea r9, [m_ctx_under]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_BTN_STYLE_H1
    lea r9, [m_ctx_h1]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_BTN_STYLE_NORM
    lea r9, [m_ctx_normal]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_BULLETS
    lea r9, [m_ctx_bullets]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_SEPARATOR
    xor r8d, r8d
    xor r9, r9
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_INS_TABLE
    lea r9, [m_tbl_dialog]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_INS_EQUATION
    lea r9, [m_eq_edit]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_POPUP
    mov r8, [hSubMenuTable]
    lea r9, [m_tbl_cascade]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_WORD_COUNT
    lea r9, [m_ctx_wordcnt]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_FIND
    lea r9, [m_ctx_find]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_REPLACE
    lea r9, [m_ctx_replace]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_SEPARATOR
    xor r8d, r8d
    xor r9, r9
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_FONT_DLG
    lea r9, [m_ctx_font]
    call [AppendMenuA]

    mov rcx, rbx
    mov edx, MF_STRING
    mov r8d, ID_MENU_PARA_DLG
    lea r9, [m_ctx_para]
    call [AppendMenuA]

    ; Dynamically attach 16x16 vector GDI bitmaps to all menus
    call AttachMenuIcons

    mov r12, [rbp-10h]
    mov rbx, [rbp-08h]
    leave
    ret


; =============================================================================
; AttachMenuIcons
; Dynamically creates crisp 16x16 GDI bitmaps and assigns them to menu items
; =============================================================================
AttachMenuIcons:
    push rbp
    mov rbp, rsp
    sub rsp, 80h
    mov [rbp-08h], rbx
    mov [rbp-10h], r12
    mov [rbp-18h], r13
    mov [rbp-20h], r14
    mov [rbp-28h], r15
    mov [rbp-30h], rsi

    ; 1. Get Screen DC
    xor ecx, ecx
    call [GetDC]
    mov r12, rax                ; r12 = hScreenDC

    ; 2. Create Compatible Memory DC
    mov rcx, r12
    call [CreateCompatibleDC]
    mov r13, rax                ; r13 = hMemDC

    ; 3. Create COLOR_MENU background brush
    mov ecx, 4                  ; COLOR_MENU
    call [GetSysColor]
    mov ecx, eax
    call [CreateSolidBrush]
    mov r14, rax                ; r14 = hBrMenuBg

    ; 4. Loop through menu_icon_table
    lea rsi, [menu_icon_table]

.icon_loop:
    mov rax, [rsi]              ; pointer to hSubMenu
    test rax, rax
    jz .done_loop

    mov r15, [rax]              ; r15 = hSubMenu handle
    test r15, r15
    jz .next_item

    ; Create 16x16 compatible bitmap
    mov rcx, r12
    mov edx, 16
    mov r8d, 16
    call [CreateCompatibleBitmap]
    mov rbx, rax                ; rbx = hBitmap

    ; Select bitmap into hMemDC
    mov rcx, r13
    mov rdx, rbx
    call [SelectObject]
    mov [rbp-38h], rax          ; hOldBmp

    ; Fill background with COLOR_MENU
    mov rcx, r13
    lea rdx, [rcMenu16]
    mov r8, r14
    call [FillRect]

    ; Render specific icon
    mov rcx, r13                ; hDC
    mov edx, [rsi+12]           ; icon_type
    call RenderMenuGlyph

    ; Restore old bitmap in hMemDC
    mov rcx, r13
    mov rdx, [rbp-38h]
    call [SelectObject]

    ; SetMenuItemInfoA on submenu
    lea rax, [menuItemInfo]
    mov dword [rax], 80         ; cbSize = 80
    mov dword [rax+4], 80h      ; fMask = MIIM_BITMAP (0x80)
    mov [rax+72], rbx           ; hbmpItem = rbx
    mov rcx, r15                ; hSubMenu
    mov edx, [rsi+8]            ; wID
    xor r8d, r8d                ; fByPosition = FALSE
    mov r9, rax                 ; &menuItemInfo
    call [SetMenuItemInfoA]

.next_item:
    add rsi, 16
    jmp .icon_loop

.done_loop:
    mov rcx, r14
    call [DeleteObject]

    mov rcx, r13
    call [DeleteDC]

    xor ecx, ecx
    mov rdx, r12
    call [ReleaseDC]

    mov rbx, [rbp-08h]
    mov r12, [rbp-10h]
    mov r13, [rbp-18h]
    mov r14, [rbp-20h]
    mov r15, [rbp-28h]
    mov rsi, [rbp-30h]
    leave
    ret


; =============================================================================
; RenderMenuGlyph
; Input: RCX = hDC (16x16), EDX = icon_type (ICO_*)
; =============================================================================
RenderMenuGlyph:
    push rbp
    mov rbp, rsp
    sub rsp, 40h
    mov [rbp-8], rbx
    mov [rbp-10h], r12
    mov [rbp-18h], r13

    mov r12, rcx                ; r12 = hDC
    mov r13d, edx               ; r13d = icon_type

    mov rcx, r12
    mov edx, 1                  ; TRANSPARENT
    call [SetBkMode]

    cmp r13d, ICO_NEW
    je .ico_new
    cmp r13d, ICO_OPEN
    je .ico_open
    cmp r13d, ICO_OPEN_DEMO
    je .ico_open_demo
    cmp r13d, ICO_SAVE
    je .ico_save
    cmp r13d, ICO_SAVEAS
    je .ico_saveas
    cmp r13d, ICO_PRINT
    je .ico_print
    cmp r13d, ICO_EXIT
    je .ico_exit

    cmp r13d, ICO_UNDO
    je .ico_undo
    cmp r13d, ICO_REDO
    je .ico_redo
    cmp r13d, ICO_CUT
    je .ico_cut
    cmp r13d, ICO_COPY
    je .ico_copy
    cmp r13d, ICO_PASTE
    je .ico_paste
    cmp r13d, ICO_CLEAR_FMT
    je .ico_clear_fmt
    cmp r13d, ICO_SELECT_ALL
    je .ico_select_all
    cmp r13d, ICO_FIND
    je .ico_find

    cmp r13d, ICO_RULER
    je .ico_ruler
    cmp r13d, ICO_ZOOM_IN
    je .ico_zoom_in
    cmp r13d, ICO_ZOOM_OUT
    je .ico_zoom_out
    cmp r13d, ICO_ZOOM_100
    je .ico_zoom100

    cmp r13d, ICO_PAGE_BREAK
    je .ico_page_break
    cmp r13d, ICO_TABLE
    je .ico_table
    cmp r13d, ICO_DATE
    je .ico_date
    cmp r13d, ICO_SYMBOL
    je .ico_symbol
    cmp r13d, ICO_TOC
    je .ico_toc
    cmp r13d, ICO_COMMENT
    je .ico_comment

    cmp r13d, ICO_BOLD
    je .ico_bold
    cmp r13d, ICO_ITALIC
    je .ico_italic
    cmp r13d, ICO_UNDER
    je .ico_under
    cmp r13d, ICO_STRIKE
    je .ico_strike
    cmp r13d, ICO_FINC
    je .ico_finc
    cmp r13d, ICO_FDEC
    je .ico_fdec
    cmp r13d, ICO_ALIGN_L
    je .ico_align_l
    cmp r13d, ICO_ALIGN_C
    je .ico_align_c
    cmp r13d, ICO_ALIGN_R
    je .ico_align_r
    cmp r13d, ICO_ALIGN_J
    je .ico_align_j
    cmp r13d, ICO_BULLETS
    je .ico_bullets
    cmp r13d, ICO_FONT_COLOR
    je .ico_font_color
    cmp r13d, ICO_HIGHLIGHT
    je .ico_highlight

    cmp r13d, ICO_WORD_COUNT
    je .ico_word_count
    cmp r13d, ICO_BENCHMARK
    je .ico_benchmark
    cmp r13d, ICO_SHORTCUTS
    je .ico_shortcuts
    cmp r13d, ICO_ASM_INFO
    je .ico_asm_info
    cmp r13d, ICO_ABOUT
    je .ico_about
    cmp r13d, ICO_H1
    je .ico_h1
    cmp r13d, ICO_NORM
    je .ico_norm
    cmp r13d, ICO_EQUATION
    je .ico_equation
    cmp r13d, ICO_FORMULA
    je .ico_formula
    jmp .ico_done

; --- Typography Glyphs ---
.ico_bold:
    mov rcx, r12
    mov rdx, [hFontBold]
    call [SelectObject]
    mov rcx, r12
    mov edx, 00BD5A18h          ; Word Navy Blue
    call [SetTextColor]
    mov rcx, r12
    lea rdx, [szGlyphB]
    mov r8d, -1
    lea r9, [rcMenu16]
    mov dword [rsp+20h], 0825h  ; DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX
    call [DrawTextA]
    jmp .ico_done

.ico_italic:
    mov rcx, r12
    mov rdx, [hFontBoldItalic]
    call [SelectObject]
    mov rcx, r12
    mov edx, 00BD5A18h
    call [SetTextColor]
    mov rcx, r12
    lea rdx, [szGlyphI]
    mov r8d, -1
    lea r9, [rcMenu16]
    mov dword [rsp+20h], 0825h
    call [DrawTextA]
    jmp .ico_done

.ico_under:
    mov rcx, r12
    mov rdx, [hFontBold]
    call [SelectObject]
    mov rcx, r12
    mov edx, 00BD5A18h
    call [SetTextColor]
    mov rcx, r12
    lea rdx, [szGlyphU]
    mov r8d, -1
    lea r9, [rcMenu16]
    mov dword [rsp+20h], 0825h
    call [DrawTextA]

    mov rcx, r12
    mov rdx, [hPenBlue]
    call [SelectObject]
    mov rcx, r12
    mov edx, 3
    mov r8d, 13
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 13
    mov r8d, 13
    call [LineTo]
    jmp .ico_done

.ico_strike:
    mov rcx, r12
    mov rdx, [hFontBold]
    call [SelectObject]
    mov rcx, r12
    mov edx, 00BD5A18h
    call [SetTextColor]
    mov rcx, r12
    lea rdx, [szGlyphS]
    mov r8d, -1
    lea r9, [rcMenu16]
    mov dword [rsp+20h], 0825h
    call [DrawTextA]

    mov rcx, r12
    mov rdx, [hPenBlue]
    call [SelectObject]
    mov rcx, r12
    mov edx, 2
    mov r8d, 8
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 14
    mov r8d, 8
    call [LineTo]
    jmp .ico_done

.ico_finc:
    mov rcx, r12
    mov rdx, [hFontBold]
    call [SelectObject]
    mov rcx, r12
    mov edx, 00202020h
    call [SetTextColor]
    mov rcx, r12
    lea rdx, [szGlyphA]
    mov r8d, -1
    lea r9, [rcMenu16]
    mov dword [rsp+20h], 0825h
    call [DrawTextA]

    mov rcx, r12
    mov rdx, [hPenGreen]
    call [SelectObject]
    mov rcx, r12
    mov edx, 13
    mov r8d, 2
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 13
    mov r8d, 8
    call [LineTo]
    mov rcx, r12
    mov edx, 11
    mov r8d, 4
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 15
    mov r8d, 4
    call [LineTo]
    jmp .ico_done

.ico_fdec:
    mov rcx, r12
    mov rdx, [hFontSmall]
    call [SelectObject]
    mov rcx, r12
    mov edx, 00202020h
    call [SetTextColor]
    mov rcx, r12
    lea rdx, [szGlypha]
    mov r8d, -1
    lea r9, [rcMenu16]
    mov dword [rsp+20h], 0825h
    call [DrawTextA]

    mov rcx, r12
    mov rdx, [hPenRed]
    call [SelectObject]
    mov rcx, r12
    mov edx, 11
    mov r8d, 4
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 15
    mov r8d, 4
    call [LineTo]
    jmp .ico_done

.ico_align_l:
    mov rcx, r12
    mov rdx, [hPenDark]
    call [SelectObject]
    mov rcx, r12
    mov edx, 2
    mov r8d, 3
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 14
    mov r8d, 3
    call [LineTo]
    mov rcx, r12
    mov edx, 2
    mov r8d, 6
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 9
    mov r8d, 6
    call [LineTo]
    mov rcx, r12
    mov edx, 2
    mov r8d, 9
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 14
    mov r8d, 9
    call [LineTo]
    mov rcx, r12
    mov edx, 2
    mov r8d, 12
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 7
    mov r8d, 12
    call [LineTo]
    jmp .ico_done

.ico_align_c:
    mov rcx, r12
    mov rdx, [hPenDark]
    call [SelectObject]
    mov rcx, r12
    mov edx, 2
    mov r8d, 3
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 14
    mov r8d, 3
    call [LineTo]
    mov rcx, r12
    mov edx, 4
    mov r8d, 6
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 12
    mov r8d, 6
    call [LineTo]
    mov rcx, r12
    mov edx, 2
    mov r8d, 9
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 14
    mov r8d, 9
    call [LineTo]
    mov rcx, r12
    mov edx, 5
    mov r8d, 12
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 11
    mov r8d, 12
    call [LineTo]
    jmp .ico_done

.ico_align_r:
    mov rcx, r12
    mov rdx, [hPenDark]
    call [SelectObject]
    mov rcx, r12
    mov edx, 2
    mov r8d, 3
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 14
    mov r8d, 3
    call [LineTo]
    mov rcx, r12
    mov edx, 7
    mov r8d, 6
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 14
    mov r8d, 6
    call [LineTo]
    mov rcx, r12
    mov edx, 2
    mov r8d, 9
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 14
    mov r8d, 9
    call [LineTo]
    mov rcx, r12
    mov edx, 9
    mov r8d, 12
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 14
    mov r8d, 12
    call [LineTo]
    jmp .ico_done

.ico_align_j:
    mov rcx, r12
    mov rdx, [hPenDark]
    call [SelectObject]
    mov rcx, r12
    mov edx, 2
    mov r8d, 3
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 14
    mov r8d, 3
    call [LineTo]
    mov rcx, r12
    mov edx, 2
    mov r8d, 6
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 14
    mov r8d, 6
    call [LineTo]
    mov rcx, r12
    mov edx, 2
    mov r8d, 9
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 14
    mov r8d, 9
    call [LineTo]
    mov rcx, r12
    mov edx, 2
    mov r8d, 12
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 14
    mov r8d, 12
    call [LineTo]
    jmp .ico_done

.ico_bullets:
    mov rcx, r12
    mov rdx, [hPenBlue]
    call [SelectObject]
    mov rcx, r12
    mov rdx, [hBrBlue]
    call [SelectObject]
    mov rcx, r12
    mov edx, 2
    mov r8d, 3
    mov r9d, 5
    mov dword [rsp+20h], 6
    call [Rectangle]
    mov rcx, r12
    mov edx, 2
    mov r8d, 7
    mov r9d, 5
    mov dword [rsp+20h], 10
    call [Rectangle]
    mov rcx, r12
    mov edx, 2
    mov r8d, 11
    mov r9d, 5
    mov dword [rsp+20h], 14
    call [Rectangle]

    mov rcx, r12
    mov rdx, [hPenDark]
    call [SelectObject]
    mov rcx, r12
    mov edx, 7
    mov r8d, 4
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 14
    mov r8d, 4
    call [LineTo]
    mov rcx, r12
    mov edx, 7
    mov r8d, 8
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 14
    mov r8d, 8
    call [LineTo]
    mov rcx, r12
    mov edx, 7
    mov r8d, 12
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 14
    mov r8d, 12
    call [LineTo]
    jmp .ico_done

.ico_font_color:
    mov rcx, r12
    mov rdx, [hFontBold]
    call [SelectObject]
    mov rcx, r12
    mov edx, 00202020h
    call [SetTextColor]
    mov rcx, r12
    lea rdx, [szGlyphA]
    mov r8d, -1
    lea r9, [rcMenu16]
    mov dword [rsp+20h], 0825h
    call [DrawTextA]

    mov rcx, r12
    mov rdx, [hPenRed]
    call [SelectObject]
    mov rcx, r12
    mov rdx, [hBrRed]
    call [SelectObject]
    mov rcx, r12
    mov edx, 2
    mov r8d, 12
    mov r9d, 14
    mov dword [rsp+20h], 15
    call [Rectangle]
    jmp .ico_done

.ico_highlight:
    mov rcx, r12
    mov rdx, [hPenYellow]
    call [SelectObject]
    mov rcx, r12
    mov rdx, [hBrYellow]
    call [SelectObject]
    mov rcx, r12
    mov edx, 3
    mov r8d, 7
    mov r9d, 13
    mov dword [rsp+20h], 14
    call [Rectangle]

    mov rcx, r12
    mov rdx, [hPenDark]
    call [SelectObject]
    mov rcx, r12
    mov edx, 3
    mov r8d, 7
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 8
    mov r8d, 2
    call [LineTo]
    mov rcx, r12
    mov edx, 13
    mov r8d, 7
    call [LineTo]
    jmp .ico_done

; --- File Commands ---
.ico_new:
    mov rcx, r12
    mov rdx, [hPenDark]
    call [SelectObject]
    mov rcx, r12
    mov rdx, [hBrWhite]
    call [SelectObject]
    mov rcx, r12
    mov edx, 3
    mov r8d, 2
    mov r9d, 13
    mov dword [rsp+20h], 14
    call [Rectangle]
    mov rcx, r12
    mov edx, 9
    mov r8d, 2
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 13
    mov r8d, 6
    call [LineTo]
    jmp .ico_done

.ico_open:
    mov rcx, r12
    mov rdx, [hPenOrange]
    call [SelectObject]
    mov rcx, r12
    mov rdx, [hBrOrange]
    call [SelectObject]
    mov rcx, r12
    mov edx, 2
    mov r8d, 5
    mov r9d, 14
    mov dword [rsp+20h], 13
    call [Rectangle]
    mov rcx, r12
    mov edx, 2
    mov r8d, 3
    mov r9d, 7
    mov dword [rsp+20h], 6
    call [Rectangle]
    jmp .ico_done

.ico_open_demo:
    mov rcx, r12
    mov rdx, [hPenBlue]
    call [SelectObject]
    mov rcx, r12
    mov rdx, [hBrWhite]
    call [SelectObject]
    mov rcx, r12
    mov edx, 3
    mov r8d, 2
    mov r9d, 13
    mov dword [rsp+20h], 14
    call [Rectangle]

    mov rcx, r12
    mov rdx, [hPenBlue]
    call [SelectObject]
    mov rcx, r12
    mov edx, 5
    mov r8d, 5
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 11
    mov r8d, 5
    call [LineTo]
    mov rcx, r12
    mov edx, 5
    mov r8d, 8
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 11
    mov r8d, 8
    call [LineTo]
    mov rcx, r12
    mov edx, 5
    mov r8d, 11
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 9
    mov r8d, 11
    call [LineTo]
    jmp .ico_done

.ico_save:
    mov rcx, r12
    mov rdx, [hPenBlue]
    call [SelectObject]
    mov rcx, r12
    mov rdx, [hBrBlue]
    call [SelectObject]
    mov rcx, r12
    mov edx, 2
    mov r8d, 2
    mov r9d, 14
    mov dword [rsp+20h], 14
    call [Rectangle]

    mov rcx, r12
    mov rdx, [hPenWhite]
    call [SelectObject]
    mov rcx, r12
    mov rdx, [hBrWhite]
    call [SelectObject]
    mov rcx, r12
    mov edx, 4
    mov r8d, 2
    mov r9d, 12
    mov dword [rsp+20h], 7
    call [Rectangle]
    jmp .ico_done

.ico_saveas:
    mov rcx, r12
    mov rdx, [hPenBlue]
    call [SelectObject]
    mov rcx, r12
    mov rdx, [hBrBlue]
    call [SelectObject]
    mov rcx, r12
    mov edx, 2
    mov r8d, 2
    mov r9d, 14
    mov dword [rsp+20h], 14
    call [Rectangle]

    mov rcx, r12
    mov rdx, [hPenWhite]
    call [SelectObject]
    mov rcx, r12
    mov rdx, [hBrWhite]
    call [SelectObject]
    mov rcx, r12
    mov edx, 4
    mov r8d, 2
    mov r9d, 12
    mov dword [rsp+20h], 7
    call [Rectangle]

    mov rcx, r12
    mov rdx, [hPenOrange]
    call [SelectObject]
    mov rcx, r12
    mov edx, 10
    mov r8d, 10
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 14
    mov r8d, 14
    call [LineTo]
    jmp .ico_done

.ico_print:
    mov rcx, r12
    mov rdx, [hPenDark]
    call [SelectObject]
    mov rcx, r12
    mov rdx, [hBrWhite]
    call [SelectObject]
    mov rcx, r12
    mov edx, 3
    mov r8d, 5
    mov r9d, 13
    mov dword [rsp+20h], 12
    call [Rectangle]
    mov rcx, r12
    mov edx, 5
    mov r8d, 2
    mov r9d, 11
    mov dword [rsp+20h], 5
    call [Rectangle]
    mov rcx, r12
    mov edx, 5
    mov r8d, 10
    mov r9d, 11
    mov dword [rsp+20h], 14
    call [Rectangle]
    jmp .ico_done

.ico_exit:
    mov rcx, r12
    mov rdx, [hPenRed]
    call [SelectObject]
    mov rcx, r12
    mov rdx, [hBrWhite]
    call [SelectObject]
    mov rcx, r12
    mov edx, 2
    mov r8d, 2
    mov r9d, 9
    mov dword [rsp+20h], 14
    call [Rectangle]

    mov rcx, r12
    mov rdx, [hPenRed]
    call [SelectObject]
    mov rcx, r12
    mov edx, 6
    mov r8d, 8
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 14
    mov r8d, 8
    call [LineTo]
    mov rcx, r12
    mov edx, 11
    mov r8d, 5
    call [LineTo]
    mov rcx, r12
    mov edx, 14
    mov r8d, 8
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 11
    mov r8d, 11
    call [LineTo]
    jmp .ico_done

; --- Clipboard & Edit Commands ---
.ico_undo:
    mov rcx, r12
    mov rdx, [hPenBlue]
    call [SelectObject]
    mov rcx, r12
    mov edx, 13
    mov r8d, 12
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 13
    mov r8d, 8
    call [LineTo]
    mov rcx, r12
    mov edx, 6
    mov r8d, 8
    call [LineTo]
    mov rcx, r12
    mov edx, 9
    mov r8d, 5
    call [LineTo]
    mov rcx, r12
    mov edx, 6
    mov r8d, 8
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 9
    mov r8d, 11
    call [LineTo]
    jmp .ico_done

.ico_redo:
    mov rcx, r12
    mov rdx, [hPenBlue]
    call [SelectObject]
    mov rcx, r12
    mov edx, 3
    mov r8d, 12
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 3
    mov r8d, 8
    call [LineTo]
    mov rcx, r12
    mov edx, 10
    mov r8d, 8
    call [LineTo]
    mov rcx, r12
    mov edx, 7
    mov r8d, 5
    call [LineTo]
    mov rcx, r12
    mov edx, 10
    mov r8d, 8
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 7
    mov r8d, 11
    call [LineTo]
    jmp .ico_done

.ico_cut:
    mov rcx, r12
    mov rdx, [hPenRed]
    call [SelectObject]
    mov rcx, r12
    mov edx, 3
    mov r8d, 3
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 13
    mov r8d, 13
    call [LineTo]
    mov rcx, r12
    mov edx, 13
    mov r8d, 3
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 3
    mov r8d, 13
    call [LineTo]
    jmp .ico_done

.ico_copy:
    mov rcx, r12
    mov rdx, [hPenBlue]
    call [SelectObject]
    mov rcx, r12
    mov rdx, [hBrWhite]
    call [SelectObject]
    mov rcx, r12
    mov edx, 2
    mov r8d, 2
    mov r9d, 10
    mov dword [rsp+20h], 11
    call [Rectangle]
    mov rcx, r12
    mov edx, 6
    mov r8d, 5
    mov r9d, 14
    mov dword [rsp+20h], 14
    call [Rectangle]
    jmp .ico_done

.ico_paste:
    mov rcx, r12
    mov rdx, [hPenOrange]
    call [SelectObject]
    mov rcx, r12
    mov rdx, [hBrOrange]
    call [SelectObject]
    mov rcx, r12
    mov edx, 4
    mov r8d, 3
    mov r9d, 13
    mov dword [rsp+20h], 14
    call [Rectangle]
    mov rcx, r12
    mov rdx, [hPenDark]
    call [SelectObject]
    mov rcx, r12
    mov rdx, [hBrWhite]
    call [SelectObject]
    mov rcx, r12
    mov edx, 6
    mov r8d, 1
    mov r9d, 11
    mov dword [rsp+20h], 4
    call [Rectangle]
    jmp .ico_done

.ico_clear_fmt:
    mov rcx, r12
    mov rdx, [hFontBold]
    call [SelectObject]
    mov rcx, r12
    mov edx, 00202020h
    call [SetTextColor]
    mov rcx, r12
    lea rdx, [szGlyphA]
    mov r8d, -1
    lea r9, [rcMenu16]
    mov dword [rsp+20h], 0825h
    call [DrawTextA]
    mov rcx, r12
    mov rdx, [hPenRed]
    call [SelectObject]
    mov rcx, r12
    mov edx, 2
    mov r8d, 13
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 14
    mov r8d, 3
    call [LineTo]
    jmp .ico_done

.ico_select_all:
    mov rcx, r12
    mov rdx, [hPenBlue]
    call [SelectObject]
    mov rcx, r12
    mov rdx, [hBrWhite]
    call [SelectObject]
    mov rcx, r12
    mov edx, 2
    mov r8d, 2
    mov r9d, 14
    mov dword [rsp+20h], 14
    call [Rectangle]
    mov rcx, r12
    mov edx, 8
    mov r8d, 2
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 8
    mov r8d, 14
    call [LineTo]
    mov rcx, r12
    mov edx, 2
    mov r8d, 8
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 14
    mov r8d, 8
    call [LineTo]
    jmp .ico_done

.ico_find:
    mov rcx, r12
    mov rdx, [hPenDark]
    call [SelectObject]
    mov rcx, r12
    mov rdx, [hBrWhite]
    call [SelectObject]
    mov rcx, r12
    mov edx, 3
    mov r8d, 3
    mov r9d, 11
    mov dword [rsp+20h], 11
    call [Ellipse]
    mov rcx, r12
    mov edx, 9
    mov r8d, 9
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 14
    mov r8d, 14
    call [LineTo]
    jmp .ico_done

; --- View Commands ---
.ico_ruler:
    mov rcx, r12
    mov rdx, [hPenDark]
    call [SelectObject]
    mov rcx, r12
    mov rdx, [hBrWhite]
    call [SelectObject]
    mov rcx, r12
    mov edx, 2
    mov r8d, 5
    mov r9d, 14
    mov dword [rsp+20h], 11
    call [Rectangle]
    mov rcx, r12
    mov edx, 5
    mov r8d, 5
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 5
    mov r8d, 8
    call [LineTo]
    mov rcx, r12
    mov edx, 8
    mov r8d, 5
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 8
    mov r8d, 9
    call [LineTo]
    mov rcx, r12
    mov edx, 11
    mov r8d, 5
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 11
    mov r8d, 8
    call [LineTo]
    jmp .ico_done

.ico_zoom_in:
    mov rcx, r12
    mov rdx, [hPenBlue]
    call [SelectObject]
    mov rcx, r12
    mov rdx, [hBrWhite]
    call [SelectObject]
    mov rcx, r12
    mov edx, 2
    mov r8d, 2
    mov r9d, 11
    mov dword [rsp+20h], 11
    call [Ellipse]
    mov rcx, r12
    mov edx, 9
    mov r8d, 9
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 14
    mov r8d, 14
    call [LineTo]
    mov rcx, r12
    mov edx, 4
    mov r8d, 6
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 9
    mov r8d, 6
    call [LineTo]
    mov rcx, r12
    mov edx, 6
    mov r8d, 4
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 6
    mov r8d, 9
    call [LineTo]
    jmp .ico_done

.ico_zoom_out:
    mov rcx, r12
    mov rdx, [hPenBlue]
    call [SelectObject]
    mov rcx, r12
    mov rdx, [hBrWhite]
    call [SelectObject]
    mov rcx, r12
    mov edx, 2
    mov r8d, 2
    mov r9d, 11
    mov dword [rsp+20h], 11
    call [Ellipse]
    mov rcx, r12
    mov edx, 9
    mov r8d, 9
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 14
    mov r8d, 14
    call [LineTo]
    mov rcx, r12
    mov edx, 4
    mov r8d, 6
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 9
    mov r8d, 6
    call [LineTo]
    jmp .ico_done

.ico_zoom100:
    mov rcx, r12
    mov rdx, [hPenBlue]
    call [SelectObject]
    mov rcx, r12
    mov rdx, [hBrWhite]
    call [SelectObject]
    mov rcx, r12
    mov edx, 2
    mov r8d, 2
    mov r9d, 12
    mov dword [rsp+20h], 12
    call [Ellipse]
    mov rcx, r12
    mov edx, 10
    mov r8d, 10
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 14
    mov r8d, 14
    call [LineTo]
    mov rcx, r12
    mov rdx, [hFontSmall]
    call [SelectObject]
    mov rcx, r12
    mov edx, 00BD5A18h
    call [SetTextColor]
    mov rcx, r12
    lea rdx, [szGlyph1]
    mov r8d, -1
    lea r9, [rcMenu16]
    mov dword [rsp+20h], 0825h
    call [DrawTextA]
    jmp .ico_done

; --- Insert Commands ---
.ico_page_break:
    mov rcx, r12
    mov rdx, [hPenBlue]
    call [SelectObject]
    mov rcx, r12
    mov rdx, [hBrWhite]
    call [SelectObject]
    mov rcx, r12
    mov edx, 3
    mov r8d, 2
    mov r9d, 13
    mov dword [rsp+20h], 6
    call [Rectangle]
    mov rcx, r12
    mov edx, 3
    mov r8d, 10
    mov r9d, 13
    mov dword [rsp+20h], 14
    call [Rectangle]
    mov rcx, r12
    mov rdx, [hPenRed]
    call [SelectObject]
    mov rcx, r12
    mov edx, 2
    mov r8d, 8
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 5
    mov r8d, 8
    call [LineTo]
    mov rcx, r12
    mov edx, 7
    mov r8d, 8
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 10
    mov r8d, 8
    call [LineTo]
    mov rcx, r12
    mov edx, 12
    mov r8d, 8
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 15
    mov r8d, 8
    call [LineTo]
    jmp .ico_done

.ico_table:
    mov rcx, r12
    mov rdx, [hPenBlue]
    call [SelectObject]
    mov rcx, r12
    mov rdx, [hBrWhite]
    call [SelectObject]
    mov rcx, r12
    mov edx, 2
    mov r8d, 2
    mov r9d, 14
    mov dword [rsp+20h], 14
    call [Rectangle]
    mov rcx, r12
    mov edx, 2
    mov r8d, 8
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 14
    mov r8d, 8
    call [LineTo]
    mov rcx, r12
    mov edx, 8
    mov r8d, 2
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 8
    mov r8d, 14
    call [LineTo]
    jmp .ico_done

.ico_equation:
    mov rcx, r12
    mov rdx, [hPenBlue]
    call [SelectObject]
    mov rcx, r12
    mov edx, 3
    mov r8d, 4
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 13
    mov r8d, 4
    call [LineTo]
    mov rcx, r12
    mov edx, 5
    mov r8d, 4
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 5
    mov r8d, 13
    call [LineTo]
    mov rcx, r12
    mov edx, 10
    mov r8d, 4
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 10
    mov r8d, 11
    call [LineTo]
    mov rcx, r12
    mov edx, 12
    mov r8d, 13
    call [LineTo]
    jmp .ico_done

.ico_formula:
    mov rcx, r12
    mov rdx, [hPenGreen]
    call [SelectObject]
    mov rcx, r12
    mov edx, 12
    mov r8d, 3
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 4
    mov r8d, 3
    call [LineTo]
    mov rcx, r12
    mov edx, 8
    mov r8d, 8
    call [LineTo]
    mov rcx, r12
    mov edx, 4
    mov r8d, 13
    call [LineTo]
    mov rcx, r12
    mov edx, 12
    mov r8d, 13
    call [LineTo]
    jmp .ico_done

.ico_date:
    mov rcx, r12
    mov rdx, [hPenDark]
    call [SelectObject]
    mov rcx, r12
    mov rdx, [hBrWhite]
    call [SelectObject]
    mov rcx, r12
    mov edx, 2
    mov r8d, 3
    mov r9d, 14
    mov dword [rsp+20h], 14
    call [Rectangle]
    mov rcx, r12
    mov rdx, [hPenRed]
    call [SelectObject]
    mov rcx, r12
    mov rdx, [hBrRed]
    call [SelectObject]
    mov rcx, r12
    mov edx, 2
    mov r8d, 3
    mov r9d, 14
    mov dword [rsp+20h], 6
    call [Rectangle]
    mov rcx, r12
    mov rdx, [hFontSmall]
    call [SelectObject]
    mov rcx, r12
    mov edx, 00202020h
    call [SetTextColor]
    mov rcx, r12
    lea rdx, [szGlyphCal]
    mov r8d, -1
    lea r9, [rcMenu16]
    mov dword [rsp+20h], 0825h
    call [DrawTextA]
    jmp .ico_done

.ico_symbol:
    mov rcx, r12
    mov rdx, [hFontBold]
    call [SelectObject]
    mov rcx, r12
    mov edx, 00BD5A18h
    call [SetTextColor]
    mov rcx, r12
    lea rdx, [szGlyphABC]
    mov r8d, -1
    lea r9, [rcMenu16]
    mov dword [rsp+20h], 0825h
    call [DrawTextA]
    jmp .ico_done

.ico_toc:
    mov rcx, r12
    mov rdx, [hPenBlue]
    call [SelectObject]
    mov rcx, r12
    mov rdx, [hBrBlue]
    call [SelectObject]
    mov rcx, r12
    mov edx, 2
    mov r8d, 3
    mov r9d, 4
    mov dword [rsp+20h], 5
    call [Rectangle]
    mov rcx, r12
    mov edx, 2
    mov r8d, 7
    mov r9d, 4
    mov dword [rsp+20h], 9
    call [Rectangle]
    mov rcx, r12
    mov edx, 2
    mov r8d, 11
    mov r9d, 4
    mov dword [rsp+20h], 13
    call [Rectangle]

    mov rcx, r12
    mov rdx, [hPenDark]
    call [SelectObject]
    mov rcx, r12
    mov edx, 6
    mov r8d, 4
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 14
    mov r8d, 4
    call [LineTo]
    mov rcx, r12
    mov edx, 6
    mov r8d, 8
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 14
    mov r8d, 8
    call [LineTo]
    mov rcx, r12
    mov edx, 6
    mov r8d, 12
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 14
    mov r8d, 12
    call [LineTo]
    jmp .ico_done

.ico_comment:
    mov rcx, r12
    mov rdx, [hPenBlue]
    call [SelectObject]
    mov rcx, r12
    mov rdx, [hBrWhite]
    call [SelectObject]
    sub rsp, 20h
    mov rcx, r12
    mov edx, 2
    mov r8d, 2
    mov r9d, 14
    mov dword [rsp+20h], 11
    mov dword [rsp+28h], 3
    mov dword [rsp+30h], 3
    call [RoundRect]
    add rsp, 20h
    mov rcx, r12
    mov edx, 4
    mov r8d, 11
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 4
    mov r8d, 14
    call [LineTo]
    mov rcx, r12
    mov edx, 7
    mov r8d, 11
    call [LineTo]
    jmp .ico_done

; --- Tools & Help ---
.ico_word_count:
    mov rcx, r12
    mov rdx, [hPenBlue]
    call [SelectObject]
    mov rcx, r12
    mov rdx, [hBrWhite]
    call [SelectObject]
    mov rcx, r12
    mov edx, 2
    mov r8d, 2
    mov r9d, 14
    mov dword [rsp+20h], 14
    call [Rectangle]
    mov rcx, r12
    mov rdx, [hFontSmall]
    call [SelectObject]
    mov rcx, r12
    mov edx, 00BD5A18h
    call [SetTextColor]
    mov rcx, r12
    lea rdx, [szGlyph123]
    mov r8d, -1
    lea r9, [rcMenu16]
    mov dword [rsp+20h], 0825h
    call [DrawTextA]
    jmp .ico_done

.ico_benchmark:
    mov rcx, r12
    mov rdx, [hPenOrange]
    call [SelectObject]
    mov rcx, r12
    mov rdx, [hBrWhite]
    call [SelectObject]
    mov rcx, r12
    mov edx, 2
    mov r8d, 2
    mov r9d, 14
    mov dword [rsp+20h], 14
    call [Ellipse]
    mov rcx, r12
    mov rdx, [hPenRed]
    call [SelectObject]
    mov rcx, r12
    mov edx, 8
    mov r8d, 8
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 12
    mov r8d, 4
    call [LineTo]
    jmp .ico_done

.ico_shortcuts:
    mov rcx, r12
    mov rdx, [hPenDark]
    call [SelectObject]
    mov rcx, r12
    mov rdx, [hBrWhite]
    call [SelectObject]
    mov rcx, r12
    mov edx, 2
    mov r8d, 4
    mov r9d, 14
    mov dword [rsp+20h], 12
    call [Rectangle]
    mov rcx, r12
    mov edx, 5
    mov r8d, 4
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 5
    mov r8d, 12
    call [LineTo]
    mov rcx, r12
    mov edx, 8
    mov r8d, 4
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 8
    mov r8d, 12
    call [LineTo]
    mov rcx, r12
    mov edx, 11
    mov r8d, 4
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 11
    mov r8d, 12
    call [LineTo]
    jmp .ico_done

.ico_asm_info:
    mov rcx, r12
    mov rdx, [hPenGreen]
    call [SelectObject]
    mov rcx, r12
    mov rdx, [hBrGreen]
    call [SelectObject]
    mov rcx, r12
    mov edx, 4
    mov r8d, 4
    mov r9d, 12
    mov dword [rsp+20h], 12
    call [Rectangle]
    mov rcx, r12
    mov rdx, [hPenDark]
    call [SelectObject]
    mov rcx, r12
    mov edx, 2
    mov r8d, 6
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 4
    mov r8d, 6
    call [LineTo]
    mov rcx, r12
    mov edx, 2
    mov r8d, 10
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 4
    mov r8d, 10
    call [LineTo]
    mov rcx, r12
    mov edx, 12
    mov r8d, 6
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 14
    mov r8d, 6
    call [LineTo]
    mov rcx, r12
    mov edx, 12
    mov r8d, 10
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 14
    mov r8d, 10
    call [LineTo]
    jmp .ico_done

.ico_about:
    mov rcx, r12
    mov rdx, [hPenBlue]
    call [SelectObject]
    mov rcx, r12
    mov rdx, [hBrBlue]
    call [SelectObject]
    mov rcx, r12
    mov edx, 2
    mov r8d, 2
    mov r9d, 14
    mov dword [rsp+20h], 14
    call [Ellipse]
    mov rcx, r12
    mov rdx, [hFontSmall]
    call [SelectObject]
    mov rcx, r12
    mov edx, 00FFFFFFh
    call [SetTextColor]
    mov rcx, r12
    lea rdx, [szGlyphW]
    mov r8d, -1
    lea r9, [rcMenu16]
    mov dword [rsp+20h], 0825h
    call [DrawTextA]
    jmp .ico_done

.ico_h1:
    mov rcx, r12
    mov rdx, [hFontBold]
    call [SelectObject]
    mov rcx, r12
    mov edx, 00BD5A18h
    call [SetTextColor]
    mov rcx, r12
    lea rdx, [szGlyphH1]
    mov r8d, -1
    lea r9, [rcMenu16]
    mov dword [rsp+20h], 0825h
    call [DrawTextA]
    jmp .ico_done

.ico_norm:
    mov rcx, r12
    mov rdx, [hPenDark]
    call [SelectObject]
    mov rcx, r12
    mov edx, 2
    mov r8d, 4
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 14
    mov r8d, 4
    call [LineTo]
    mov rcx, r12
    mov edx, 2
    mov r8d, 8
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 14
    mov r8d, 8
    call [LineTo]
    mov rcx, r12
    mov edx, 2
    mov r8d, 12
    xor r9, r9
    call [MoveToEx]
    mov rcx, r12
    mov edx, 10
    mov r8d, 12
    call [LineTo]
    jmp .ico_done

.ico_done:
    mov rbx, [rbp-8]
    mov r12, [rbp-10h]
    mov r13, [rbp-18h]
    leave
    ret

