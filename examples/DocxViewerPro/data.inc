; ============================================================================
; Word Viewer Pro - Initialized Data Section (Word 365 Light Theme)
; ============================================================================

section '.data' data readable writeable

    class_name          db 'WordViewerPro_ASM64', 0
    wnd_title           db 'Word Viewer Pro - Document1 [x64 FASM Native Edition]', 0
    fmt_title_opened    db 'Word Viewer Pro - [%s] [x64 FASM Native Edition]', 0

    msftedit_dll        db 'Msftedit.dll', 0
    richedit20_dll      db 'Riched20.dll', 0
    richedit50_class    db 'RICHEDIT50W', 0
    align 2
    richedit50_class_w  du 'RICHEDIT50W', 0
    richedit20_class    db 'RichEdit20A', 0
    tab_class           db 'SysTabControl32', 0
    statusbar_class     db 'msctls_statusbar32', 0
    edit_class          db 'EDIT', 0
    btn_class           db 'BUTTON', 0
    combo_class         db 'COMBOBOX', 0
    combobox_class      db 'COMBOBOX', 0
    static_class        db 'STATIC', 0
    scrollbar_class     db 'SCROLLBAR', 0

    font_ui_name        db 'Segoe UI', 0
    font_doc_name       db 'Calibri', 0
    font_mono_name      db 'Consolas', 0
    font_serif_name     db 'Times New Roman', 0
    font_arial_name     db 'Arial', 0
    font_georgia_name   db 'Georgia', 0

    ; Font combo items (24 standard Microsoft Office / Word 365 fonts)
    fnt_aptos           db 'Aptos', 0
    fnt_aptos_disp      db 'Aptos Display', 0
    fnt_calibri         db 'Calibri', 0
    fnt_calibri_light   db 'Calibri Light', 0
    fnt_segoe           db 'Segoe UI', 0
    fnt_segoe_semi      db 'Segoe UI Semibold', 0
    fnt_arial           db 'Arial', 0
    fnt_arial_black     db 'Arial Black', 0
    fnt_times           db 'Times New Roman', 0
    fnt_georgia         db 'Georgia', 0
    fnt_cambria         db 'Cambria', 0
    fnt_cambria_math    db 'Cambria Math', 0
    fnt_garamond        db 'Garamond', 0
    fnt_consolas        db 'Consolas', 0
    fnt_courier         db 'Courier New', 0
    fnt_verdana         db 'Verdana', 0
    fnt_trebuchet       db 'Trebuchet MS', 0
    fnt_comic           db 'Comic Sans MS', 0
    fnt_tahoma          db 'Tahoma', 0
    fnt_century         db 'Century Gothic', 0
    fnt_franklin        db 'Franklin Gothic Medium', 0
    fnt_palatino        db 'Palatino Linotype', 0
    fnt_book_antiq      db 'Book Antiqua', 0
    fnt_impact          db 'Impact', 0

    font_names_table:
        dq fnt_aptos, fnt_aptos_disp, fnt_calibri, fnt_calibri_light
        dq fnt_segoe, fnt_segoe_semi, fnt_arial, fnt_arial_black
        dq fnt_times, fnt_georgia, fnt_cambria, fnt_cambria_math
        dq fnt_garamond, fnt_consolas, fnt_courier, fnt_verdana
        dq fnt_trebuchet, fnt_comic, fnt_tahoma, fnt_century
        dq fnt_franklin, fnt_palatino, fnt_book_antiq, fnt_impact
        dq 0

    FONT_COUNT = 24

    ; Font size combo items (16 standard Microsoft Word font sizes)
    sz_8                db '8', 0
    sz_9                db '9', 0
    sz_10               db '10', 0
    sz_11               db '11', 0
    sz_12               db '12', 0
    sz_14               db '14', 0
    sz_16               db '16', 0
    sz_18               db '18', 0
    sz_20               db '20', 0
    sz_22               db '22', 0
    sz_24               db '24', 0
    sz_26               db '26', 0
    sz_28               db '28', 0
    sz_36               db '36', 0
    sz_48               db '48', 0
    sz_72               db '72', 0

    font_sizes_table:
        dq sz_8, sz_9, sz_10, sz_11, sz_12, sz_14, sz_16, sz_18
        dq sz_20, sz_22, sz_24, sz_26, sz_28, sz_36, sz_48, sz_72
        dq 0

    FONT_SIZE_COUNT = 16

    align 4
    font_size_vals      dd 8, 9, 10, 11, 12, 14, 16, 18, 20, 22, 24, 26, 28, 36, 48, 72

    ; Menu strings
    m_file              db '&File', 0
    m_new               db '&New Document', 9, 'Ctrl+N', 0
    m_open              db '&Open Document (.docx, .rtf, .pdf, .txt, .md)...', 9, 'Ctrl+O', 0
    m_open_demo         db 'Load &Sample Executive Report', 0
    m_save              db '&Save Document', 9, 'Ctrl+S', 0
    m_save_as           db 'Save &As...', 9, 'Ctrl+Shift+S', 0
    m_export_pdf        db 'Export Document to &PDF...', 9, 'Ctrl+Shift+P', 0
    m_print             db '&Print Summary...', 9, 'Ctrl+P', 0
    m_exit              db 'E&xit', 9, 'Alt+F4', 0

    m_edit              db '&Edit', 0
    m_undo              db '&Undo', 9, 'Ctrl+Z', 0
    m_redo              db '&Redo', 9, 'Ctrl+Y', 0
    m_cut               db 'Cu&t', 9, 'Ctrl+X', 0
    m_copy              db '&Copy', 9, 'Ctrl+C', 0
    m_paste             db '&Paste', 9, 'Ctrl+V', 0
    m_clear             db 'Clear &Formatting', 0
    m_sel_all           db 'Select &All', 9, 'Ctrl+A', 0
    m_find              db '&Find in Document...', 9, 'Ctrl+F', 0
    m_replace           db '&Replace in Document...', 9, 'Ctrl+H', 0

    m_view              db '&View', 0
    m_view_ruler        db 'Toggle Horizontal &Ruler', 0
    m_zoom_in           db 'Zoom &In (+10%)', 9, 'Ctrl++', 0
    m_zoom_out          db 'Zoom &Out (-10%)', 9, 'Ctrl+-', 0
    m_zoom100           db 'Reset &Zoom (100%)', 9, 'Ctrl+0', 0

    m_insert            db '&Insert', 0
    m_ins_break         db 'Insert &Page Break', 9, 'Ctrl+Enter', 0
    m_ins_table         db 'Insert &Table (4x3 Grid)...', 0
    m_ins_date          db 'Insert &Date && Time', 0
    m_ins_symbol        db 'Insert &Special Symbol (©, ®, €, §)...', 0
    m_ins_toc           db 'Insert Table of &Contents', 0
    m_ins_comment       db 'Insert &Review Comment', 0
    m_ins_equation      db 'Insert &Equation (π Quadratic, Euler, Pythagorean)...', 0
    m_ins_formula       db 'Insert Table &Formula (=SUM(ABOVE), =AVERAGE)...', 0
    m_ins_picture       db 'Insert &Picture (From File)...', 0

    m_eq_cascade        db '&Equation (LaTeX && Formulas)', 0
    m_eq_dialog         db '📐 &Open Equation && LaTeX Editor...', 0
    m_eq_edit           db '✎ &Edit Selected Formula...', 0
    m_eq_quad           db 'π &Quadratic Formula: x = (-b ± √(b²-4ac))/2a', 0
    m_eq_euler          db 'Euler''s &Identity: e^(iπ) + 1 = 0', 0
    m_eq_circle         db 'Area of &Circle: A = πr²', 0
    m_eq_pyth           db '&Pythagorean Theorem: a² + b² = c²', 0
    m_eq_energy         db 'Mass-&Energy Equivalence: E = mc²', 0
    m_eq_integ          db '&Gaussian Integral: ∫ e^(-x²) dx = √π/2', 0
    m_eq_sum            db 'Basel &Summation: ∑ 1/n² = π²/6', 0
    m_eq_frac           db '&Fraction Template: \frac{a}{b}', 0
    m_eq_rad            db '&Radical Template: \sqrt{x}', 0

    m_tbl_cascade       db '&Table (Styles && Borders)', 0
    m_tbl_dialog        db '⚙ &Insert Table with Custom Parameters (Word 365)...', 0
    m_tbl_standard      db '⊞ &Standard Table (All Borders Visible)', 0
    m_tbl_noborder      db '⊟ Table Without &Borders (Invisible Lines)', 0
    m_tbl_merged        db '⎚ &Non-Standard Table: Merged Header (Colspan)', 0
    m_tbl_merged_rows   db '↕ &Non-Standard Table: Merged Rows (Rowspan)', 0
    m_tbl_complex       db '⊞ &Complex Matrix (Merged Rows && Columns)', 0
    m_tbl_asym          db '📐 Non-Standard &Form: Asymmetric Columns (Invoice)', 0
    m_tbl_horiz         db '☵ &Horizontal Borders Only (Academic Table)', 0
    m_tbl_outline       db '🔲 &Outline Border Only (Summary Card)', 0
    m_tbl_double        db '═ &Double Borders Table (Двойные границы)', 0
    m_tbl_dotted        db '┈ D&otted Borders Table (Пунктирные границы)', 0
    m_tbl_dashed        db '╌ Das&hed Borders Table (Штриховые границы)', 0
    m_tbl_thick         db '━ T&hick Borders Table (Утолщенный контур)', 0
    m_tbl_wavy          db '~ Wa&vy Borders Table (Волнистые границы)', 0

    m_layout            db '&Layout', 0
    m_orient_sub        db 'Page &Orientation', 0
    m_orient_port       db '📄 &Portrait (820px)', 0
    m_orient_land       db '📃 &Landscape (1060px)', 0
    m_margins_sub       db 'Page &Margins', 0
    m_mrg_norm          db '&Normal Margins (56px)', 0
    m_mrg_narr          db 'Na&rrow Margins (28px)', 0
    m_mrg_wide          db '&Wide Margins (96px)', 0

    m_format            db 'F&ormat', 0
    m_fmt_bold          db '&Bold', 9, 'Ctrl+B', 0
    m_fmt_italic        db '&Italic', 9, 'Ctrl+I', 0
    m_fmt_under         db '&Underline', 9, 'Ctrl+U', 0
    m_fmt_strike        db '&Strikethrough', 0
    m_fmt_inc           db '&Grow Font Size (A+)', 0
    m_fmt_dec           db '&Shrink Font Size (A-)', 0
    m_align_l           db 'Align &Left', 9, 'Ctrl+L', 0
    m_align_c           db 'Align &Center', 9, 'Ctrl+E', 0
    m_align_r           db 'Align &Right', 9, 'Ctrl+R', 0
    m_align_j           db '&Justify Paragraph', 9, 'Ctrl+J', 0
    m_bullets           db 'Toggle &Bulleted List', 0
    m_font_color        db 'Font &Color...', 0
    m_highlight         db 'Text &Highlight Color (Cycle)...', 0
    m_highlight_custom  db 'Text &Highlight Color Palette (Picker)...', 0
    m_font_dlg          db '&Font...', 9, 'Ctrl+D', 0
    m_para_dlg          db '&Paragraph...', 9, 'Ctrl+M', 0
    m_linespacing       db '&Line Spacing', 0
    m_lspc_10           db '1.0 (Single)', 9, 'Ctrl+1', 0
    m_lspc_115          db '1.15 (Word Default)', 0
    m_lspc_15           db '1.5 lines', 9, 'Ctrl+5', 0
    m_lspc_20           db '2.0 (Double)', 9, 'Ctrl+2', 0
    m_spc_bef           db 'Add Space &Before (12 pt)', 9, 'Ctrl+0', 0
    m_spc_aft           db 'Add Space &After (8 pt)', 0

    m_tools             db '&Review && Tools', 0
    m_word_count        db '&Word Count && Readability Statistics (x64 ASM)...', 0
    m_asm_bench         db 'Run x64 &FASM Text Engine Benchmark...', 0

    m_help              db '&Help', 0
    m_shortcuts         db '&Keyboard Shortcuts Reference...', 9, 'F1', 0
    m_asm_info          db '&x64 FASM Native Engine Architecture...', 0
    m_about             db '&About Word Viewer Pro x64...', 0

    ; Context Menu Strings
    m_ctx_cut           db 'Cut', 9, 'Ctrl+X', 0
    m_ctx_copy          db 'Copy', 9, 'Ctrl+C', 0
    m_ctx_paste         db 'Paste', 9, 'Ctrl+V', 0
    m_ctx_sel_all       db 'Select All', 9, 'Ctrl+A', 0
    m_ctx_bold          db 'Bold', 9, 'Ctrl+B', 0
    m_ctx_italic        db 'Italic', 9, 'Ctrl+I', 0
    m_ctx_under         db 'Underline', 9, 'Ctrl+U', 0
    m_ctx_h1            db 'Apply Style: Heading 1', 0
    m_ctx_normal        db 'Apply Style: Normal', 0
    m_ctx_bullets       db 'Toggle Bulleted List', 0
    m_ctx_table         db 'Insert Table (4x3)', 0
    m_ctx_wordcnt       db 'Word Count & Statistics...', 0
    m_ctx_find          db 'Find Next Match', 9, 'Ctrl+F', 0
    m_ctx_replace       db 'Replace in Document...', 9, 'Ctrl+H', 0
    m_ctx_font          db 'Font...', 9, 'Ctrl+D', 0
    m_ctx_para          db 'Paragraph...', 9, 'Ctrl+M', 0

    ; File Dialog Filters
    doc_filter          db 'All Word, PDF & Text Documents (*.docx;*.rtf;*.pdf;*.txt;*.md;*.xml)', 0, '*.docx;*.rtf;*.pdf;*.txt;*.md;*.xml', 0,\
                           'PDF Documents (*.pdf)', 0, '*.pdf', 0,\
                           'Word Documents (*.docx)', 0, '*.docx', 0,\
                           'Rich Text Format (*.rtf)', 0, '*.rtf', 0,\
                           'Plain Text & Markdown (*.txt;*.md)', 0, '*.txt;*.md', 0,\
                           'All Files (*.*)', 0, '*.*', 0, 0
    save_filter         db 'PDF Document (*.pdf)', 0, '*.pdf', 0,\
                           'Rich Text Format (*.rtf)', 0, '*.rtf', 0,\
                           'Plain Text Document (*.txt)', 0, '*.txt', 0,\
                           'Markdown Document (*.md)', 0, '*.md', 0,\
                           'All Files (*.*)', 0, '*.*', 0, 0
    save_pdf_filter     db 'PDF Document (*.pdf)', 0, '*.pdf', 0,\
                           'All Files (*.*)', 0, '*.*', 0, 0
    def_ext_doc         db 'rtf', 0
    def_ext_pdf         db 'pdf', 0
    def_save_name       db 'Document1.rtf', 0
    def_save_pdf        db 'Document1.pdf', 0
    ext_rtf_str         db '.rtf', 0
    ext_pdf_str         db '.pdf', 0
    ofn_title_open      db 'Open Document (.docx, .rtf, .pdf, .txt, .md)', 0
    ofn_title_save      db 'Save Document As', 0
    ofn_title_export_pdf db 'Export Document to PDF', 0
    ofn_filter_pics     db 'Графические файлы (*.png;*.jpg;*.jpeg;*.bmp;*.gif;*.webp)', 0, '*.png;*.jpg;*.jpeg;*.bmp;*.gif;*.webp', 0,\
                           'PNG (*.png)', 0, '*.png', 0,\
                           'JPEG (*.jpg;*.jpeg)', 0, '*.jpg;*.jpeg', 0,\
                           'BMP (*.bmp)', 0, '*.bmp', 0,\
                           'Все файлы (*.*)', 0, '*.*', 0, 0
    ofn_title_insert_pic db 'Вставить рисунок — Word 365', 0
    def_ext_pic         db 'png', 0
    mode_rb             db 'rb', 0
    mode_wb             db 'wb', 0

    ; 7 Ribbon Tabs (matching Python Word 365 UI)
    rtab_home           db '  Home  ', 0
    rtab_insert         db '  Insert  ', 0
    rtab_layout         db '  Layout  ', 0
    rtab_refs           db '  References  ', 0
    rtab_review         db '  Review  ', 0
    rtab_view           db '  View  ', 0
    rtab_help           db '  Help  ', 0

    ; Top Search Box
    lbl_search_hint     db 'Search document...', 0
    btn_search_go_txt   db 'Find', 0

    ; Home Tab Groups & Buttons
    grp_undo_txt        db 'Undo', 0
    grp_clip_txt        db 'Clipboard', 0
    grp_font_txt        db 'Font', 0
    grp_para_txt        db 'Paragraph', 0
    grp_styles_txt      db 'Styles Gallery', 0
    grp_edit_txt        db 'Editing', 0

    btn_save_txt        db 'Save', 0
    btn_undo_txt        db 'Undo', 0
    btn_redo_txt        db 'Redo', 0
    btn_paste_txt       db 'Paste', 0
    btn_cut_txt         db 'Cut', 0
    btn_copy_txt        db 'Copy', 0
    btn_painter_txt     db 'Format', 0

    btn_inc_f_txt       db 'A+', 0
    btn_dec_f_txt       db 'A-', 0
    btn_clear_f_txt     db 'Aa', 0
    btn_bold_txt        db 'B', 0
    btn_italic_txt      db 'I', 0
    btn_under_txt       db 'U', 0
    btn_strike_txt      db 'S', 0
    btn_high_txt        db 'ab', 0
    btn_fcol_txt        db 'A', 0

    btn_left_txt        db 'Left', 0
    btn_center_txt      db 'Center', 0
    btn_right_txt       db 'Right', 0
    btn_just_txt        db 'Justify', 0
    btn_bullet_txt      db '* List', 0
    btn_num_txt         db '1. List', 0
    btn_outd_txt        db '<- Ind', 0
    btn_ind_txt         db 'Ind ->', 0
    btn_lspc_txt        db '1.15x', 0

    btn_st_norm_txt     db 'Normal', 0
    btn_st_nosp_txt     db 'No Space', 0
    btn_st_h1_txt       db 'Heading 1', 0
    btn_st_h2_txt       db 'Heading 2', 0
    btn_st_h3_txt       db 'Heading 3', 0

    btn_find_txt        db 'Find', 0
    btn_replace_txt     db 'Replace', 0
    btn_selall_txt      db 'Select All', 0

    ; Insert Tab Groups & Buttons
    grp_ins_pg_txt      db 'Pages', 0
    btn_ins_cov_txt     db 'Cover Page', 0
    btn_ins_blk_txt     db 'Blank Page', 0
    btn_ins_brk_txt     db 'Page Break', 0

    grp_ins_tbl_txt     db 'Tables', 0
    btn_ins_tbl_txt     db 'Table', 0

    grp_ins_ill_txt     db 'Illustrations', 0
    btn_ins_pic_txt     db 'Pictures', 0
    btn_ins_shp_txt     db 'Shapes', 0

    grp_ins_lnk_txt     db 'Links', 0
    btn_ins_lnk_txt     db 'Link', 0
    btn_ins_bmk_txt     db 'Bookmark', 0

    grp_ins_hf_txt      db 'Header && Footer', 0
    btn_ins_hdr_txt     db 'Header', 0
    btn_ins_ftr_txt     db 'Footer', 0
    btn_ins_pgn_txt     db 'Page #', 0

    grp_ins_txt_txt     db 'Text && Symbols', 0
    btn_ins_dat_txt     db 'Date/Time', 0
    btn_ins_sym_txt     db 'Symbol', 0
    btn_ins_hr_txt      db 'Divider', 0
    btn_ins_equ_txt     db 'Equation', 0
    btn_ins_fx_txt      db 'Formula', 0

    ; Layout Tab Groups & Buttons
    grp_lay_set_txt     db 'Page Setup', 0
    btn_lay_mrg_txt     db 'Margins', 0
    btn_lay_ori_txt     db 'Orientation', 0
    btn_lay_sz_txt      db 'Size', 0
    btn_lay_col_txt     db 'Columns', 0

    grp_lay_par_txt     db 'Paragraph Indent && Spacing', 0
    btn_lay_il_txt      db 'Indent L', 0
    btn_lay_ir_txt      db 'Indent R', 0
    btn_lay_sb_txt      db 'Space Bef', 0
    btn_lay_sa_txt      db 'Space Aft', 0

    grp_lay_bg_txt      db 'Page Background Theme', 0
    btn_lay_wht_txt     db 'White', 0
    btn_lay_sep_txt     db 'Sepia', 0
    btn_lay_mnt_txt     db 'Mint', 0

    ; References Tab Groups & Buttons
    grp_ref_toc_txt     db 'Table of Contents', 0
    btn_ref_toc_txt     db 'TOC', 0
    btn_ref_add_txt     db 'Add Text', 0
    btn_ref_upd_txt     db 'Update', 0

    grp_ref_fnt_txt     db 'Footnotes', 0
    btn_ref_fn_txt      db 'Footnote', 0
    btn_ref_en_txt      db 'Endnote', 0

    grp_ref_cit_txt     db 'Citations && Captions', 0
    btn_ref_cit_txt     db 'Citation', 0
    btn_ref_bib_txt     db 'Bibliography', 0
    btn_ref_cap_txt     db 'Caption', 0

    ; Review Tab Groups & Buttons
    grp_rev_prf_txt     db 'Proofing && Statistics', 0
    btn_rev_spl_txt     db 'Spelling', 0
    btn_rev_ths_txt     db 'Thesaurus', 0
    btn_rev_wc_txt      db 'Word Count', 0

    grp_rev_spc_txt     db 'Speech && Accessibility', 0
    btn_rev_rd_txt      db 'Read Aloud', 0
    btn_rev_acc_txt     db 'Accessibility', 0

    grp_rev_cmt_txt     db 'Comments', 0
    btn_rev_nc_txt      db 'Comment', 0
    btn_rev_dc_txt      db 'Clear', 0

    grp_rev_trk_txt     db 'Tracking', 0
    btn_rev_trk_txt     db 'Track', 0
    btn_rev_acp_txt     db 'Accept', 0

    ; View Tab Groups & Buttons
    grp_vw_vws_txt      db 'Document Views', 0
    btn_vw_rd_txt       db 'Read Mode', 0
    btn_vw_prt_txt      db 'Print Layout', 0
    btn_vw_web_txt      db 'Web Layout', 0

    grp_vw_shw_txt      db 'Show / Hide', 0
    btn_vw_rul_txt      db 'Ruler', 0
    btn_vw_nav_txt      db 'Outline', 0

    grp_vw_zm_txt       db 'Zoom', 0
    btn_vw_zin_txt      db 'Zoom In', 0
    btn_vw_zout_txt     db 'Zoom Out', 0
    btn_vw_z100_txt     db '100%', 0
    btn_vw_pgw_txt      db 'Page Width', 0

    ; Help Tab Groups & Buttons
    grp_hlp_inf_txt     db 'Help && x64 Assembly Engine', 0
    btn_hlp_gde_txt     db 'Guide', 0
    btn_hlp_key_txt     db 'Shortcuts', 0
    btn_hlp_asm_txt     db 'ASM Engine', 0
    btn_hlp_dem_txt     db 'Demo Doc', 0
    btn_hlp_abt_txt     db 'About Word', 0

    ; Tab Control ID Arrays for Show/Hide
    align 4
    ids_home:
        dd ID_GRP_UNDO, ID_BTN_SAVE, ID_BTN_UNDO, ID_BTN_REDO
        dd ID_GRP_CLIPBOARD, ID_BTN_PASTE, ID_BTN_CUT, ID_BTN_COPY, ID_BTN_PAINTER
        dd ID_GRP_FONT, ID_COMBO_FONT, ID_COMBO_SIZE, ID_BTN_FONT_INC, ID_BTN_FONT_DEC, ID_BTN_CLEAR_FMT
        dd ID_BTN_BOLD, ID_BTN_ITALIC, ID_BTN_UNDERLINE, ID_BTN_STRIKE, ID_BTN_HIGHLIGHT, ID_BTN_FONT_COLOR
        dd ID_GRP_PARAGRAPH, ID_BTN_ALIGN_LEFT, ID_BTN_ALIGN_CENTER, ID_BTN_ALIGN_RIGHT, ID_BTN_ALIGN_JUST
        dd ID_BTN_BULLETS, ID_BTN_NUMBERING, ID_BTN_INDENT_DEC, ID_BTN_INDENT_INC, ID_BTN_LINE_SPACE
        dd ID_GRP_STYLES, ID_BTN_STYLE_NORM, ID_BTN_STYLE_NOSP, ID_BTN_STYLE_H1, ID_BTN_STYLE_H2, ID_BTN_STYLE_H3
        dd ID_GRP_EDITING, ID_BTN_FIND, ID_BTN_REPLACE, ID_BTN_SELECT_ALL
        dd 0

    ids_insert:
        dd ID_GRP_INS_PAGES, ID_BTN_INS_COVER, ID_BTN_INS_BLANK, ID_BTN_INS_BREAK
        dd ID_GRP_INS_TABLES, ID_BTN_INS_TABLE
        dd ID_GRP_INS_ILLUST, ID_BTN_INS_PICTURE, ID_BTN_INS_SHAPES
        dd ID_GRP_INS_LINKS, ID_BTN_INS_LINK, ID_BTN_INS_BOOKMARK
        dd ID_GRP_INS_HDRFTR, ID_BTN_INS_HEADER, ID_BTN_INS_FOOTER, ID_BTN_INS_PAGENUM
        dd ID_GRP_INS_TEXT, ID_BTN_INS_DATE, ID_BTN_INS_SYMBOL, ID_BTN_INS_HRULE, ID_BTN_INS_EQUATION, ID_BTN_INS_FORMULA
        dd 0

    ids_layout:
        dd ID_GRP_LAY_SETUP, ID_BTN_LAY_MARGINS, ID_BTN_LAY_ORIENT, ID_BTN_LAY_SIZE, ID_BTN_LAY_COLS
        dd ID_GRP_LAY_PARA, ID_BTN_LAY_IND_L, ID_BTN_LAY_IND_R, ID_BTN_LAY_SPC_BEF, ID_BTN_LAY_SPC_AFT
        dd ID_GRP_LAY_PAGEBG, ID_BTN_LAY_BG_WHITE, ID_BTN_LAY_BG_SEPIA, ID_BTN_LAY_BG_MINT
        dd 0

    ids_refs:
        dd ID_GRP_REF_TOC, ID_BTN_REF_TOC, ID_BTN_REF_ADD_TXT, ID_BTN_REF_UPD_TOC
        dd ID_GRP_REF_FOOTNOTE, ID_BTN_REF_FOOTNOTE, ID_BTN_REF_ENDNOTE
        dd ID_GRP_REF_CIT, ID_BTN_REF_CITE, ID_BTN_REF_BIBLIO, ID_BTN_REF_CAPTION
        dd 0

    ids_review:
        dd ID_GRP_REV_PROOF, ID_BTN_REV_SPELL, ID_BTN_REV_THESAUR, ID_BTN_REV_WORDCNT
        dd ID_GRP_REV_SPEECH, ID_BTN_REV_READ, ID_BTN_REV_ACCESS
        dd ID_GRP_REV_COMMENTS, ID_BTN_REV_NEW_CMT, ID_BTN_REV_DEL_CMT
        dd ID_GRP_REV_TRACK, ID_BTN_REV_TRACK, ID_BTN_REV_ACCEPT
        dd 0

    ids_view:
        dd ID_GRP_VIEW_VIEWS, ID_BTN_VIEW_READ, ID_BTN_VIEW_PRINT, ID_BTN_VIEW_WEB
        dd ID_GRP_VIEW_SHOW, ID_BTN_VIEW_RULER, ID_BTN_VIEW_NAVPANE
        dd ID_GRP_VIEW_ZOOM, ID_BTN_VIEW_ZOOM_IN, ID_BTN_VIEW_ZOOM_OUT, ID_BTN_VIEW_ZOOM100, ID_BTN_VIEW_PAGEW
        dd 0

    ids_help:
        dd ID_GRP_HELP_INFO, ID_BTN_HELP_GUIDE, ID_BTN_HELP_KEYS, ID_BTN_HELP_ASM, ID_BTN_HELP_DEMO, ID_BTN_HELP_ABOUT
        dd 0

    ; Status Bar Strings & Formats
    sb_parts            dd 210, 410, 680, 880, -1
    sb_ready_txt        db ' Ready (Word 365 Light Theme)', 0
    sb_page_fmt         db ' Page %d of %d  |  Line %d', 0
    sb_stats_fmt        db ' Words: %d  |  Chars: %d  |  Paragraphs: %d', 0
    sb_hash_fmt         db ' FNV-1a64: 0x%08X%08X', 0
    sb_orient_port      db 'Portrait', 0
    sb_orient_land      db 'Landscape', 0
    sb_zoom_fmt         db ' Zoom: %d%% (%s)', 0

    ; Ruler tick labels
    ruler_lbl_1         db '1', 0
    ruler_lbl_2         db '2', 0
    ruler_lbl_3         db '3', 0
    ruler_lbl_4         db '4', 0
    ruler_lbl_5         db '5', 0
    ruler_lbl_6         db '6', 0
    ruler_lbl_7         db '7', 0

    ; Built-in Executive Demo Document (Word 365 RTF Format)
    demo_doc_text       db '{\rtf1\ansi\ansicpg1251\deff0\deflang1049'
                        db '{\fonttbl{\f0\fnil\fcharset0 Calibri;}{\f1\fnil\fcharset0 Cambria Math;}{\f2\fnil\fcharset0 Segoe UI Semibold;}}'
                        db '{\colortbl ;\red15\green108\blue189;\red240\green244\blue248;\red218\green224\blue233;\red50\green50\blue50;\red255\green255\blue255;\red245\green247\blue250;\red230\green235\blue245;}'
                        db '\viewkind1\uc1\pard\sa180\qc'
                        db '{\f2\fs32\b\cf1 WORD VIEWER PRO \emdash  EXECUTIVE ARCHITECTURE & REPORT\par}'
                        db '{\fs18\cf4 Microsoft Word 365 Native Edition  |  Pure x86-64 Flat Assembler Engine (FASM)\par}'
                        db '\pard\sb120\sa80'
                        db '{\f2\fs22\b\cf1 1. Executive Summary\par}'
                        db '{\fs20 Welcome to \b Word Viewer Pro [x64 FASM Native Edition]\b0! This standalone 64-bit desktop application is written in 100% pure Flat Assembler (FASM x86-64) with a crisp Microsoft Word 365 Light Theme interface, native hardware acceleration, and full interactive support for Word tables and LaTeX equations.\par}'
                        db '\pard\sb120\sa80'
                        db '{\f2\fs22\b\cf1 2. Key Capabilities & Word 365 Ribbon\par}'
                        db '{\fs20   \bullet  \b Full 7-Tab Office Ribbon\b0: Home, Insert, Layout, References, Review, View, and Help.\par}'
                        db '{\fs20   \bullet  \b Rich Typography Controls\b0: Font Family, Font Size, Bold (Ctrl+B), Italic (Ctrl+I), Underline (Ctrl+U), Strikethrough, Text Color, and Highlight.\par}'
                        db '{\fs20   \bullet  \b Paragraph Layout\b0: Align Left, Center, Right, Justify, Bulleted Lists, Indentation, and Line Spacing.\par}'
                        db '{\fs20   \bullet  \b Native .DOCX Extraction\b0: Opens OpenXML (.docx), Rich Text (.rtf), Markdown (.md), and Plain Text (.txt) documents.\par}'
                        db '\pard\sb140\sa80'
                        db '{\f2\fs22\b\cf1 3. Quarterly Performance Overview (Native Word 365 Table)\par}'
                        db '\pard\sb40\sa100'
                        db '\trowd\trgaph108\trleft0\trkeep'
                        db '\clbrdrt\brdrs\brdrw15\brdrcf1\clbrdrl\brdrs\brdrw15\brdrcf1\clbrdrb\brdrs\brdrw25\brdrcf1\clbrdrr\brdrs\brdrw15\brdrcf1\clcbpat2\cellx3000'
                        db '\clbrdrt\brdrs\brdrw15\brdrcf1\clbrdrl\brdrs\brdrw15\brdrcf1\clbrdrb\brdrs\brdrw25\brdrcf1\clbrdrr\brdrs\brdrw15\brdrcf1\clcbpat2\cellx5200'
                        db '\clbrdrt\brdrs\brdrw15\brdrcf1\clbrdrl\brdrs\brdrw15\brdrcf1\clbrdrb\brdrs\brdrw25\brdrcf1\clbrdrr\brdrs\brdrw15\brdrcf1\clcbpat2\cellx7400'
                        db '\clbrdrt\brdrs\brdrw15\brdrcf1\clbrdrl\brdrs\brdrw15\brdrcf1\clbrdrb\brdrs\brdrw25\brdrcf1\clbrdrr\brdrs\brdrw15\brdrcf1\clcbpat2\cellx9600'
                        db '\pard\intbl\qc\b\cf1 Metric / Module\cell'
                        db '\pard\intbl\qc\b\cf1 Q1 Baseline\cell'
                        db '\pard\intbl\qc\b\cf1 Q2 Optimized\cell'
                        db '\pard\intbl\qc\b\cf1 x64 ASM Gain\cell\row'
                        db '\trowd\trgaph108\trleft0\trkeep'
                        db '\clbrdrt\brdrs\brdrw10\brdrcf3\clbrdrl\brdrs\brdrw10\brdrcf3\clbrdrb\brdrs\brdrw10\brdrcf3\clbrdrr\brdrs\brdrw10\brdrcf3\clcbpat5\cellx3000'
                        db '\clbrdrt\brdrs\brdrw10\brdrcf3\clbrdrl\brdrs\brdrw10\brdrcf3\clbrdrb\brdrs\brdrw10\brdrcf3\clbrdrr\brdrs\brdrw10\brdrcf3\clcbpat5\cellx5200'
                        db '\clbrdrt\brdrs\brdrw10\brdrcf3\clbrdrl\brdrs\brdrw10\brdrcf3\clbrdrb\brdrs\brdrw10\brdrcf3\clbrdrr\brdrs\brdrw10\brdrcf3\clcbpat5\cellx7400'
                        db '\clbrdrt\brdrs\brdrw10\brdrcf3\clbrdrl\brdrs\brdrw10\brdrcf3\clbrdrb\brdrs\brdrw10\brdrcf3\clbrdrr\brdrs\brdrw10\brdrcf3\clcbpat5\cellx9600'
                        db '\pard\intbl\ql XML Tag Stripping\cell'
                        db '\pard\intbl\qr 14.20 ms\cell'
                        db '\pard\intbl\qr\b 0.38 ms\b0\cell'
                        db '\pard\intbl\qc\b\cf1 37.3x Faster\b0\cf0\cell\row'
                        db '\trowd\trgaph108\trleft0\trkeep'
                        db '\clbrdrt\brdrs\brdrw10\brdrcf3\clbrdrl\brdrs\brdrw10\brdrcf3\clbrdrb\brdrs\brdrw10\brdrcf3\clbrdrr\brdrs\brdrw10\brdrcf3\clcbpat6\cellx3000'
                        db '\clbrdrt\brdrs\brdrw10\brdrcf3\clbrdrl\brdrs\brdrw10\brdrcf3\clbrdrb\brdrs\brdrw10\brdrcf3\clbrdrr\brdrs\brdrw10\brdrcf3\clcbpat6\cellx5200'
                        db '\clbrdrt\brdrs\brdrw10\brdrcf3\clbrdrl\brdrs\brdrw10\brdrcf3\clbrdrb\brdrs\brdrw10\brdrcf3\clbrdrr\brdrs\brdrw10\brdrcf3\clcbpat6\cellx7400'
                        db '\clbrdrt\brdrs\brdrw10\brdrcf3\clbrdrl\brdrs\brdrw10\brdrcf3\clbrdrb\brdrs\brdrw10\brdrcf3\clbrdrr\brdrs\brdrw10\brdrcf3\clcbpat6\cellx9600'
                        db '\pard\intbl\ql UTF-8 Word Count\cell'
                        db '\pard\intbl\qr 8.50 ms\cell'
                        db '\pard\intbl\qr\b 0.19 ms\b0\cell'
                        db '\pard\intbl\qc\b\cf1 44.7x Faster\b0\cf0\cell\row'
                        db '\trowd\trgaph108\trleft0\trkeep'
                        db '\clbrdrt\brdrs\brdrw10\brdrcf3\clbrdrl\brdrs\brdrw10\brdrcf3\clbrdrb\brdrs\brdrw10\brdrcf3\clbrdrr\brdrs\brdrw10\brdrcf3\clcbpat5\cellx3000'
                        db '\clbrdrt\brdrs\brdrw10\brdrcf3\clbrdrl\brdrs\brdrw10\brdrcf3\clbrdrb\brdrs\brdrw10\brdrcf3\clbrdrr\brdrs\brdrw10\brdrcf3\clcbpat5\cellx5200'
                        db '\clbrdrt\brdrs\brdrw10\brdrcf3\clbrdrl\brdrs\brdrw10\brdrcf3\clbrdrb\brdrs\brdrw10\brdrcf3\clbrdrr\brdrs\brdrw10\brdrcf3\clcbpat5\cellx7400'
                        db '\clbrdrt\brdrs\brdrw10\brdrcf3\clbrdrl\brdrs\brdrw10\brdrcf3\clbrdrb\brdrs\brdrw10\brdrcf3\clbrdrr\brdrs\brdrw10\brdrcf3\clcbpat5\cellx9600'
                        db '\pard\intbl\ql FNV-1a 64-bit Hash\cell'
                        db '\pard\intbl\qr 6.10 ms\cell'
                        db '\pard\intbl\qr\b 0.11 ms\b0\cell'
                        db '\pard\intbl\qc\b\cf1 55.4x Faster\b0\cf0\cell\row'
                        db '\pard\sb140\sa80'
                        db '{\f2\fs22\b\cf1 4. Mathematical Equations & LaTeX Formula Support\par}'
                        db '{\fs20 Formulas are seamlessly formatted using standard LaTeX syntax and rendered in crisp mathematical typography:\par}'
                        db '\pard\qc\sb120\sa120\f1\fs24 x = (-b \u177? \u8730?(b\u178? - 4ac)) / (2a)    |    e^(i\u960?) + 1 = 0\par'
                        db '\pard\sb120\sa80'
                        db '{\f2\fs22\b\cf1 5. Native x86-64 Assembly Engine Architecture\par}'
                        db '{\fs20 All document statistics in the status bar (Words, Characters, Lines, Paragraphs, and 64-bit FNV-1a Integrity Hash) are computed in real time by the shared x64 assembly kernel (docx_parse.inc).\par}'
                        db '{\fs20 Try selecting any text above and clicking Bold, Heading 1, Font Color, Highlight, or Insert -> Table or Equation!\par}'
                        db '\pard\sa100}', 0

    ; Insertable Snippets
    snip_cover_page     db 13, 10, '========================================================================', 13, 10
                        db '                    CORPORATE DOCUMENT COVER PAGE                       ', 13, 10
                        db '          Prepared with Word Viewer Pro [x64 FASM Native Edition]       ', 13, 10
                        db '========================================================================', 13, 10, 13, 10, 0

    snip_page_break     db 13, 10, '------------------------- [ PAGE BREAK ] -------------------------', 13, 10, 13, 10, 0

    snip_table_4x3      db '{\rtf1\ansi\ansicpg1251\deff0'
                        db '{\colortbl ;\red15\green108\blue189;\red240\green244\blue248;\red218\green224\blue233;\red50\green50\blue50;\red255\green255\blue255;\red248\green250\blue252;}'
                        db '\pard\sa100'
                        db '\trowd\trgaph108\trleft0\trkeep'
                        db '\clbrdrt\brdrs\brdrw15\brdrcf3\clbrdrl\brdrs\brdrw15\brdrcf3\clbrdrb\brdrs\brdrw25\brdrcf1\clbrdrr\brdrs\brdrw15\brdrcf3\clcbpat2\cellx2400'
                        db '\clbrdrt\brdrs\brdrw15\brdrcf3\clbrdrl\brdrs\brdrw15\brdrcf3\clbrdrb\brdrs\brdrw25\brdrcf1\clbrdrr\brdrs\brdrw15\brdrcf3\clcbpat2\cellx4800'
                        db '\clbrdrt\brdrs\brdrw15\brdrcf3\clbrdrl\brdrs\brdrw15\brdrcf3\clbrdrb\brdrs\brdrw25\brdrcf1\clbrdrr\brdrs\brdrw15\brdrcf3\clcbpat2\cellx7200'
                        db '\clbrdrt\brdrs\brdrw15\brdrcf3\clbrdrl\brdrs\brdrw15\brdrcf3\clbrdrb\brdrs\brdrw25\brdrcf1\clbrdrr\brdrs\brdrw15\brdrcf3\clcbpat2\cellx9600'
                        db '\pard\intbl\qc\b\cf1 Column 1\cell'
                        db '\pard\intbl\qc\b\cf1 Column 2\cell'
                        db '\pard\intbl\qc\b\cf1 Column 3\cell'
                        db '\pard\intbl\qc\b\cf1 Column 4\cell\row'
                        db '\trowd\trgaph108\trleft0\trkeep'
                        db '\clbrdrt\brdrs\brdrw10\brdrcf3\clbrdrl\brdrs\brdrw10\brdrcf3\clbrdrb\brdrs\brdrw10\brdrcf3\clbrdrr\brdrs\brdrw10\brdrcf3\clcbpat5\cellx2400'
                        db '\clbrdrt\brdrs\brdrw10\brdrcf3\clbrdrl\brdrs\brdrw10\brdrcf3\clbrdrb\brdrs\brdrw10\brdrcf3\clbrdrr\brdrs\brdrw10\brdrcf3\clcbpat5\cellx4800'
                        db '\clbrdrt\brdrs\brdrw10\brdrcf3\clbrdrl\brdrs\brdrw10\brdrcf3\clbrdrb\brdrs\brdrw10\brdrcf3\clbrdrr\brdrs\brdrw10\brdrcf3\clcbpat5\cellx7200'
                        db '\clbrdrt\brdrs\brdrw10\brdrcf3\clbrdrl\brdrs\brdrw10\brdrcf3\clbrdrb\brdrs\brdrw10\brdrcf3\clbrdrr\brdrs\brdrw10\brdrcf3\clcbpat5\cellx9600'
                        db '\pard\intbl\ql Item A1\cell'
                        db '\pard\intbl\qr 1,250.00\cell'
                        db '\pard\intbl\qc Active\cell'
                        db '\pard\intbl\qc Verified\cell\row'
                        db '\trowd\trgaph108\trleft0\trkeep'
                        db '\clbrdrt\brdrs\brdrw10\brdrcf3\clbrdrl\brdrs\brdrw10\brdrcf3\clbrdrb\brdrs\brdrw10\brdrcf3\clbrdrr\brdrs\brdrw10\brdrcf3\clcbpat6\cellx2400'
                        db '\clbrdrt\brdrs\brdrw10\brdrcf3\clbrdrl\brdrs\brdrw10\brdrcf3\clbrdrb\brdrs\brdrw10\brdrcf3\clbrdrr\brdrs\brdrw10\brdrcf3\clcbpat6\cellx4800'
                        db '\clbrdrt\brdrs\brdrw10\brdrcf3\clbrdrl\brdrs\brdrw10\brdrcf3\clbrdrb\brdrs\brdrw10\brdrcf3\clbrdrr\brdrs\brdrw10\brdrcf3\clcbpat6\cellx7200'
                        db '\clbrdrt\brdrs\brdrw10\brdrcf3\clbrdrl\brdrs\brdrw10\brdrcf3\clbrdrb\brdrs\brdrw10\brdrcf3\clbrdrr\brdrs\brdrw10\brdrcf3\clcbpat6\cellx9600'
                        db '\pard\intbl\ql Item B2\cell'
                        db '\pard\intbl\qr 3,480.50\cell'
                        db '\pard\intbl\qc Pending\cell'
                        db '\pard\intbl\qc In Review\cell\row'
                        db '\trowd\trgaph108\trleft0\trkeep'
                        db '\clbrdrt\brdrs\brdrw10\brdrcf3\clbrdrl\brdrs\brdrw10\brdrcf3\clbrdrb\brdrs\brdrw10\brdrcf3\clbrdrr\brdrs\brdrw10\brdrcf3\clcbpat5\cellx2400'
                        db '\clbrdrt\brdrs\brdrw10\brdrcf3\clbrdrl\brdrs\brdrw10\brdrcf3\clbrdrb\brdrs\brdrw10\brdrcf3\clbrdrr\brdrs\brdrw10\brdrcf3\clcbpat5\cellx4800'
                        db '\clbrdrt\brdrs\brdrw10\brdrcf3\clbrdrl\brdrs\brdrw10\brdrcf3\clbrdrb\brdrs\brdrw10\brdrcf3\clbrdrr\brdrs\brdrw10\brdrcf3\clcbpat5\cellx7200'
                        db '\clbrdrt\brdrs\brdrw10\brdrcf3\clbrdrl\brdrs\brdrw10\brdrcf3\clbrdrb\brdrs\brdrw10\brdrcf3\clbrdrr\brdrs\brdrw10\brdrcf3\clcbpat5\cellx9600'
                        db '\pard\intbl\ql Item C3\cell'
                        db '\pard\intbl\qr 8,920.00\cell'
                        db '\pard\intbl\qc Completed\cell'
                        db '\pard\intbl\qc Approved\cell\row'
                        db '\pard\sa100}', 0

    snip_table_no_borders db '{\rtf1\ansi\ansicpg1251\deff0'
                        db '{\colortbl ;\red15\green108\blue189;\red240\green244\blue248;\red218\green224\blue233;\red50\green50\blue50;\red255\green255\blue255;\red248\green250\blue252;}'
                        db '\pard\sa100'
                        db '\trowd\trgaph108\trleft0\trkeep'
                        db '\clbrdrt\brdrnone\clbrdrl\brdrnone\clbrdrb\brdrnone\clbrdrr\brdrnone\cellx2400'
                        db '\clbrdrt\brdrnone\clbrdrl\brdrnone\clbrdrb\brdrnone\clbrdrr\brdrnone\cellx4800'
                        db '\clbrdrt\brdrnone\clbrdrl\brdrnone\clbrdrb\brdrnone\clbrdrr\brdrnone\cellx7200'
                        db '\clbrdrt\brdrnone\clbrdrl\brdrnone\clbrdrb\brdrnone\clbrdrr\brdrnone\cellx9600'
                        db '\pard\intbl\qc\b\cf1 Column 1\cell'
                        db '\pard\intbl\qc\b\cf1 Column 2\cell'
                        db '\pard\intbl\qc\b\cf1 Column 3\cell'
                        db '\pard\intbl\qc\b\cf1 Column 4\cell\row'
                        db '\trowd\trgaph108\trleft0\trkeep'
                        db '\clbrdrt\brdrnone\clbrdrl\brdrnone\clbrdrb\brdrnone\clbrdrr\brdrnone\cellx2400'
                        db '\clbrdrt\brdrnone\clbrdrl\brdrnone\clbrdrb\brdrnone\clbrdrr\brdrnone\cellx4800'
                        db '\clbrdrt\brdrnone\clbrdrl\brdrnone\clbrdrb\brdrnone\clbrdrr\brdrnone\cellx7200'
                        db '\clbrdrt\brdrnone\clbrdrl\brdrnone\clbrdrb\brdrnone\clbrdrr\brdrnone\cellx9600'
                        db '\pard\intbl\ql Item A1\cell'
                        db '\pard\intbl\qr 1,250.00\cell'
                        db '\pard\intbl\qc Active\cell'
                        db '\pard\intbl\qc Verified\cell\row'
                        db '\trowd\trgaph108\trleft0\trkeep'
                        db '\clbrdrt\brdrnone\clbrdrl\brdrnone\clbrdrb\brdrnone\clbrdrr\brdrnone\cellx2400'
                        db '\clbrdrt\brdrnone\clbrdrl\brdrnone\clbrdrb\brdrnone\clbrdrr\brdrnone\cellx4800'
                        db '\clbrdrt\brdrnone\clbrdrl\brdrnone\clbrdrb\brdrnone\clbrdrr\brdrnone\cellx7200'
                        db '\clbrdrt\brdrnone\clbrdrl\brdrnone\clbrdrb\brdrnone\clbrdrr\brdrnone\cellx9600'
                        db '\pard\intbl\ql Item B2\cell'
                        db '\pard\intbl\qr 3,480.50\cell'
                        db '\pard\intbl\qc Pending\cell'
                        db '\pard\intbl\qc In Review\cell\row'
                        db '\trowd\trgaph108\trleft0\trkeep'
                        db '\clbrdrt\brdrnone\clbrdrl\brdrnone\clbrdrb\brdrnone\clbrdrr\brdrnone\cellx2400'
                        db '\clbrdrt\brdrnone\clbrdrl\brdrnone\clbrdrb\brdrnone\clbrdrr\brdrnone\cellx4800'
                        db '\clbrdrt\brdrnone\clbrdrl\brdrnone\clbrdrb\brdrnone\clbrdrr\brdrnone\cellx7200'
                        db '\clbrdrt\brdrnone\clbrdrl\brdrnone\clbrdrb\brdrnone\clbrdrr\brdrnone\cellx9600'
                        db '\pard\intbl\ql Item C3\cell'
                        db '\pard\intbl\qr 8,920.00\cell'
                        db '\pard\intbl\qc Completed\cell'
                        db '\pard\intbl\qc Approved\cell\row'
                        db '\pard\sa100}', 0

    snip_table_merged_hdr db '{\rtf1\ansi\ansicpg1251\deff0'
                        db '{\colortbl ;\red15\green108\blue189;\red240\green244\blue248;\red218\green224\blue233;\red50\green50\blue50;\red255\green255\blue255;\red248\green250\blue252;}'
                        db '\pard\sa100'
                        db '\trowd\trgaph108\trleft0\trkeep'
                        db '\clbrdrt\brdrs\brdrw20\brdrcf1\clbrdrl\brdrs\brdrw15\brdrcf1\clbrdrb\brdrs\brdrw25\brdrcf1\clbrdrr\brdrs\brdrw15\brdrcf1\clcbpat2\cellx9600'
                        db '\pard\intbl\qc\b\cf1 EXECUTIVE QUARTERLY PERFORMANCE SUMMARY (MERGED HEADER)\cell\row'
                        db '\trowd\trgaph108\trleft0\trkeep'
                        db '\clbrdrt\brdrs\brdrw10\brdrcf3\clbrdrl\brdrs\brdrw10\brdrcf3\clbrdrb\brdrs\brdrw10\brdrcf3\clbrdrr\brdrs\brdrw10\brdrcf3\clcbpat6\cellx2400'
                        db '\clbrdrt\brdrs\brdrw10\brdrcf3\clbrdrl\brdrs\brdrw10\brdrcf3\clbrdrb\brdrs\brdrw10\brdrcf3\clbrdrr\brdrs\brdrw10\brdrcf3\clcbpat6\cellx4800'
                        db '\clbrdrt\brdrs\brdrw10\brdrcf3\clbrdrl\brdrs\brdrw10\brdrcf3\clbrdrb\brdrs\brdrw10\brdrcf3\clbrdrr\brdrs\brdrw10\brdrcf3\clcbpat6\cellx7200'
                        db '\clbrdrt\brdrs\brdrw10\brdrcf3\clbrdrl\brdrs\brdrw10\brdrcf3\clbrdrb\brdrs\brdrw10\brdrcf3\clbrdrr\brdrs\brdrw10\brdrcf3\clcbpat6\cellx9600'
                        db '\pard\intbl\qc\b Q1 2026\cell'
                        db '\pard\intbl\qc\b Q2 2026\cell'
                        db '\pard\intbl\qc\b Q3 2026\cell'
                        db '\pard\intbl\qc\b Q4 2026\cell\row'
                        db '\trowd\trgaph108\trleft0\trkeep'
                        db '\clbrdrt\brdrs\brdrw10\brdrcf3\clbrdrl\brdrs\brdrw10\brdrcf3\clbrdrb\brdrs\brdrw10\brdrcf3\clbrdrr\brdrs\brdrw10\brdrcf3\clcbpat5\cellx2400'
                        db '\clbrdrt\brdrs\brdrw10\brdrcf3\clbrdrl\brdrs\brdrw10\brdrcf3\clbrdrb\brdrs\brdrw10\brdrcf3\clbrdrr\brdrs\brdrw10\brdrcf3\clcbpat5\cellx4800'
                        db '\clbrdrt\brdrs\brdrw10\brdrcf3\clbrdrl\brdrs\brdrw10\brdrcf3\clbrdrb\brdrs\brdrw10\brdrcf3\clbrdrr\brdrs\brdrw10\brdrcf3\clcbpat5\cellx7200'
                        db '\clbrdrt\brdrs\brdrw10\brdrcf3\clbrdrl\brdrs\brdrw10\brdrcf3\clbrdrb\brdrs\brdrw10\brdrcf3\clbrdrr\brdrs\brdrw10\brdrcf3\clcbpat5\cellx9600'
                        db '\pard\intbl\qc $124,500\cell'
                        db '\pard\intbl\qc $148,200\cell'
                        db '\pard\intbl\qc $172,900\cell'
                        db '\pard\intbl\qc $210,400\cell\row'
                        db '\pard\sa100}', 0

    snip_table_merged_rows db '{\rtf1\ansi\ansicpg1251\deff0'
                        db '{\colortbl ;\red15\green108\blue189;\red240\green244\blue248;\red218\green224\blue233;\red50\green50\blue50;\red255\green255\blue255;\red248\green250\blue252;}'
                        db '\pard\sa100'
                        db '\trowd\trgaph108\trleft0\trkeep'
                        db '\clvmgf\clbrdrt\brdrs\brdrw15\brdrcf1\clbrdrl\brdrs\brdrw15\brdrcf1\clbrdrb\brdrs\brdrw10\brdrcf3\clbrdrr\brdrs\brdrw15\brdrcf1\clcbpat2\cellx3200'
                        db '\clbrdrt\brdrs\brdrw15\brdrcf1\clbrdrl\brdrs\brdrw15\brdrcf1\clbrdrb\brdrs\brdrw15\brdrcf1\clbrdrr\brdrs\brdrw15\brdrcf1\clcbpat2\cellx6400'
                        db '\clbrdrt\brdrs\brdrw15\brdrcf1\clbrdrl\brdrs\brdrw15\brdrcf1\clbrdrb\brdrs\brdrw15\brdrcf1\clbrdrr\brdrs\brdrw15\brdrcf1\clcbpat2\cellx9600'
                        db '\pard\intbl\qc\b\cf1 CATEGORY (MERGED 3 ROWS)\cell'
                        db '\pard\intbl\qc\b\cf1 Metric Parameter\cell'
                        db '\pard\intbl\qc\b\cf1 Target / Status\cell\row'
                        db '\trowd\trgaph108\trleft0\trkeep'
                        db '\clvmrg\clbrdrl\brdrs\brdrw15\brdrcf1\clbrdrb\brdrs\brdrw10\brdrcf3\clbrdrr\brdrs\brdrw15\brdrcf1\clcbpat2\cellx3200'
                        db '\clbrdrt\brdrs\brdrw10\brdrcf3\clbrdrl\brdrs\brdrw10\brdrcf3\clbrdrb\brdrs\brdrw10\brdrcf3\clbrdrr\brdrs\brdrw10\brdrcf3\clcbpat5\cellx6400'
                        db '\clbrdrt\brdrs\brdrw10\brdrcf3\clbrdrl\brdrs\brdrw10\brdrcf3\clbrdrb\brdrs\brdrw10\brdrcf3\clbrdrr\brdrs\brdrw10\brdrcf3\clcbpat5\cellx9600'
                        db '\pard\intbl\cell'
                        db '\pard\intbl\ql Computational Throughput\cell'
                        db '\pard\intbl\qc 12.8 TFLOPS (Optimal)\cell\row'
                        db '\trowd\trgaph108\trleft0\trkeep'
                        db '\clvmrg\clbrdrl\brdrs\brdrw15\brdrcf1\clbrdrb\brdrs\brdrw15\brdrcf1\clbrdrr\brdrs\brdrw15\brdrcf1\clcbpat2\cellx3200'
                        db '\clbrdrt\brdrs\brdrw10\brdrcf3\clbrdrl\brdrs\brdrw10\brdrcf3\clbrdrb\brdrs\brdrw15\brdrcf1\clbrdrr\brdrs\brdrw10\brdrcf3\clcbpat6\cellx6400'
                        db '\clbrdrt\brdrs\brdrw10\brdrcf3\clbrdrl\brdrs\brdrw10\brdrcf3\clbrdrb\brdrs\brdrw15\brdrcf1\clbrdrr\brdrs\brdrw10\brdrcf3\clcbpat6\cellx9600'
                        db '\pard\intbl\cell'
                        db '\pard\intbl\ql Memory Bandwidth Latency\cell'
                        db '\pard\intbl\qc < 1.4 ns (Verified)\cell\row'
                        db '\pard\sa100}', 0

    snip_table_complex_matrix db '{\rtf1\ansi\ansicpg1251\deff0'
                        db '{\colortbl ;\red15\green108\blue189;\red240\green244\blue248;\red218\green224\blue233;\red50\green50\blue50;\red255\green255\blue255;\red248\green250\blue252;}'
                        db '\pard\sa100'
                        db '\trowd\trgaph108\trleft0\trkeep'
                        db '\clbrdrt\brdrs\brdrw20\brdrcf1\clbrdrl\brdrs\brdrw15\brdrcf1\clbrdrb\brdrs\brdrw25\brdrcf1\clbrdrr\brdrs\brdrw15\brdrcf1\clcbpat2\cellx9600'
                        db '\pard\intbl\qc\b\cf1 COMPREHENSIVE MULTI-DIMENSIONAL MATRIX (COLUMNS & ROWS MERGED)\cell\row'
                        db '\trowd\trgaph108\trleft0\trkeep'
                        db '\clvmgf\clbrdrt\brdrs\brdrw15\brdrcf1\clbrdrl\brdrs\brdrw15\brdrcf1\clbrdrb\brdrs\brdrw10\brdrcf3\clbrdrr\brdrs\brdrw15\brdrcf1\clcbpat2\cellx3000'
                        db '\clbrdrt\brdrs\brdrw10\brdrcf3\clbrdrl\brdrs\brdrw10\brdrcf3\clbrdrb\brdrs\brdrw10\brdrcf3\clbrdrr\brdrs\brdrw10\brdrcf3\clcbpat6\cellx6300'
                        db '\clbrdrt\brdrs\brdrw10\brdrcf3\clbrdrl\brdrs\brdrw10\brdrcf3\clbrdrb\brdrs\brdrw10\brdrcf3\clbrdrr\brdrs\brdrw10\brdrcf3\clcbpat6\cellx9600'
                        db '\pard\intbl\qc\b\cf1 DIVISION A (ROW 1-2)\cell'
                        db '\pard\intbl\ql Product Engineering & Design\cell'
                        db '\pard\intbl\qc 184 Units\cell\row'
                        db '\trowd\trgaph108\trleft0\trkeep'
                        db '\clvmrg\clbrdrl\brdrs\brdrw15\brdrcf1\clbrdrb\brdrs\brdrw15\brdrcf1\clbrdrr\brdrs\brdrw15\brdrcf1\clcbpat2\cellx3000'
                        db '\clbrdrt\brdrs\brdrw10\brdrcf3\clbrdrl\brdrs\brdrw10\brdrcf3\clbrdrb\brdrs\brdrw10\brdrcf3\clbrdrr\brdrs\brdrw10\brdrcf3\clcbpat5\cellx6300'
                        db '\clbrdrt\brdrs\brdrw10\brdrcf3\clbrdrl\brdrs\brdrw10\brdrcf3\clbrdrb\brdrs\brdrw10\brdrcf3\clbrdrr\brdrs\brdrw10\brdrcf3\clcbpat5\cellx9600'
                        db '\pard\intbl\cell'
                        db '\pard\intbl\ql Quality Assurance & Validation\cell'
                        db '\pard\intbl\qc 96 Units\cell\row'
                        db '\trowd\trgaph108\trleft0\trkeep'
                        db '\clbrdrt\brdrs\brdrw15\brdrcf1\clbrdrl\brdrs\brdrw15\brdrcf1\clbrdrb\brdrs\brdrw20\brdrcf1\clbrdrr\brdrs\brdrw10\brdrcf3\clcbpat2\cellx6300'
                        db '\clbrdrt\brdrs\brdrw15\brdrcf1\clbrdrl\brdrs\brdrw10\brdrcf3\clbrdrb\brdrs\brdrw20\brdrcf1\clbrdrr\brdrs\brdrw15\brdrcf1\clcbpat2\cellx9600'
                        db '\pard\intbl\qr\b\cf1 COMBINED TOTAL (2 COLS MERGED):\cell'
                        db '\pard\intbl\qc\b\cf1 280 Units\cell\row'
                        db '\pard\sa100}', 0

    snip_table_asym_form db '{\rtf1\ansi\ansicpg1251\deff0'
                        db '{\colortbl ;\red15\green108\blue189;\red240\green244\blue248;\red218\green224\blue233;\red50\green50\blue50;\red255\green255\blue255;\red248\green250\blue252;}'
                        db '\pard\sa100'
                        db '\trowd\trgaph108\trleft0\trkeep'
                        db '\clbrdrt\brdrs\brdrw15\brdrcf1\clbrdrl\brdrs\brdrw15\brdrcf1\clbrdrb\brdrs\brdrw25\brdrcf1\clbrdrr\brdrs\brdrw15\brdrcf1\clcbpat2\cellx4200'
                        db '\clbrdrt\brdrs\brdrw15\brdrcf1\clbrdrl\brdrs\brdrw15\brdrcf1\clbrdrb\brdrs\brdrw25\brdrcf1\clbrdrr\brdrs\brdrw15\brdrcf1\clcbpat2\cellx6200'
                        db '\clbrdrt\brdrs\brdrw15\brdrcf1\clbrdrl\brdrs\brdrw15\brdrcf1\clbrdrb\brdrs\brdrw25\brdrcf1\clbrdrr\brdrs\brdrw15\brdrcf1\clcbpat2\cellx7600'
                        db '\clbrdrt\brdrs\brdrw15\brdrcf1\clbrdrl\brdrs\brdrw15\brdrcf1\clbrdrb\brdrs\brdrw25\brdrcf1\clbrdrr\brdrs\brdrw15\brdrcf1\clcbpat2\cellx9600'
                        db '\pard\intbl\ql\b\cf1 Item Description\cell'
                        db '\pard\intbl\qc\b\cf1 Code / SKU\cell'
                        db '\pard\intbl\qc\b\cf1 Qty / Unit\cell'
                        db '\pard\intbl\qr\b\cf1 Total Amount\cell\row'
                        db '\trowd\trgaph108\trleft0\trkeep'
                        db '\clbrdrt\brdrs\brdrw10\brdrcf3\clbrdrl\brdrs\brdrw10\brdrcf3\clbrdrb\brdrs\brdrw10\brdrcf3\clbrdrr\brdrs\brdrw10\brdrcf3\clcbpat5\cellx4200'
                        db '\clbrdrt\brdrs\brdrw10\brdrcf3\clbrdrl\brdrs\brdrw10\brdrcf3\clbrdrb\brdrs\brdrw10\brdrcf3\clbrdrr\brdrs\brdrw10\brdrcf3\clcbpat5\cellx6200'
                        db '\clbrdrt\brdrs\brdrw10\brdrcf3\clbrdrl\brdrs\brdrw10\brdrcf3\clbrdrb\brdrs\brdrw10\brdrcf3\clbrdrr\brdrs\brdrw10\brdrcf3\clcbpat5\cellx7600'
                        db '\clbrdrt\brdrs\brdrw10\brdrcf3\clbrdrl\brdrs\brdrw10\brdrcf3\clbrdrb\brdrs\brdrw10\brdrcf3\clbrdrr\brdrs\brdrw10\brdrcf3\clcbpat5\cellx9600'
                        db '\pard\intbl\ql Enterprise License - Word Viewer Pro\cell'
                        db '\pard\intbl\qc MSW-ENT-2026\cell'
                        db '\pard\intbl\qc 50 Seats\cell'
                        db '\pard\intbl\qr $4,950.00\cell\row'
                        db '\trowd\trgaph108\trleft0\trkeep'
                        db '\clbrdrt\brdrs\brdrw10\brdrcf3\clbrdrl\brdrs\brdrw10\brdrcf3\clbrdrb\brdrs\brdrw10\brdrcf3\clbrdrr\brdrs\brdrw10\brdrcf3\clcbpat6\cellx4200'
                        db '\clbrdrt\brdrs\brdrw10\brdrcf3\clbrdrl\brdrs\brdrw10\brdrcf3\clbrdrb\brdrs\brdrw10\brdrcf3\clbrdrr\brdrs\brdrw10\brdrcf3\clcbpat6\cellx6200'
                        db '\clbrdrt\brdrs\brdrw10\brdrcf3\clbrdrl\brdrs\brdrw10\brdrcf3\clbrdrb\brdrs\brdrw10\brdrcf3\clbrdrr\brdrs\brdrw10\brdrcf3\clcbpat6\cellx7600'
                        db '\clbrdrt\brdrs\brdrw10\brdrcf3\clbrdrl\brdrs\brdrw10\brdrcf3\clbrdrb\brdrs\brdrw10\brdrcf3\clbrdrr\brdrs\brdrw10\brdrcf3\clcbpat6\cellx9600'
                        db '\pard\intbl\ql Premium Support & Maintenance (x64)\cell'
                        db '\pard\intbl\qc SUP-X64-PRO\cell'
                        db '\pard\intbl\qc 1 Year\cell'
                        db '\pard\intbl\qr $1,200.00\cell\row'
                        db '\trowd\trgaph108\trleft0\trkeep'
                        db '\clbrdrt\brdrs\brdrw15\brdrcf1\clbrdrl\brdrs\brdrw15\brdrcf1\clbrdrb\brdrs\brdrw25\brdrcf1\clbrdrr\brdrs\brdrw15\brdrcf1\clcbpat2\cellx7600'
                        db '\clbrdrt\brdrs\brdrw15\brdrcf1\clbrdrl\brdrs\brdrw15\brdrcf1\clbrdrb\brdrs\brdrw25\brdrcf1\clbrdrr\brdrs\brdrw15\brdrcf1\clcbpat2\cellx9600'
                        db '\pard\intbl\qr\b TOTAL PAYABLE:\cell'
                        db '\pard\intbl\qr\b\cf1 $6,150.00\cell\row'
                        db '\pard\sa100}', 0

    snip_table_horiz    db '{\rtf1\ansi\ansicpg1251\deff0'
                        db '{\colortbl ;\red15\green108\blue189;\red240\green244\blue248;\red218\green224\blue233;\red50\green50\blue50;\red255\green255\blue255;}'
                        db '\pard\sa100'
                        db '\trowd\trgaph108\trleft0\trkeep'
                        db '\clbrdrt\brdrs\brdrw20\brdrcf1\clbrdrl\brdrnone\clbrdrb\brdrs\brdrw15\brdrcf1\clbrdrr\brdrnone\cellx3000'
                        db '\clbrdrt\brdrs\brdrw20\brdrcf1\clbrdrl\brdrnone\clbrdrb\brdrs\brdrw15\brdrcf1\clbrdrr\brdrnone\cellx5200'
                        db '\clbrdrt\brdrs\brdrw20\brdrcf1\clbrdrl\brdrnone\clbrdrb\brdrs\brdrw15\brdrcf1\clbrdrr\brdrnone\cellx7400'
                        db '\clbrdrt\brdrs\brdrw20\brdrcf1\clbrdrl\brdrnone\clbrdrb\brdrs\brdrw15\brdrcf1\clbrdrr\brdrnone\cellx9600'
                        db '\pard\intbl\ql\b Metric Name\cell'
                        db '\pard\intbl\qr\b Baseline (v1.0)\cell'
                        db '\pard\intbl\qr\b Optimized (x64)\cell'
                        db '\pard\intbl\qc\b Improvement\cell\row'
                        db '\trowd\trgaph108\trleft0\trkeep'
                        db '\clbrdrt\brdrnone\clbrdrl\brdrnone\clbrdrb\brdrnone\clbrdrr\brdrnone\cellx3000'
                        db '\clbrdrt\brdrnone\clbrdrl\brdrnone\clbrdrb\brdrnone\clbrdrr\brdrnone\cellx5200'
                        db '\clbrdrt\brdrnone\clbrdrl\brdrnone\clbrdrb\brdrnone\clbrdrr\brdrnone\cellx7400'
                        db '\clbrdrt\brdrnone\clbrdrl\brdrnone\clbrdrb\brdrnone\clbrdrr\brdrnone\cellx9600'
                        db '\pard\intbl\ql XML Parsing Speed\cell'
                        db '\pard\intbl\qr 14.2 MB/s\cell'
                        db '\pard\intbl\qr 182.5 MB/s\cell'
                        db '\pard\intbl\qc +1,185%\cell\row'
                        db '\trowd\trgaph108\trleft0\trkeep'
                        db '\clbrdrt\brdrnone\clbrdrl\brdrnone\clbrdrb\brdrs\brdrw20\brdrcf1\clbrdrr\brdrnone\cellx3000'
                        db '\clbrdrt\brdrnone\clbrdrl\brdrnone\clbrdrb\brdrs\brdrw20\brdrcf1\clbrdrr\brdrnone\cellx5200'
                        db '\clbrdrt\brdrnone\clbrdrl\brdrnone\clbrdrb\brdrs\brdrw20\brdrcf1\clbrdrr\brdrnone\cellx7400'
                        db '\clbrdrt\brdrnone\clbrdrl\brdrnone\clbrdrb\brdrs\brdrw20\brdrcf1\clbrdrr\brdrnone\cellx9600'
                        db '\pard\intbl\ql Memory Overhead per Doc\cell'
                        db '\pard\intbl\qr 4.8 MB\cell'
                        db '\pard\intbl\qr 0.3 MB\cell'
                        db '\pard\intbl\qc -93.7%\cell\row'
                        db '\pard\sa100}', 0

    snip_table_outline  db '{\rtf1\ansi\ansicpg1251\deff0'
                        db '{\colortbl ;\red15\green108\blue189;\red240\green244\blue248;\red218\green224\blue233;\red50\green50\blue50;\red255\green255\blue255;}'
                        db '\pard\sa100'
                        db '\trowd\trgaph108\trleft0\trkeep'
                        db '\clbrdrt\brdrs\brdrw20\brdrcf1\clbrdrl\brdrs\brdrw20\brdrcf1\clbrdrb\brdrnone\clbrdrr\brdrs\brdrw20\brdrcf1\clcbpat2\cellx9600'
                        db '\pard\intbl\qc\b\cf1 [ SUMMARY CARD / BORDERED BLOCK ]\cell\row'
                        db '\trowd\trgaph108\trleft0\trkeep'
                        db '\clbrdrt\brdrnone\clbrdrl\brdrs\brdrw20\brdrcf1\clbrdrb\brdrs\brdrw20\brdrcf1\clbrdrr\brdrs\brdrw20\brdrcf1\clcbpat5\cellx9600'
                        db '\pard\intbl\ql Project: Word Viewer Pro x64       Status: In Production\line Target: x86-64 Win64 Native ABI       Version: 2.5 (2026)\cell\row'
                        db '\pard\sa100}', 0

    snip_table_double   db '{\rtf1\ansi\ansicpg1251\deff0'
                        db '{\colortbl ;\red15\green108\blue189;\red240\green244\blue248;\red218\green224\blue233;\red50\green50\blue50;\red255\green255\blue255;\red248\green250\blue252;}'
                        db '\pard\sa100'
                        db '\trowd\trgaph108\trleft0\trkeep'
                        db '\clbrdrt\brdrdb\brdrw15\brdrcf1\clbrdrl\brdrdb\brdrw15\brdrcf1\clbrdrb\brdrdb\brdrw25\brdrcf1\clbrdrr\brdrdb\brdrw15\brdrcf1\clcbpat2\cellx3200'
                        db '\clbrdrt\brdrdb\brdrw15\brdrcf1\clbrdrl\brdrdb\brdrw15\brdrcf1\clbrdrb\brdrdb\brdrw25\brdrcf1\clbrdrr\brdrdb\brdrw15\brdrcf1\clcbpat2\cellx6400'
                        db '\clbrdrt\brdrdb\brdrw15\brdrcf1\clbrdrl\brdrdb\brdrw15\brdrcf1\clbrdrb\brdrdb\brdrw25\brdrcf1\clbrdrr\brdrdb\brdrw15\brdrcf1\clcbpat2\cellx9600'
                        db '\pard\intbl\qc\b\cf1 Feature Parameter\cell'
                        db '\pard\intbl\qc\b\cf1 Measurement Value\cell'
                        db '\pard\intbl\qc\b\cf1 Status & Verification\cell\row'
                        db '\trowd\trgaph108\trleft0\trkeep'
                        db '\clbrdrt\brdrdb\brdrw15\brdrcf1\clbrdrl\brdrdb\brdrw15\brdrcf1\clbrdrb\brdrdb\brdrw15\brdrcf1\clbrdrr\brdrdb\brdrw15\brdrcf1\clcbpat5\cellx3200'
                        db '\clbrdrt\brdrdb\brdrw15\brdrcf1\clbrdrl\brdrdb\brdrw15\brdrcf1\clbrdrb\brdrdb\brdrw15\brdrcf1\clbrdrr\brdrdb\brdrw15\brdrcf1\clcbpat5\cellx6400'
                        db '\clbrdrt\brdrdb\brdrw15\brdrcf1\clbrdrl\brdrdb\brdrw15\brdrcf1\clbrdrb\brdrdb\brdrw15\brdrcf1\clbrdrr\brdrdb\brdrw15\brdrcf1\clcbpat5\cellx9600'
                        db '\pard\intbl\ql Double Border Type\cell'
                        db '\pard\intbl\qr \brdrdb RTF Spec\cell'
                        db '\pard\intbl\qc\b Active\b0\cell\row'
                        db '\trowd\trgaph108\trleft0\trkeep'
                        db '\clbrdrt\brdrdb\brdrw15\brdrcf1\clbrdrl\brdrdb\brdrw15\brdrcf1\clbrdrb\brdrdb\brdrw15\brdrcf1\clbrdrr\brdrdb\brdrw15\brdrcf1\clcbpat6\cellx3200'
                        db '\clbrdrt\brdrdb\brdrw15\brdrcf1\clbrdrl\brdrdb\brdrw15\brdrcf1\clbrdrb\brdrdb\brdrw15\brdrcf1\clbrdrr\brdrdb\brdrw15\brdrcf1\clcbpat6\cellx6400'
                        db '\clbrdrt\brdrdb\brdrw15\brdrcf1\clbrdrl\brdrdb\brdrw15\brdrcf1\clbrdrb\brdrdb\brdrw15\brdrcf1\clbrdrr\brdrdb\brdrw15\brdrcf1\clcbpat6\cellx9600'
                        db '\pard\intbl\ql Word OpenXML Compatible\cell'
                        db '\pard\intbl\qr 100% Native\cell'
                        db '\pard\intbl\qc\b Validated\b0\cell\row'
                        db '\pard\sa100}', 0

    snip_table_dotted   db '{\rtf1\ansi\ansicpg1251\deff0'
                        db '{\colortbl ;\red15\green108\blue189;\red240\green244\blue248;\red218\green224\blue233;\red50\green50\blue50;\red255\green255\blue255;\red248\green250\blue252;}'
                        db '\pard\sa100'
                        db '\trowd\trgaph108\trleft0\trkeep'
                        db '\clbrdrt\brdrdot\brdrw15\brdrcf1\clbrdrl\brdrdot\brdrw15\brdrcf1\clbrdrb\brdrdot\brdrw25\brdrcf1\clbrdrr\brdrdot\brdrw15\brdrcf1\clcbpat2\cellx3200'
                        db '\clbrdrt\brdrdot\brdrw15\brdrcf1\clbrdrl\brdrdot\brdrw15\brdrcf1\clbrdrb\brdrdot\brdrw25\brdrcf1\clbrdrr\brdrdot\brdrw15\brdrcf1\clcbpat2\cellx6400'
                        db '\clbrdrt\brdrdot\brdrw15\brdrcf1\clbrdrl\brdrdot\brdrw15\brdrcf1\clbrdrb\brdrdot\brdrw25\brdrcf1\clbrdrr\brdrdot\brdrw15\brdrcf1\clcbpat2\cellx9600'
                        db '\pard\intbl\qc\b\cf1 Dotted Grid Header\cell'
                        db '\pard\intbl\qc\b\cf1 Parameter\cell'
                        db '\pard\intbl\qc\b\cf1 Status\cell\row'
                        db '\trowd\trgaph108\trleft0\trkeep'
                        db '\clbrdrt\brdrdot\brdrw15\brdrcf3\clbrdrl\brdrdot\brdrw15\brdrcf3\clbrdrb\brdrdot\brdrw15\brdrcf3\clbrdrr\brdrdot\brdrw15\brdrcf3\clcbpat5\cellx3200'
                        db '\clbrdrt\brdrdot\brdrw15\brdrcf3\clbrdrl\brdrdot\brdrw15\brdrcf3\clbrdrb\brdrdot\brdrw15\brdrcf3\clbrdrr\brdrdot\brdrw15\brdrcf3\clcbpat5\cellx6400'
                        db '\clbrdrt\brdrdot\brdrw15\brdrcf3\clbrdrl\brdrdot\brdrw15\brdrcf3\clbrdrb\brdrdot\brdrw15\brdrcf3\clbrdrr\brdrdot\brdrw15\brdrcf3\clcbpat5\cellx9600'
                        db '\pard\intbl\ql Dotted Grid Cell 1\cell'
                        db '\pard\intbl\qr Value 1.0\cell'
                        db '\pard\intbl\qc OK\cell\row'
                        db '\pard\sa100}', 0

    snip_table_dashed   db '{\rtf1\ansi\ansicpg1251\deff0'
                        db '{\colortbl ;\red15\green108\blue189;\red240\green244\blue248;\red218\green224\blue233;\red50\green50\blue50;\red255\green255\blue255;\red248\green250\blue252;}'
                        db '\pard\sa100'
                        db '\trowd\trgaph108\trleft0\trkeep'
                        db '\clbrdrt\brdrdash\brdrw15\brdrcf1\clbrdrl\brdrdash\brdrw15\brdrcf1\clbrdrb\brdrdash\brdrw25\brdrcf1\clbrdrr\brdrdash\brdrw15\brdrcf1\clcbpat2\cellx3200'
                        db '\clbrdrt\brdrdash\brdrw15\brdrcf1\clbrdrl\brdrdash\brdrw15\brdrcf1\clbrdrb\brdrdash\brdrw25\brdrcf1\clbrdrr\brdrdash\brdrw15\brdrcf1\clcbpat2\cellx6400'
                        db '\clbrdrt\brdrdash\brdrw15\brdrcf1\clbrdrl\brdrdash\brdrw15\brdrcf1\clbrdrb\brdrdash\brdrw25\brdrcf1\clbrdrr\brdrdash\brdrw15\brdrcf1\clcbpat2\cellx9600'
                        db '\pard\intbl\qc\b\cf1 Dashed Line Header\cell'
                        db '\pard\intbl\qc\b\cf1 Metric\cell'
                        db '\pard\intbl\qc\b\cf1 Verification\cell\row'
                        db '\trowd\trgaph108\trleft0\trkeep'
                        db '\clbrdrt\brdrdash\brdrw15\brdrcf3\clbrdrl\brdrdash\brdrw15\brdrcf3\clbrdrb\brdrdash\brdrw15\brdrcf3\clbrdrr\brdrdash\brdrw15\brdrcf3\clcbpat5\cellx3200'
                        db '\clbrdrt\brdrdash\brdrw15\brdrcf3\clbrdrl\brdrdash\brdrw15\brdrcf3\clbrdrb\brdrdash\brdrw15\brdrcf3\clbrdrr\brdrdash\brdrw15\brdrcf3\clcbpat5\cellx6400'
                        db '\clbrdrt\brdrdash\brdrw15\brdrcf3\clbrdrl\brdrdash\brdrw15\brdrcf3\clbrdrb\brdrdash\brdrw15\brdrcf3\clbrdrr\brdrdash\brdrw15\brdrcf3\clcbpat5\cellx9600'
                        db '\pard\intbl\ql Dashed Line Cell 1\cell'
                        db '\pard\intbl\qr Value 2.5\cell'
                        db '\pard\intbl\qc Approved\cell\row'
                        db '\pard\sa100}', 0

    snip_table_thick    db '{\rtf1\ansi\ansicpg1251\deff0'
                        db '{\colortbl ;\red15\green108\blue189;\red240\green244\blue248;\red218\green224\blue233;\red50\green50\blue50;\red255\green255\blue255;\red248\green250\blue252;}'
                        db '\pard\sa100'
                        db '\trowd\trgaph108\trleft0\trkeep'
                        db '\clbrdrt\brdrth\brdrw30\brdrcf1\clbrdrl\brdrth\brdrw30\brdrcf1\clbrdrb\brdrth\brdrw30\brdrcf1\clbrdrr\brdrth\brdrw30\brdrcf1\clcbpat2\cellx3200'
                        db '\clbrdrt\brdrth\brdrw30\brdrcf1\clbrdrl\brdrth\brdrw30\brdrcf1\clbrdrb\brdrth\brdrw30\brdrcf1\clbrdrr\brdrth\brdrw30\brdrcf1\clcbpat2\cellx6400'
                        db '\clbrdrt\brdrth\brdrw30\brdrcf1\clbrdrl\brdrth\brdrw30\brdrcf1\clbrdrb\brdrth\brdrw30\brdrcf1\clbrdrr\brdrth\brdrw30\brdrcf1\clcbpat2\cellx9600'
                        db '\pard\intbl\qc\b\cf1 Thick Border Header\cell'
                        db '\pard\intbl\qc\b\cf1 Category\cell'
                        db '\pard\intbl\qc\b\cf1 Priority\cell\row'
                        db '\trowd\trgaph108\trleft0\trkeep'
                        db '\clbrdrt\brdrth\brdrw30\brdrcf1\clbrdrl\brdrth\brdrw30\brdrcf1\clbrdrb\brdrth\brdrw30\brdrcf1\clbrdrr\brdrth\brdrw30\brdrcf1\clcbpat5\cellx3200'
                        db '\clbrdrt\brdrth\brdrw30\brdrcf1\clbrdrl\brdrth\brdrw30\brdrcf1\clbrdrb\brdrth\brdrw30\brdrcf1\clbrdrr\brdrth\brdrw30\brdrcf1\clcbpat5\cellx6400'
                        db '\clbrdrt\brdrth\brdrw30\brdrcf1\clbrdrl\brdrth\brdrw30\brdrcf1\clbrdrb\brdrth\brdrw30\brdrcf1\clbrdrr\brdrth\brdrw30\brdrcf1\clcbpat5\cellx9600'
                        db '\pard\intbl\ql Thick Border Cell 1\cell'
                        db '\pard\intbl\qr Critical\cell'
                        db '\pard\intbl\qc High\cell\row'
                        db '\pard\sa100}', 0

    snip_table_wavy     db '{\rtf1\ansi\ansicpg1251\deff0'
                        db '{\colortbl ;\red15\green108\blue189;\red240\green244\blue248;\red218\green224\blue233;\red50\green50\blue50;\red255\green255\blue255;\red248\green250\blue252;}'
                        db '\pard\sa100'
                        db '\trowd\trgaph108\trleft0\trkeep'
                        db '\clbrdrt\brdrwavy\brdrw15\brdrcf1\clbrdrl\brdrwavy\brdrw15\brdrcf1\clbrdrb\brdrwavy\brdrw25\brdrcf1\clbrdrr\brdrwavy\brdrw15\brdrcf1\clcbpat2\cellx3200'
                        db '\clbrdrt\brdrwavy\brdrw15\brdrcf1\clbrdrl\brdrwavy\brdrw15\brdrcf1\clbrdrb\brdrwavy\brdrw25\brdrcf1\clbrdrr\brdrwavy\brdrw15\brdrcf1\clcbpat2\cellx6400'
                        db '\clbrdrt\brdrwavy\brdrw15\brdrcf1\clbrdrl\brdrwavy\brdrw15\brdrcf1\clbrdrb\brdrwavy\brdrw25\brdrcf1\clbrdrr\brdrwavy\brdrw15\brdrcf1\clcbpat2\cellx9600'
                        db '\pard\intbl\qc\b\cf1 Wavy Border Header\cell'
                        db '\pard\intbl\qc\b\cf1 Style\cell'
                        db '\pard\intbl\qc\b\cf1 Decorative\cell\row'
                        db '\trowd\trgaph108\trleft0\trkeep'
                        db '\clbrdrt\brdrwavy\brdrw15\brdrcf3\clbrdrl\brdrwavy\brdrw15\brdrcf3\clbrdrb\brdrwavy\brdrw15\brdrcf3\clbrdrr\brdrwavy\brdrw15\brdrcf3\clcbpat5\cellx3200'
                        db '\clbrdrt\brdrwavy\brdrw15\brdrcf3\clbrdrl\brdrwavy\brdrw15\brdrcf3\clbrdrb\brdrwavy\brdrw15\brdrcf3\clbrdrr\brdrwavy\brdrw15\brdrcf3\clcbpat5\cellx6400'
                        db '\clbrdrt\brdrwavy\brdrw15\brdrcf3\clbrdrl\brdrwavy\brdrw15\brdrcf3\clbrdrb\brdrwavy\brdrw15\brdrcf3\clbrdrr\brdrwavy\brdrw15\brdrcf3\clcbpat5\cellx9600'
                        db '\pard\intbl\ql Wavy Cell 1\cell'
                        db '\pard\intbl\qr \brdrwavy\cell'
                        db '\pard\intbl\qc Decorative\cell\row'
                        db '\pard\sa100}', 0

    snip_table_formula  db ' =SUM(ABOVE) ', 0

    snip_equation       db '{\rtf1\ansi\ansicpg1251\deff0{\fonttbl{\f0\fnil\fcharset0 Calibri;}{\f1\fnil\fcharset0 Cambria Math;}}\viewkind1\uc1'
                        db '\pard\qc\sb120\sa120\f1\fs24 x = (-b \u177? \u8730?(b\u178? - 4ac)) / (2a)    |    e^(i\u960?) + 1 = 0\par}', 0

    snip_eq_quadratic   db '{\rtf1\ansi\ansicpg1251\deff0{\fonttbl{\f0\fnil\fcharset0 Calibri;}{\f1\fnil\fcharset0 Cambria Math;}}\viewkind1\uc1'
                        db '\pard\qc\sb120\sa120\f1\fs24 x = (-b \u177? \u8730?(b\u178? - 4ac)) / (2a)\par}', 0

    snip_eq_euler       db '{\rtf1\ansi\ansicpg1251\deff0{\fonttbl{\f0\fnil\fcharset0 Calibri;}{\f1\fnil\fcharset0 Cambria Math;}}\viewkind1\uc1'
                        db '\pard\qc\sb120\sa120\f1\fs24 e^(i\u960?) + 1 = 0\par}', 0

    snip_eq_circle      db '{\rtf1\ansi\ansicpg1251\deff0{\fonttbl{\f0\fnil\fcharset0 Calibri;}{\f1\fnil\fcharset0 Cambria Math;}}\viewkind1\uc1'
                        db '\pard\qc\sb120\sa120\f1\fs24 A = \u960?r\u178?\par}', 0

    snip_eq_pythagoras  db '{\rtf1\ansi\ansicpg1251\deff0{\fonttbl{\f0\fnil\fcharset0 Calibri;}{\f1\fnil\fcharset0 Cambria Math;}}\viewkind1\uc1'
                        db '\pard\qc\sb120\sa120\f1\fs24 a\u178? + b\u178? = c\u178?\par}', 0

    snip_eq_energy      db '{\rtf1\ansi\ansicpg1251\deff0{\fonttbl{\f0\fnil\fcharset0 Calibri;}{\f1\fnil\fcharset0 Cambria Math;}}\viewkind1\uc1'
                        db '\pard\qc\sb120\sa120\f1\fs24 E = mc\u178?\par}', 0

    snip_eq_integral    db '{\rtf1\ansi\ansicpg1251\deff0{\fonttbl{\f0\fnil\fcharset0 Calibri;}{\f1\fnil\fcharset0 Cambria Math;}}\viewkind1\uc1'
                        db '\pard\qc\sb120\sa120\f1\fs24 \u8747? e^(-x\u178?) dx = \u8730?\u960? / 2\par}', 0

    snip_eq_sum         db '{\rtf1\ansi\ansicpg1251\deff0{\fonttbl{\f0\fnil\fcharset0 Calibri;}{\f1\fnil\fcharset0 Cambria Math;}}\viewkind1\uc1'
                        db '\pard\qc\sb120\sa120\f1\fs24 \u8721? (1 / n\u178?) = \u960?\u178? / 6\par}', 0

    snip_eq_fraction    db '{\rtf1\ansi\ansicpg1251\deff0{\fonttbl{\f0\fnil\fcharset0 Calibri;}{\f1\fnil\fcharset0 Cambria Math;}}\viewkind1\uc1'
                        db '\pard\qc\sb120\sa120\f1\fs24 (a) / (b)\par}', 0

    snip_eq_radical     db '{\rtf1\ansi\ansicpg1251\deff0{\fonttbl{\f0\fnil\fcharset0 Calibri;}{\f1\fnil\fcharset0 Cambria Math;}}\viewkind1\uc1'
                        db '\pard\qc\sb120\sa120\f1\fs24 \u8730?(x)\par}', 0

    snip_picture_box    db 13, 10
                        db '+----------------------------------------------------------------------+', 13, 10
                        db '|  [ РИСУНОК / ИЗОБРАЖЕНИЕ: ОБТЕКАНИЕ ТЕКСТОМ WORD 365 ]               |', 13, 10
                        db '|  +---------------------+   Текст документа обтекает изображение     |', 13, 10
                        db '|  | [ ПАРАМЕТРЫ РАЗМЕТ ]|   по контуру рамки (Square Text Wrapping).  |', 13, 10
                        db '|  | Разрешение: Высокое |   Здесь размещается аналитический текст,    |', 13, 10
                        db '|  | Выравнивание: Слева |   описание схемы и параметров расчета.      |', 13, 10
                        db '|  +---------------------+                                             |', 13, 10
                        db '|  Рис. 1 -- Структурная схема и обтекание текстом                     |', 13, 10
                        db '+----------------------------------------------------------------------+', 13, 10, 13, 10, 0

    snip_callout_box    db 13, 10
                        db '  +------------------------------------------------------------------+', 13, 10
                        db '  | NOTE / CALLOUT: Key takeaway highlighted in document block.      |', 13, 10
                        db '  +------------------------------------------------------------------+', 13, 10, 13, 10, 0

    snip_hyperlink      db 'https://github.com/docx-viewer-pro ', 0
    snip_bookmark       db '[Bookmark: #Section_Ref] ', 0
    snip_header         db '--- [DOCUMENT HEADER: Word Viewer Pro x64 Executive Report] ---', 13, 10, 13, 10, 0
    snip_footer         db 13, 10, '--- [DOCUMENT FOOTER: Confidential  |  Page 1] ---', 13, 10, 0
    snip_pagenum        db ' [Page 1] ', 0
    snip_symbols        db ' © ® ™ € £ ¥ § ¶ • ± × ÷ ≈ ≠ ≤ ≥ ', 0
    snip_hrule          db 13, 10, '________________________________________________________________________', 13, 10, 13, 10, 0

    snip_toc            db 13, 10
                        db 'TABLE OF CONTENTS', 13, 10
                        db '------------------------------------------------------------------------', 13, 10
                        db '  1. Executive Summary .......................................... Page 1', 13, 10
                        db '  2. Key Capabilities & Word 365 Light Ribbon ................... Page 1', 13, 10
                        db '  3. Quarterly Performance Overview Table ....................... Page 1', 13, 10
                        db '  4. Native x86-64 Assembly Engine .............................. Page 2', 13, 10
                        db '------------------------------------------------------------------------', 13, 10, 13, 10, 0

    snip_footnote       db ' [1] ', 0
    snip_footnote_body  db 13, 10, '____________________', 13, 10, '[1] Footnote reference added via Word Viewer Pro x64.', 13, 10, 0
    snip_endnote        db 13, 10, '[i] Endnote: Primary source verified.', 13, 10, 0
    snip_citation       db ' (Smith & Doe, 2026) ', 0
    snip_biblio         db 13, 10, 'REFERENCES & BIBLIOGRAPHY', 13, 10
                        db '  * Smith, J., & Doe, A. (2026). High-Performance Native Document Systems. Tech Press.', 13, 10, 0
    snip_caption        db 13, 10, 'Figure 1: Caption description for table or illustration.', 13, 10, 0
    snip_comment        db ' [Comment: Please review this section before final sign-off.] ', 0
    fmt_date_str        db ' %04d-%02d-%02d %02d:%02d ', 0

    ; Dialog Titles & Messages
    dlg_wc_title        db 'Word Count & Readability Statistics (x64 ASM)', 0
    dlg_wc_fmt          db 'Word Viewer Pro - Native x64 Document Statistics:', 13, 10, 13, 10
                        db '  * Pages (A4 Estimate):       %d', 13, 10
                        db '  * Words:                     %d', 13, 10
                        db '  * Characters (with spaces):  %d', 13, 10
                        db '  * Characters (no spaces):    %d', 13, 10
                        db '  * Paragraphs:                %d', 13, 10
                        db '  * Lines:                     %d', 13, 10
                        db '  * Est. Reading Time:         %d min %d sec', 13, 10
                        db '  * FNV-1a 64-bit Hash:        0x%08X%08X', 13, 10, 13, 10
                        db 'Computed via x86-64 Assembly TextStats & Fnv1a64 Engine.', 0

    dlg_bench_title     db 'x64 FASM Text Engine Benchmark', 0
    dlg_bench_fmt       db 'x86-64 Assembly Document Engine Benchmark Results:', 13, 10, 13, 10
                        db '  * Iterations Executed:     10,000 full document passes', 13, 10
                        db '  * Total Characters Scanned: %d chars', 13, 10
                        db '  * Elapsed Hardware Time:    %d ms', 13, 10
                        db '  * Words Detected per Pass:  %d words', 13, 10
                        db '  * FNV-1a 64-bit Checksum:   0x%08X%08X', 13, 10, 13, 10
                        db '100%% Native 64-bit Register Pipeline (Zero Heap Allocations).', 0

    dlg_keys_title      db 'Keyboard Shortcuts Reference', 0
    dlg_keys_msg        db 'Word Viewer Pro x64 - Keyboard Shortcuts:', 13, 10, 13, 10
                        db '  Ctrl+N          New Blank Document', 13, 10
                        db '  Ctrl+O          Open Document (.docx, .rtf, .txt, .md)', 13, 10
                        db '  Ctrl+S          Save Document', 13, 10
                        db '  Ctrl+Z / Y      Undo / Redo', 13, 10
                        db '  Ctrl+X / C / V  Cut / Copy / Paste', 13, 10
                        db '  Ctrl+A          Select All', 13, 10
                        db '  Ctrl+F          Find Text in Document', 13, 10
                        db '  Ctrl+B / I / U  Bold / Italic / Underline', 13, 10
                        db '  Ctrl+L / E / R  Align Left / Center / Right', 13, 10
                        db '  Ctrl+0          Reset Zoom (100%)', 13, 10
                        db '  F1              Show Keyboard Shortcuts', 0

    dlg_asm_title       db 'x64 FASM Native Engine Architecture', 0
    dlg_asm_msg         db 'Word Viewer Pro - x64 Flat Assembler Architecture:', 13, 10, 13, 10
                        db '  * Standalone GUI Binary:   docx_gui64.exe (PE64 Native Win32/GDI)', 13, 10
                        db '  * Shared Acceleration DLL: docx_text64.dll (PE64 Export Library)', 13, 10
                        db '  * XML Parser Kernel:       DocxXmlToText (Single-pass state machine)', 13, 10
                        db '  * Statistics Kernel:       TextStats (UTF-8 aware word/line/para count)', 13, 10
                        db '  * Integrity Hash Kernel:   Fnv1a64 (64-bit prime 0x100000001B3)', 13, 10
                        db '  * Calling Convention:      Microsoft x64 ABI (RCX, RDX, R8, R9)', 0

    dlg_about_title     db 'About Word Viewer Pro [x64 FASM Native Edition]', 0
    dlg_about_msg       db 'Word Viewer Pro - 64-Bit Native Assembler Edition', 13, 10
                        db 'Version 2.0 (Word 365 Light Theme)', 13, 10, 13, 10
                        db 'Built with Flat Assembler (FASM x86-64) using modular Win64 API,', 13, 10
                        db 'owner-drawn Word 365 ribbon controls, RichEdit 5.0 typography,', 13, 10
                        db 'A4 page layout canvas, and native .docx XML extraction.', 0

    msg_saved_ok        db 'Document saved successfully!', 0
    msg_pdf_exported    db 'PDF document exported successfully!', 0
    msg_opened_ok       db 'Document loaded successfully!', 0
    msg_demo_loaded     db 'Loaded executive sample document.', 0
    wnd_title_demo      db 'Word Viewer Pro - Sample Executive Report [x64 FASM Native Edition]', 0
    msg_painter_copied  db 'Format Painter active: Select text in the document to apply formatting.', 0
    msg_painter_applied db 'Format Painter: Formatting applied to selection!', 0
    msg_painter_cancel  db 'Format Painter cancelled.', 0
    msg_find_not_found  db 'Search text not found in document.', 0
    msg_find_found      db 'Match found and highlighted in document.', 0
    msg_spell_ok        db 'Spell Check & Proofing complete: Document looks clean!', 0
    msg_track_on        db 'Track Changes mode: Active (edits monitored).', 0
    msg_track_off       db 'Track Changes mode: Disabled.', 0

    ; DOCX & PDF extraction/conversion command templates
    fmt_docx_temp_rtf   db '%sdocx_view_tmp.rtf', 0
    fmt_docx_rtf_cmd    db 'cmd.exe /c "C:\proekts\docx_viewer\.venv\Scripts\python.exe" -m docx_viewer.cli "%s" --rtf "%s" 2>nul || uv run --directory C:\proekts\docx_viewer docx-viewer "%s" --rtf "%s" 2>nul', 0
    fmt_docx_temp_save_rtf db '%sdocx_export_tmp.rtf', 0
    fmt_docx_pdf_cmd    db 'cmd.exe /c "C:\proekts\docx_viewer\.venv\Scripts\python.exe" -m docx_viewer.cli "%s" --pdf "%s" 2>nul || uv run --directory C:\proekts\docx_viewer docx-viewer "%s" --pdf "%s" 2>nul', 0
    fmt_docx_temp_xml   db '%sdocx_view_tmp_document.xml', 0
    fmt_docx_cmd        db 'cmd.exe /c tar -xf "%s" -O word/document.xml > "%s" 2>nul', 0
    szDocxXmlEntry      db 'word/document.xml', 0
    msg_docx_err        db 'Failed to extract word/document.xml from DOCX archive.', 0

    ; Custom Colors for ChooseColorA (16 COLORREFs)
    align 4
    custom_colors       dd 00000000h, 009A572Bh, 00C78402h, 001E2DD7h
                        dd 00467321h, 00317DEDh, 00800080h, 00008080h
                        dd 00555555h, 00C07000h, 0000C0FFh, 0099FF99h
                        dd 00FFFF99h, 00FFCC99h, 00CC99FFh, 00FFFFFFh

    ; Highlight Color Cycle Table (Yellow, Cyan, Light Green, Pink, Clear/White)
    highlight_colors    dd 0000FFFFh, 00FFFF00h, 0099FF99h, 00CBC0FFh, 00FFFFFFh
    highlight_idx       dd 0

    ; App Icon paths
    hAppIcon            dq 0
    hAppIconSm          dq 0
    hDialogHook         dq 0
    szIconFile          db 'app_icon.ico', 0
    szIconFileAsm       db 'asm\app_icon.ico', 0
    szIconFileParent    db '..\app_icon.ico', 0
    szIconFilePkg       db 'docx_viewer\app_icon.ico', 0

    ; Runtime Handles & State
    hInst               dq 0
    hWnd                dq 0
    hMenu               dq 0
    hSubMenuFile        dq 0
    hSubMenuEdit        dq 0
    hSubMenuView        dq 0
    hSubMenuInsert      dq 0
    hSubMenuTable       dq 0
    hSubMenuEquation    dq 0
    hSubMenuLayout      dq 0
    hSubMenuOrient      dq 0
    hSubMenuMargins     dq 0
    hSubMenuFormat      dq 0
    hSubMenuTools       dq 0
    hSubMenuHelp        dq 0
    hContextMenu        dq 0

    ptCursor            dd 0, 0

    hRibbonTabs         dq 0
    hRulerBar           dq 0
    hEditor             dq 0
    hStatusBar          dq 0
    hVScrollBar         dq 0
    hSearchEdit         dq 0
    hBtnSearchGo        dq 0
    hComboFont          dq 0
    hComboSize          dq 0
    origSearchProc      dq 0
    origRibbonTabsProc  dq 0
    origGroupBoxProc    dq 0
    origRulerProc       dq 0

    ; Cursors & Ruler Interaction
    hCursorSizeWE       dq 0
    hCursorSizeNS       dq 0
    hCursorArrow        dq 0
    ruler_drag_mode     dd 0    ; 0=none, 1=left margin, 2=right margin, 3=first line indent, 4=hanging indent
    ruler_first_line    dd 0    ; first line indent pixel offset
    ruler_hanging_indent dd 0   ; hanging indent pixel offset
    cur_top_margin_px   dd 48   ; top margin inside A4 card (default 48px, interactive on vertical ruler)
    v_ruler_dragging    dd 0    ; 1 if dragging top margin on vertical ruler

    ; Fonts
    hFontUI             dq 0
    hFontSmall          dq 0
    hFontBold           dq 0
    hFontItalic         dq 0
    hFontBoldItalic     dq 0
    hFontMono           dq 0
    hFontDocDefault     dq 0
    hFontStyleH1        dq 0
    hFontSymbol         dq 0
    hFontStyleH2        dq 0
    hFontRuler          dq 0

    ; GDI Brushes & Pens (Word 365 Light Palette)
    hBrDeskBg           dq 0    ; #F0F2F5 (BGR 0x00F5F2F0)
    hBrPageBg           dq 0    ; #FFFFFF (or Sepia/Mint)
    hBrRulerBg          dq 0    ; #F8FAFC (BGR 0x00FCFAF8)
    hBrRulerMargin      dq 0    ; #DDE5F0 (BGR 0x00F0E5DD)
    hBrBtnFace          dq 0    ; #F8FAFC
    hBrBtnHover         dq 0    ; #E0F2FE (BGR 0x00FEF2E0)
    hBrBtnPress         dq 0    ; #BAE6FD (BGR 0x00FDE6BA)
    hBrAccentBlue       dq 0    ; #0284C7 (BGR 0x00C78402)
    hBrAccentHover      dq 0    ; #0369A1 (BGR 0x00A16903)
    hBrWordNavy         dq 0    ; #185ABD (BGR 0x00BD5A18)
    hBrBlue             dq 0    ; #185ABD (BGR 0x00BD5A18)
    hBrGreen            dq 0    ; #16A34A (BGR 0x004AA316)
    hBrOrange           dq 0    ; #EA580C (BGR 0x000C58EA)
    hBrYellow           dq 0    ; #FACC15 (BGR 0x0015CCFA)
    hBrRed              dq 0    ; #DC2626 (BGR 0x002626DC)
    hBrWhite            dq 0    ; #FFFFFF
    hBrCyan             dq 0    ; #06B6D4 (BGR 0x00D4B606)
    hBrGray             dq 0    ; #94A3B8 (BGR 0x00B8A394)
    hBrLightBlue        dq 0    ; #BAE6FD (BGR 0x00FDE6BA)
    hBrDarkBlue         dq 0    ; #1E3A8A (BGR 0x008A3A1E)

    hPenBorder          dq 0    ; #CBD5E1 (BGR 0x00E1D5CB)
    hPenBorderHover     dq 0    ; #0284C7 (BGR 0x00C78402)
    hPenBorderPress     dq 0    ; #0369A1 (BGR 0x00A16903)
    hPenPageBorder      dq 0    ; #CBD5E1
    hPenPageShadow      dq 0    ; #94A3B8 (BGR 0x00B8A394)
    hPenRulerTick       dq 0    ; #64748B (BGR 0x008B7464)
    hPenRulerMarker     dq 0    ; #475569 (BGR 0x00695547)
    hPenBlue            dq 0    ; #185ABD
    hPenGreen           dq 0    ; #16A34A
    hPenOrange          dq 0    ; #EA580C
    hPenRed             dq 0    ; #DC2626
    hPenYellow          dq 0    ; #FACC15 (BGR 0x0015CCFA)
    hPenDark            dq 0    ; #1E293B (BGR 0x003B291E)
    hPenDark2           dq 0    ; #1E293B, width=2
    hPenWhite           dq 0    ; #FFFFFF
    hPenNull            dq 0    ; PS_NULL
    hPenAccentBlue      dq 0    ; #0284C7 (BGR 0x00C78402)
    hPenAccentBlue2     dq 0    ; #0284C7, width=2

    ; Glyph & Style Card Strings
    szGlyphA            db 'A', 0
    szGlyphB            db 'B', 0
    szGlyphI            db 'I', 0
    szGlyphU            db 'U', 0
    szGlyphS            db 'S', 0
    szGlypha            db 'a', 0
    szGlyphi            db 'i', 0
    szGlyph1            db '1', 0
    szGlyphH1           db 'H1', 0
    szGlyph123          db '123', 0
    szGlyphCal          db '31', 0
    szGlyphAB           db 'ab', 0
    szGlyphABC          db 'ABC', 0
    szGlyphW            db 'W', 0
    szStylePreviewText  db 'AaBbCc', 0

    ; Document & View State
    cur_ribbon_tab      dd 0
    cur_zoom_pct        dd 100
    show_ruler          dd 1
    track_changes       dd 0
    cur_margin_px       dd 72   ; Normal margin (72px left/right inside A4, matching Python)
    cur_page_width      dd 820  ; A4 page width in pixels at 100% zoom
    cur_page_bg_color   dd 00FFFFFFh
    cur_font_size_pt    dd 11
    cur_align_mode      dd PFA_LEFT
    find_last_pos       dd 0

    ; Page Canvas Coordinates (updated on WM_SIZE)
    page_rect_left      dd 200
    page_rect_top       dd 156
    page_rect_right     dd 1020
    page_rect_bottom    dd 760

    rcRibbonArea        dd 0, 0, 1600, 122
    rcGlyphTemp         dd 0, 0, 0, 0
    ptRulerPoly         dd 0, 0, 0, 0, 0, 0
    szRulerNumBuf       db 0, 0, 0, 0

    ; Structs & Buffers
    align 16
    wc                  rb 80
    msgbuf              rb 48
    ps                  rb 72
    icc                 rb 8
    tcitem              rb 48
    charfmt             rb 128  ; CHARFORMAT2A is 116 bytes
    paraFmt             rb 192  ; PARAFORMAT2 is 188 bytes
    choose_clr          rb 72   ; CHOOSECOLORA is 72 bytes on x64
    sys_time            rb 16   ; SYSTEMTIME
    chrg                dd 0, 0 ; CHARRANGE
    align 16
    ofn                 rb 160
    painter_active      dd 0
    align 8
    charfmt_painter     rb 128
    paraFmt_painter     rb 192
    szOpenFileBuf       rb 512

    align 8
    stats_out           rq 5    ; [chars, chars_no_spaces, words, lines, paragraphs]
    doc_hash_val        dq 0
    bench_freq          dq 0
    bench_start         dq 0
    bench_end           dq 0

    szFileName          rb 512
    szTempRtfPath       rb 512
    szTempPdfPath       rb 512
    szTempXmlPath       rb 512
    szCmdBuf            rb 1536
    szFindQuery         rb 256
    szBtnText           rb 128
    szTemp              rb 2048
    szStatusBuf         rb 512

    ; Find and Replace Dialog State & Strings
    dlg_find_class      db 'WordViewerPro_FindReplace', 0
    dlg_find_title      db 'Find and Replace', 0
    lbl_find_what       db 'Find what:', 0
    lbl_replace_with    db 'Replace with:', 0
    chk_match_case      db 'Match case', 0
    chk_match_word      db 'Match whole word only', 0
    btn_find_next_txt   db 'Find Next', 0
    btn_replace_one_txt db 'Replace', 0
    btn_replace_all_txt db 'Replace All', 0
    btn_find_close_txt  db 'Close', 0
    msg_find_ready      db 'Enter search text and click Find Next.', 0
    msg_find_match      db 'Match found and selected in document.', 0
    msg_find_nomatch    db 'Word has finished searching. String not found.', 0
    msg_find_enter      db 'Please enter a search string.', 0
    msg_find_replaced   db 'Word has replaced %d occurrence(s).', 0
    msg_find_one_rep    db 'Replaced match.', 0

    hWndFindDlg         dq 0
    hFindEditQuery      dq 0
    hFindEditReplace    dq 0
    hFindChkCase        dq 0
    hFindChkWord        dq 0
    hFindStaticStatus   dq 0
    szReplaceWith       rb 256
    szFindStatusBuf     rb 256
    align 8
    findTextEx          rb 40

    ; Paragraph Dialog State & Strings (Word 365 Paragraph Formatting)
    dlg_para_class      db 'WordViewerPro_ParaDlg', 0
    dlg_para_title      db 'Paragraph Formatting (Word 365)', 0
    align 2
    wszParaTitle        du 'Paragraph Formatting (Word 365)', 0
    wszParaClass        du 'WordViewerPro_ParaDlg', 0
    lbl_para_general    db 'Общие параметры', 0
    lbl_para_align      db 'Выравнивание:', 0
    lbl_para_indent_grp db 'Отступы', 0
    lbl_para_ind_l      db 'Слева:', 0
    lbl_para_ind_r      db 'Справа:', 0
    lbl_para_special    db 'Первая строка:', 0
    lbl_para_spc_grp    db 'Интервалы', 0
    lbl_para_spc_bef    db 'Перед (Before):', 0
    lbl_para_spc_aft    db 'После (After):', 0
    lbl_para_lspc       db 'Междустрочный:', 0
    btn_para_ok_txt     db 'OK', 0
    btn_para_cancel_txt db 'Отмена', 0

    para_opt_align_l    db 'По левому краю (Left)', 0
    para_opt_align_c    db 'По центру (Center)', 0
    para_opt_align_r    db 'По правому краю (Right)', 0
    para_opt_align_j    db 'По ширине (Justify)', 0

    para_opt_spec_none  db '(нет)', 0
    para_opt_spec_first db 'Отступ 1.25 см (First-line)', 0
    para_opt_spec_hang  db 'Выступ 1.25 см (Hanging)', 0

    para_opt_ind_0      db '0 см', 0
    para_opt_ind_05     db '0.5 см', 0
    para_opt_ind_10     db '1.0 см', 0
    para_opt_ind_125    db '1.25 см', 0
    para_opt_ind_15     db '1.5 см', 0
    para_opt_ind_20     db '2.0 см', 0
    para_opt_ind_25     db '2.5 см', 0

    align 4
    para_indent_vals    dd 0, 284, 567, 709, 850, 1134, 1417

    para_opt_spc_0      db '0 пт', 0
    para_opt_spc_6      db '6 пт', 0
    para_opt_spc_12     db '12 пт', 0
    para_opt_spc_18     db '18 пт', 0
    para_opt_spc_24     db '24 пт', 0

    align 4
    para_spc_bef_vals   dd 0, 120, 240, 360, 480

    para_opt_spca_0     db '0 пт', 0
    para_opt_spca_6     db '6 пт', 0
    para_opt_spca_8     db '8 пт', 0
    para_opt_spca_10    db '10 пт', 0
    para_opt_spca_12    db '12 пт', 0
    para_opt_spca_18    db '18 пт', 0

    align 4
    para_spc_aft_vals   dd 0, 120, 160, 200, 240, 360

    para_opt_lspc_10    db 'Одинарный (1.0)', 0
    para_opt_lspc_115   db '1.15 строки (Word)', 0
    para_opt_lspc_15    db '1.5 строки', 0
    para_opt_lspc_20    db 'Двойной (2.0)', 0
    para_opt_lspc_25    db '2.5 строки', 0
    para_opt_lspc_30    db 'Тройной (3.0)', 0

    hWndParaDlg         dq 0
    hParaCbAlign        dq 0
    hParaCbIndL         dq 0
    hParaCbIndR         dq 0
    hParaCbSpecial      dq 0
    hParaCbSpcBef       dq 0
    hParaCbSpcAft       dq 0
    hParaCbLspc         dq 0
    hParaBtnOk          dq 0
    hParaBtnCancel      dq 0

    ; Font Dialog State & Strings (Word 365 Font Settings)
    dlg_font_class      db 'WordViewerPro_FontDlg', 0
    dlg_font_title      db 'Font Settings (Word 365)', 0
    align 2
    wszFontTitle        du 'Font Settings (Word 365)', 0
    wszFontClass        du 'WordViewerPro_FontDlg', 0
    lbl_font_family     db 'Шрифт:', 0
    lbl_font_style      db 'Начертание:', 0
    lbl_font_size       db 'Размер:', 0
    lbl_font_effects_grp db 'Видоизменение', 0
    chk_font_strike_txt db 'Зачеркнутый (Strikethrough)', 0
    chk_font_under_txt  db 'Подчеркнутый (Underline)', 0
    btn_font_color_txt  db 'Цвет текста...', 0
    lbl_font_preview_grp db 'Образец (Preview)', 0
    lbl_font_sample_txt db 'АбвгдеёЖж ABCabc 123 0123456789', 0
    btn_font_ok_txt     db 'OK', 0
    btn_font_cancel_txt db 'Отмена', 0

    fnt_style_reg       db 'Обычный (Regular)', 0
    fnt_style_it        db 'Курсив (Italic)', 0
    fnt_style_b         db 'Полужирный (Bold)', 0
    fnt_style_bi        db 'Полужирный курсив (Bold Italic)', 0

    hWndFontDlg         dq 0
    hFontCbFamily       dq 0
    hFontCbStyle        dq 0
    hFontCbSize         dq 0
    hFontChkStrike      dq 0
    hFontChkUnder       dq 0
    hFontBtnColor       dq 0
    hFontStaticPreview  dq 0
    hFontBtnOk          dq 0
    hFontBtnCancel      dq 0
    cur_dlg_font_color  dd 002A170Fh
    hFontPreviewFont    dq 0

    ; Line Spacing & Paragraph Status Strings
    msg_lspc_fmt        db 'Line Spacing: %s', 0
    str_lspc_10         db '1.0 (Single)', 0
    str_lspc_115        db '1.15 (Word Default)', 0
    str_lspc_15         db '1.5 lines', 0
    str_lspc_20         db '2.0 (Double)', 0
    str_lspc_25         db '2.5 lines', 0
    str_lspc_30         db '3.0 lines', 0
    msg_spc_bef_fmt     db 'Paragraph Spacing Before: %d pt', 0
    msg_spc_aft_fmt     db 'Paragraph Spacing After: %d pt', 0
    msg_num_on          db 'Numbered List: Activated (1., 2., 3.)', 0
    msg_num_off         db 'Numbered List: Deactivated', 0
    msg_font_applied    db 'Font settings applied.', 0
    msg_para_applied    db 'Paragraph settings applied.', 0

    cur_line_spacing_mode dd 1  ; 1 = 1.15 Word default
    cur_space_before_pt dd 0    ; 0 pt
    cur_space_after_pt  dd 8    ; 8 pt Word default
    hSubMenuLineSpacing dq 0

    align 8
    rtfStreamCookie     dq 0, 0, 0      ; [pData, cbTotal, cbRead]
    rtfEditStream       dq 0, 0, 0      ; [dwCookie, dwError, pfnCallback]
    szWideTemp          rw 4096         ; 8KB wide char buffer for Unicode math & text

    ; Equation Dialog State & Handles
    hWndEqDlg           dq 0
    hEqHeader           dq 0
    hEqCbPreset         dq 0
    hEqSymTabs          dq 0
    hEqEditLatex        dq 0
    hEqEditUni          dq 0
    hEqPreview          dq 0
    hEqChkDisplay       dq 0
    hEqFontPreview      dq 0
    hEqFontUni          dq 0
    eqClassRegistered   dd 0
    eqCurSymTab         dd 0
    align 8
    hEqSymBtns          rq 16
    wcexEq              rb 80   ; WNDCLASSEXA

    szEqClass           db 'WordEqDialogClass', 0
    szEqTitle           db 'Редактор формул — Microsoft Word Equation Tools', 0
    szStaticClass       db 'STATIC', 0
    szButtonClass       db 'BUTTON', 0
    szEditClass         db 'EDIT', 0
    align 2
    wszButtonClass      du 'BUTTON', 0
    wszStaticClass      du 'STATIC', 0
    wszEditClass        du 'EDIT', 0
    wszComboClass       du 'COMBOBOX', 0
    wszTabClass         du 'SysTabControl32', 0
    wszUpDownClass      du 'msctls_updown32', 0
    font_symbol_name    db 'Segoe UI Symbol', 0
    font_cambria_math   db 'Cambria Math', 0
    msg_err_fmt         db 'ret=%d, msg=%d', 0

    ; Equation Dialog Labels (Russian Word 365 UI)
    lbl_eq_header       db 'π Редактор формул Word', 0
    lbl_eq_presets      db 'Встроенные формулы Word:', 0
    lbl_eq_structures   db 'Структуры формул (Дроби, Индексы, Корни, Интегралы, Скобки)', 0
    lbl_eq_symbols      db 'Символы математики и алфавит', 0
    lbl_eq_input_grp    db 'Ввод формулы (LaTeX / UnicodeMath)', 0
    lbl_eq_latex        db 'LaTeX:', 0
    lbl_eq_uni          db 'UnicodeMath:', 0
    lbl_eq_preview      db 'Предварительный просмотр формулы (Live Preview)', 0
    lbl_eq_chk_disp     db 'Выключная формула (по центру страницы)', 0

    ; Preset Dropdown Titles
    pre_title_quad      db 'Квадратное уравнение', 0
    pre_title_euler     db 'Тождество Эйлера', 0
    pre_title_circ      db 'Площадь круга', 0
    pre_title_pyth      db 'Теорема Пифагора', 0
    pre_title_energy    db 'Эквивалентность массы и энергии', 0
    pre_title_integ     db 'Интеграл Гаусса', 0
    pre_title_sum       db 'Ряд Базеля (Сумма)', 0
    pre_title_binom     db 'Бином Ньютона', 0
    pre_title_trig      db 'Тригонометрическое тождество', 0

    ; Legacy Preset Button Texts (kept for compatibility)
    btn_eq_pre_quad     db 'Quadratic', 0
    btn_eq_pre_euler    db 'Euler', 0
    btn_eq_pre_circ     db 'Circle', 0
    btn_eq_pre_pyth     db 'Pythagoras', 0
    btn_eq_pre_energy   db 'Energy', 0
    btn_eq_pre_integ    db 'Integral', 0
    btn_eq_pre_sum      db 'Sum', 0
    btn_eq_pre_frac     db 'Fraction', 0
    btn_eq_pre_rad      db 'Radical', 0

    ; 16 Math Structure Button Titles & LaTeX Templates (2 rows of 8)
    btn_str_01          db 'Дробь', 0
    btn_str_02          db 'Степень', 0
    btn_str_03          db 'Индекс', 0
    btn_str_04          db 'Двойной инд.', 0
    btn_str_05          db 'Корень', 0
    btn_str_06          db 'Корень n-й', 0
    btn_str_07          db 'Интеграл', 0
    btn_str_08          db 'Сумма', 0
    btn_str_09          db 'Произведение', 0
    btn_str_10          db 'Скобки ()', 0
    btn_str_11          db 'Скобки []', 0
    btn_str_12          db 'Модуль', 0
    btn_str_13          db 'Предел', 0
    btn_str_14          db 'Матрица 2x2', 0
    btn_str_15          db 'Система', 0
    btn_str_16          db 'Вектор', 0

    tok_str_01          db '\frac{a}{b}', 0
    tok_str_02          db 'x^{2}', 0
    tok_str_03          db 'x_{i}', 0
    tok_str_04          db 'x_{i}^{2}', 0
    tok_str_05          db '\sqrt{x}', 0
    tok_str_06          db '\sqrt[n]{x}', 0
    tok_str_07          db '\int_{a}^{b} f(x) dx', 0
    tok_str_08          db '\sum_{i=1}^{n} x_{i}', 0
    tok_str_09          db '\prod_{k=1}^{n} a_{k}', 0
    tok_str_10          db '\left( x \right)', 0
    tok_str_11          db '\left[ x \right]', 0
    tok_str_12          db '\left| x \right|', 0
    tok_str_13          db '\lim_{x \to 0} f(x)', 0
    tok_str_14          db '\begin{pmatrix} a & b \\ c & d \end{pmatrix}', 0
    tok_str_15          db '\begin{cases} x + y = 1 \\ x - y = 0 \end{cases}', 0
    tok_str_16          db '\vec{v}', 0

    ; Legacy structure button texts & tokens
    btn_eq_str_frac     db '\frac{a}{b}', 0
    btn_eq_str_pow      db 'x^{2}', 0
    btn_eq_str_sub      db 'x_{i}', 0
    btn_eq_str_sqrt     db '\sqrt{x}', 0
    btn_eq_str_int      db '\int', 0
    btn_eq_str_sum      db '\sum', 0
    btn_eq_str_paren    db '(x)', 0
    btn_eq_str_lim      db '\lim', 0

    tok_str_frac        db '\frac{a}{b} ', 0
    tok_str_pow         db '^{2} ', 0
    tok_str_sub         db '_{i} ', 0
    tok_str_sqrt        db '\sqrt{x} ', 0
    tok_str_int         db '\int_{0}^{\infty} f(x) dx ', 0
    tok_str_sum         db '\sum_{n=1}^{\infty} ', 0
    tok_str_paren       db '\left( x \right) ', 0
    tok_str_lim         db '\lim_{x \to 0} ', 0

    ; Symbol Category Tab Titles
    sym_tab_0           db 'Операторы', 0
    sym_tab_1           db 'Греческие (строчные)', 0
    sym_tab_2           db 'Греческие (прописные)', 0
    sym_tab_3           db 'Анализ и исчисление', 0
    sym_tab_4           db 'Стрелки и логика', 0

    ; Symbol UTF-8 Display Glyphs & LaTeX Tokens
    ; Category 0: Операторы (12)
    u_pm        db '±', 0
    t_pm        db '\pm ', 0
    u_times     db '×', 0
    t_times     db '\times ', 0
    u_div       db '÷', 0
    t_div       db '\div ', 0
    u_cdot      db '·', 0
    t_cdot      db '\cdot ', 0
    u_mp        db '∓', 0
    t_mp        db '\mp ', 0
    u_le        db '≤', 0
    t_le        db '\le ', 0
    u_ge        db '≥', 0
    t_ge        db '\ge ', 0
    u_ne        db '≠', 0
    t_ne        db '\ne ', 0
    u_approx    db '≈', 0
    t_approx    db '\approx ', 0
    u_equiv     db '≡', 0
    t_equiv     db '\equiv ', 0
    u_inf       db '∞', 0
    t_inf       db '\infty ', 0
    u_propto    db '∝', 0
    t_propto    db '\propto ', 0

    ; Category 1: Греческие строчные (15)
    u_alpha     db 'α', 0
    t_alpha     db '\alpha ', 0
    u_beta      db 'β', 0
    t_beta      db '\beta ', 0
    u_gamma     db 'γ', 0
    t_gamma     db '\gamma ', 0
    u_delta     db 'δ', 0
    t_delta     db '\delta ', 0
    u_eps       db 'ε', 0
    t_eps       db '\epsilon ', 0
    u_theta     db 'θ', 0
    t_theta     db '\theta ', 0
    u_lambda    db 'λ', 0
    t_lambda    db '\lambda ', 0
    u_mu        db 'μ', 0
    t_mu        db '\mu ', 0
    u_pi        db 'π', 0
    t_pi        db '\pi ', 0
    u_rho       db 'ρ', 0
    t_rho       db '\rho ', 0
    u_sigma     db 'σ', 0
    t_sigma     db '\sigma ', 0
    u_tau       db 'τ', 0
    t_tau       db '\tau ', 0
    u_phi       db 'φ', 0
    t_phi       db '\phi ', 0
    u_psi       db 'ψ', 0
    t_psi       db '\psi ', 0
    u_omega     db 'ω', 0
    t_omega     db '\omega ', 0

    ; Category 2: Греческие прописные (10)
    u_Gamma     db 'Γ', 0
    t_Gamma     db '\Gamma ', 0
    u_Delta     db 'Δ', 0
    t_Delta     db '\Delta ', 0
    u_Theta     db 'Θ', 0
    t_Theta     db '\Theta ', 0
    u_Lambda    db 'Λ', 0
    t_Lambda    db '\Lambda ', 0
    u_Xi        db 'Ξ', 0
    t_Xi        db '\Xi ', 0
    u_Pi        db 'Π', 0
    t_Pi        db '\Pi ', 0
    u_Sigma     db 'Σ', 0
    t_Sigma     db '\Sigma ', 0
    u_Phi       db 'Φ', 0
    t_Phi       db '\Phi ', 0
    u_Psi       db 'Ψ', 0
    t_Psi       db '\Psi ', 0
    u_Omega     db 'Ω', 0
    t_Omega     db '\Omega ', 0

    ; Category 3: Анализ и исчисление (8)
    u_int       db '∫', 0
    t_int       db '\int ', 0
    u_iint      db '∬', 0
    t_iint      db '\iint ', 0
    u_oint      db '∮', 0
    t_oint      db '\oint ', 0
    u_sum       db '∑', 0
    t_sum       db '\sum ', 0
    u_prod      db '∏', 0
    t_prod      db '\prod ', 0
    u_part      db '∂', 0
    t_part      db '\partial ', 0
    u_nabla     db '∇', 0
    t_nabla     db '\nabla ', 0
    u_sqrt      db '√', 0
    t_sqrt      db '\sqrt{} ', 0

    ; Category 4: Стрелки и логика (13)
    u_to        db '→', 0
    t_to        db '\to ', 0
    u_larr      db '←', 0
    t_larr      db '\leftarrow ', 0
    u_lrarr     db '↔', 0
    t_lrarr     db '\leftrightarrow ', 0
    u_Rarr      db '⇒', 0
    t_Rarr      db '\Rightarrow ', 0
    u_LRarr     db '⇔', 0
    t_LRarr     db '\Leftrightarrow ', 0
    u_in        db '∈', 0
    t_in        db '\in ', 0
    u_notin     db '∉', 0
    t_notin     db '\notin ', 0
    u_subset    db '⊂', 0
    t_subset    db '\subset ', 0
    u_cup       db '∪', 0
    t_cup       db '\cup ', 0
    u_cap       db '∩', 0
    t_cap       db '\cap ', 0
    u_forall    db '∀', 0
    t_forall    db '\forall ', 0
    u_exists    db '∃', 0
    t_exists    db '\exists ', 0
    u_empty     db '∅', 0
    t_empty     db '\emptyset ', 0

    ; Legacy Symbol WCHARs & Tokens (kept for compatibility)
    align 2
    sym_w_pi            dw 03C0h, 0
    sym_w_pm            dw 00B1h, 0
    sym_w_sqrt          dw 221Ah, 0
    sym_w_inf           dw 221Eh, 0
    sym_w_int           dw 222Bh, 0
    sym_w_sum           dw 2211h, 0
    sym_w_le            dw 2264h, 0
    sym_w_ge            dw 2265h, 0
    sym_w_ne            dw 2260h, 0
    sym_w_approx        dw 2248h, 0
    sym_w_times         dw 00D7h, 0
    sym_w_div           dw 00F7h, 0
    sym_w_alpha         dw 03B1h, 0
    sym_w_beta          dw 03B2h, 0
    sym_w_theta         dw 03B8h, 0
    sym_w_lambda        dw 03BBh, 0

    tok_sym_pi          db '\pi ', 0
    tok_sym_pm          db '\pm ', 0
    tok_sym_sqrt        db '\sqrt{} ', 0
    tok_sym_inf         db '\infty ', 0
    tok_sym_int         db '\int ', 0
    tok_sym_sum         db '\sum ', 0
    tok_sym_le          db '\le ', 0
    tok_sym_ge          db '\ge ', 0
    tok_sym_ne          db '\ne ', 0
    tok_sym_approx      db '\approx ', 0
    tok_sym_times       db '\times ', 0
    tok_sym_div         db '\div ', 0
    tok_sym_alpha       db '\alpha ', 0
    tok_sym_beta        db '\beta ', 0
    tok_sym_theta       db '\theta ', 0
    tok_sym_lambda      db '\lambda ', 0

    ; Default formula texts for presets (UTF-8 mathematical typography)
    eq_val_quad_lat     db 'x = \frac{-b \pm \sqrt{b^2 - 4ac}}{2a}', 0
    eq_val_quad_uni     db 'x = (-b ± √(b² - 4ac)) / (2a)', 0

    eq_val_euler_lat    db 'e^{i\pi} + 1 = 0', 0
    eq_val_euler_uni    db 'e^(iπ) + 1 = 0', 0

    eq_val_circ_lat     db 'A = \pi r^2', 0
    eq_val_circ_uni     db 'A = πr²', 0

    eq_val_pyth_lat     db 'a^2 + b^2 = c^2', 0
    eq_val_pyth_uni     db 'a² + b² = c²', 0

    eq_val_energy_lat   db 'E = mc^2', 0
    eq_val_energy_uni   db 'E = mc²', 0

    eq_val_integ_lat    db '\int_{0}^{\infty} e^{-x^2} dx = \frac{\sqrt{\pi}}{2}', 0
    eq_val_integ_uni    db '∫ e^(-x²) dx = √π / 2', 0

    eq_val_sum_lat      db '\sum_{n=1}^{\infty} \frac{1}{n^2} = \frac{\pi^2}{6}', 0
    eq_val_sum_uni      db '∑ (1 / n²) = π² / 6', 0

    eq_val_binom_lat    db '(x+a)^n = \sum_{k=0}^{n} \binom{n}{k} x^k a^{n-k}', 0
    eq_val_binom_uni    db '(x+a)ⁿ = ∑ C(n,k) x^k a^(n-k)', 0

    eq_val_trig_lat     db '\sin^2(\theta) + \cos^2(\theta) = 1', 0
    eq_val_trig_uni     db 'sin²(θ) + cos²(θ) = 1', 0

    eq_val_frac_lat     db '\frac{a}{b}', 0
    eq_val_frac_uni     db '(a) / (b)', 0

    eq_val_rad_lat      db '\sqrt{x}', 0
    eq_val_rad_uni      db '√(x)', 0

    ; Action Button Texts (Russian)
    btn_eq_insert_txt   db 'Вставить в документ', 0
    btn_eq_copy_txt     db 'Копировать LaTeX', 0
    btn_eq_cancel_txt   db 'Отмена', 0
    msg_latex_copied    db 'Формула LaTeX скопирована в буфер обмена!', 0
    fmt_rtf_u_escape    db '\u%d?', 0

    ; RTF Format Templates for Custom Inserted Equations (Display & Inline)
    fmt_eq_custom_rtf   db '{\rtf1\ansi\ansicpg1251\deff0{\fonttbl{\f0\fnil\fcharset0 Calibri;}{\f1\fnil\fcharset0 Cambria Math;}}\viewkind1\uc1'
                        db '\pard\qc\sb120\sa120\f1\fs24 %s\par}', 0

    fmt_eq_inline_rtf   db '{\rtf1\ansi\ansicpg1251\deff0{\fonttbl{\f0\fnil\fcharset0 Calibri;}{\f1\fnil\fcharset0 Cambria Math;}}\viewkind1\uc1'
                        db '{\f1\fs22  %s }}', 0

    szEqLatexBuf        rb 1024
    szEqUniBuf          rb 1024
    szEqEscapedLatex    rb 2048
    szEqRtfBuf          rb 4096
    szLastInsertedLatex rb 1024

    align 4
    siScroll            dd 7 dup 0

    ; Equation Editing & Subclassing State
    wpOrigEditorProc    dq 0
    isEditingEquation   dd 0
    bUpdatingEq         dd 0
    szEqExtractLatex    rb 1024
    szEqExtractUni      rb 1024
    str_latex_prefix    db 'LaTeX:', 0
    str_eqn_prefix      db '[ EQUATION', 0
    str_check_4ac       db '4ac', 0
    str_check_exp       db 'e^', 0
    str_check_sqrt      db 'sqrt', 0
    str_default_quad_lat db 'x = \frac{-b \pm \sqrt{b^2 - 4ac}}{2a} \quad | \quad e^{i\pi} + 1 = 0', 0
    str_default_demo_uni db 'x = (-b ± √(b² - 4ac)) / (2a)    |    e^(iπ) + 1 = 0', 0

    ; Table Parameters Dialog State & Handles
    tblClassRegistered  dd 0
    bUpdatingTbl        dd 0
    szTblDlgClass       db 'WordViewerTableDlg', 0
    szTblDlgTitle       db 'Вставка таблицы — Word 365', 0
    hWndTblDlg          dq 0
    hTblEditRows        dq 0
    hTblEditCols        dq 0
    hTblSpinRows        dq 0
    hTblSpinCols        dq 0
    hTblCbBorders       dq 0
    hTblCbStyle         dq 0
    hTblCbLayout        dq 0
    hTblChkHeader       dq 0
    hTblChkGrid         dq 0
    hTblLblSummary      dq 0

    tbl_cur_rows        dd 3
    tbl_cur_cols        dd 3
    tbl_cur_border      dd 0
    tbl_cur_style       dd 0
    tbl_cur_layout      dd 0
    tbl_cur_header      dd 1
    tbl_cur_gridlines   dd 1
    rcTblGrid           dd 20, 96, 200, 244

    ; Table Dialog Labels & Strings (Russian Word 365 UI)
    lbl_tbl_header      db 'Вставка таблицы', 0
    lbl_tbl_quick_grid  db 'Быстрая сетка', 0
    lbl_tbl_params_grp  db 'Параметры и оформление', 0
    lbl_tbl_rows        db 'Число строк:', 0
    lbl_tbl_cols        db 'Число столбцов:', 0
    lbl_tbl_borders     db 'Границы:', 0
    lbl_tbl_layout      db 'Тип таблицы:', 0
    lbl_tbl_style       db 'Стиль таблицы:', 0
    lbl_tbl_header_opt  db 'Строка заголовка', 0
    lbl_tbl_grid_opt    db 'Сетка Word (при скрытых линиях)', 0
    btn_tbl_insert_txt  db 'Вставить таблицу', 0
    btn_tbl_cancel_txt  db 'Отмена', 0
    btn_plus_txt        db '+', 0
    btn_minus_txt       db '-', 0

    ; Combobox Item Strings (Russian)
    tbl_opt_bdr_all     db '⊞ Все границы (видимые)', 0
    tbl_opt_bdr_none    db '⊟ Без границ (невидимые линии)', 0
    tbl_opt_bdr_outline db '🔲 Только внешние границы', 0
    tbl_opt_bdr_horiz   db '☵ Только горизонтальные', 0
    tbl_opt_bdr_top_bot db '☲ Верхняя и нижняя границы', 0
    tbl_opt_bdr_double  db '═ Двойные границы (Double)', 0
    tbl_opt_bdr_dotted  db '┈ Пунктирные границы (Dotted)', 0
    tbl_opt_bdr_dashed  db '╌ Штриховые границы (Dashed)', 0
    tbl_opt_bdr_thick   db '━ Утолщенный контур (Thick)', 0
    tbl_opt_bdr_wavy    db '~ Волнистые границы (Wavy)', 0

    tbl_opt_sty_blue    db 'Word 365 (Синий акцент)', 0
    tbl_opt_sty_gray    db 'Классическая сетка (Ч/Б)', 0
    tbl_opt_sty_green   db 'Современный Изумруд', 0
    tbl_opt_sty_slate   db 'Строгий корпоративный', 0

    tbl_opt_lay_std     db 'Стандартная сетка', 0
    tbl_opt_lay_merged  db 'Нестандартная: Сводный заголовок (Colspan)', 0
    tbl_opt_lay_asym    db 'Нестандартная: Бланк / Форма (Асимметрия)', 0
    tbl_opt_lay_rowspan db 'Нестандартная: Сводная колонка (Rowspan)', 0
    tbl_opt_lay_complex db 'Нестандартная: Сложная матрица (Строки + Столбцы)', 0

    fmt_tbl_grid_info   db '%d x %d Таблица', 0
    fmt_tbl_summary     db '%d x %d Таблица', 0
    fmt_int_d           db '%d', 0
    szTblSummaryBuf     rb 256
    szTableGenBuf       rb 32768

    ; RTF Table Generation Templates
    rtf_tbl_hdr_blue    db '{\rtf1\ansi\ansicpg1251\deff0{\fonttbl{\f0\fnil\fcharset0 Calibri;}{\f1\fnil\fcharset0 Cambria Math;}}{\colortbl ;\red15\green108\blue189;\red240\green244\blue248;\red218\green224\blue233;\red50\green50\blue50;\red255\green255\blue255;\red248\green250\blue252;}\viewkind1\uc1\pard\sa120 ', 0
    rtf_tbl_hdr_gray    db '{\rtf1\ansi\ansicpg1251\deff0{\fonttbl{\f0\fnil\fcharset0 Calibri;}{\f1\fnil\fcharset0 Cambria Math;}}{\colortbl ;\red100\green116\blue139;\red241\green245\blue249;\red203\green213\blue225;\red15\green23\blue42;\red255\green255\blue255;\red248\green250\blue252;}\viewkind1\uc1\pard\sa120 ', 0
    rtf_tbl_hdr_green   db '{\rtf1\ansi\ansicpg1251\deff0{\fonttbl{\f0\fnil\fcharset0 Calibri;}{\f1\fnil\fcharset0 Cambria Math;}}{\colortbl ;\red6\green95\blue70;\red240\green253\blue244;\red167\green243\blue208;\red6\green78\blue59;\red255\green255\blue255;\red248\green250\blue252;}\viewkind1\uc1\pard\sa120 ', 0
    rtf_tbl_hdr_slate   db '{\rtf1\ansi\ansicpg1251\deff0{\fonttbl{\f0\fnil\fcharset0 Calibri;}{\f1\fnil\fcharset0 Cambria Math;}}{\colortbl ;\red30\green41\blue59;\red226\green232\blue240;\red100\green116\blue139;\red15\green23\blue42;\red255\green255\blue255;\red248\green250\blue252;}\viewkind1\uc1\pard\sa120 ', 0

    rtf_bdr_vis         db '\clbrdrt\brdrs\brdrw15\brdrcf1\clbrdrl\brdrs\brdrw15\brdrcf1\clbrdrb\brdrs\brdrw15\brdrcf1\clbrdrr\brdrs\brdrw15\brdrcf1', 0
    rtf_bdr_none        db '\clbrdrt\brdrnone\clbrdrl\brdrnone\clbrdrb\brdrnone\clbrdrr\brdrnone', 0
    rtf_bdr_grid        db '\clbrdrt\brdrdot\brdrw10\brdrcf3\clbrdrl\brdrdot\brdrw10\brdrcf3\clbrdrb\brdrdot\brdrw10\brdrcf3\clbrdrr\brdrdot\brdrw10\brdrcf3', 0
    rtf_bdr_horiz       db '\clbrdrt\brdrs\brdrw15\brdrcf1\clbrdrl\brdrnone\clbrdrb\brdrs\brdrw15\brdrcf1\clbrdrr\brdrnone', 0
    rtf_bdr_top_bottom  db '\clbrdrt\brdrs\brdrw15\brdrcf1\clbrdrl\brdrnone\clbrdrb\brdrs\brdrw15\brdrcf1\clbrdrr\brdrnone', 0
    rtf_bdr_double      db '\clbrdrt\brdrdb\brdrw15\brdrcf1\clbrdrl\brdrdb\brdrw15\brdrcf1\clbrdrb\brdrdb\brdrw15\brdrcf1\clbrdrr\brdrdb\brdrw15\brdrcf1', 0
    rtf_bdr_dotted      db '\clbrdrt\brdrdot\brdrw15\brdrcf1\clbrdrl\brdrdot\brdrw15\brdrcf1\clbrdrb\brdrdot\brdrw15\brdrcf1\clbrdrr\brdrdot\brdrw15\brdrcf1', 0
    rtf_bdr_dashed      db '\clbrdrt\brdrdash\brdrw15\brdrcf1\clbrdrl\brdrdash\brdrw15\brdrcf1\clbrdrb\brdrdash\brdrw15\brdrcf1\clbrdrr\brdrdash\brdrw15\brdrcf1', 0
    rtf_bdr_thick       db '\clbrdrt\brdrth\brdrw30\brdrcf1\clbrdrl\brdrth\brdrw30\brdrcf1\clbrdrb\brdrth\brdrw30\brdrcf1\clbrdrr\brdrth\brdrw30\brdrcf1', 0
    rtf_bdr_wavy        db '\clbrdrt\brdrwavy\brdrw15\brdrcf1\clbrdrl\brdrwavy\brdrw15\brdrcf1\clbrdrb\brdrwavy\brdrw15\brdrcf1\clbrdrr\brdrwavy\brdrw15\brdrcf1', 0

    rtf_pat_hdr         db '\clcbpat2', 0
    rtf_pat_white       db '\clcbpat5', 0
    rtf_pat_tint        db '\clcbpat6', 0

    rtf_row_start       db '\trowd\trgaph108\trleft0\trkeep ', 0
    rtf_cell_def_merged db '%s\clcbpat2\cellx9600 ', 0
    rtf_cell_merged_hdr db '\pard\intbl\qc\b\cf1 SUMMARY REPORT OVERVIEW TABLE\cell\row ', 0
    rtf_cell_def_fmt    db '%s%s\cellx%d ', 0
    rtf_cell_def_vmgf   db '\clvmgf%s\clcbpat2\cellx%d ', 0
    rtf_cell_def_vmrg   db '\clvmrg%s\clcbpat2\cellx%d ', 0
    rtf_cell_vmgf_txt   db '\pard\intbl\qc\b\cf1 Group Category\cell ', 0
    rtf_cell_vmrg_txt   db '\pard\intbl\cell ', 0
    rtf_cell_hdr_txt    db '\pard\intbl\qc\b\cf1 Column %d\cell ', 0
    rtf_cell_body_txt   db '\pard\intbl\ql\cf4 Row %d, Col %d\cell ', 0
    rtf_cell_asym_hdr0  db '\pard\intbl\ql\b\cf1 Item Description\cell ', 0
    rtf_cell_asym_body0 db '\pard\intbl\ql\cf4 Line Item #%d\cell ', 0
    rtf_row_end         db '\row ', 0
    rtf_tbl_end         db '\pard\sa120}', 0

    align 8
    wcexTbl             rb 80

    align 8
    fmt_eq_prev_disp    db 13, 10, '   %s   ', 0

    ; Preset Dropdown Table: [pszTitle, pszLatex, pszUni]
    align 8
    eq_preset_combo_table:
        dq pre_title_quad,   eq_val_quad_lat,   eq_val_quad_uni
        dq pre_title_euler,  eq_val_euler_lat,  eq_val_euler_uni
        dq pre_title_circ,   eq_val_circ_lat,   eq_val_circ_uni
        dq pre_title_pyth,   eq_val_pyth_lat,   eq_val_pyth_uni
        dq pre_title_energy, eq_val_energy_lat, eq_val_energy_uni
        dq pre_title_integ,  eq_val_integ_lat,  eq_val_integ_uni
        dq pre_title_sum,    eq_val_sum_lat,    eq_val_sum_uni
        dq pre_title_binom,  eq_val_binom_lat,  eq_val_binom_uni
        dq pre_title_trig,   eq_val_trig_lat,   eq_val_trig_uni
        dq 0

    ; 16 Math Structure Buttons Table: [pszLabel, pszToken]
    align 8
    eq_struct16_table:
        dq btn_str_01, tok_str_01
        dq btn_str_02, tok_str_02
        dq btn_str_03, tok_str_03
        dq btn_str_04, tok_str_04
        dq btn_str_05, tok_str_05
        dq btn_str_06, tok_str_06
        dq btn_str_07, tok_str_07
        dq btn_str_08, tok_str_08
        dq btn_str_09, tok_str_09
        dq btn_str_10, tok_str_10
        dq btn_str_11, tok_str_11
        dq btn_str_12, tok_str_12
        dq btn_str_13, tok_str_13
        dq btn_str_14, tok_str_14
        dq btn_str_15, tok_str_15
        dq btn_str_16, tok_str_16
        dq 0

    ; 5 Symbol Categories Tables: each entry is [pszDisplayUtf8, pszLatexToken]
    align 8
    eq_sym_cat0:
        dq u_pm, t_pm, u_times, t_times, u_div, t_div, u_cdot, t_cdot
        dq u_mp, t_mp, u_le, t_le, u_ge, t_ge, u_ne, t_ne
        dq u_approx, t_approx, u_equiv, t_equiv, u_inf, t_inf, u_propto, t_propto
        dq 0

    align 8
    eq_sym_cat1:
        dq u_alpha, t_alpha, u_beta, t_beta, u_gamma, t_gamma, u_delta, t_delta
        dq u_eps, t_eps, u_theta, t_theta, u_lambda, t_lambda, u_mu, t_mu
        dq u_pi, t_pi, u_rho, t_rho, u_sigma, t_sigma, u_tau, t_tau
        dq u_phi, t_phi, u_psi, t_psi, u_omega, t_omega
        dq 0

    align 8
    eq_sym_cat2:
        dq u_Gamma, t_Gamma, u_Delta, t_Delta, u_Theta, t_Theta, u_Lambda, t_Lambda
        dq u_Xi, t_Xi, u_Pi, t_Pi, u_Sigma, t_Sigma, u_Phi, t_Phi
        dq u_Psi, t_Psi, u_Omega, t_Omega
        dq 0

    align 8
    eq_sym_cat3:
        dq u_int, t_int, u_iint, t_iint, u_oint, t_oint, u_sum, t_sum
        dq u_prod, t_prod, u_part, t_part, u_nabla, t_nabla, u_sqrt, t_sqrt
        dq 0

    align 8
    eq_sym_cat4:
        dq u_to, t_to, u_larr, t_larr, u_lrarr, t_lrarr, u_Rarr, t_Rarr
        dq u_LRarr, t_LRarr, u_in, t_in, u_notin, t_notin, u_subset, t_subset
        dq u_cup, t_cup, u_cap, t_cap, u_forall, t_forall, u_exists, t_exists
        dq u_empty, t_empty
        dq 0

    align 8
    eq_sym_cat_ptrs:
        dq eq_sym_cat0, eq_sym_cat1, eq_sym_cat2, eq_sym_cat3, eq_sym_cat4

    ; LaTeX Command Name (without backslash) -> UTF-8 Symbol Lookup Table
    lc_leftrightarrow db 'leftrightarrow', 0
    lc_Leftrightarrow db 'Leftrightarrow', 0
    lc_rightarrow     db 'rightarrow', 0
    lc_Rightarrow     db 'Rightarrow', 0
    lc_leftarrow      db 'leftarrow', 0
    lc_emptyset       db 'emptyset', 0
    lc_epsilon        db 'epsilon', 0
    lc_partial        db 'partial', 0
    lc_approx         db 'approx', 0
    lc_lambda         db 'lambda', 0
    lc_Lambda         db 'Lambda', 0
    lc_propto         db 'propto', 0
    lc_forall         db 'forall', 0
    lc_exists         db 'exists', 0
    lc_subset         db 'subset', 0
    lc_notin          db 'notin', 0
    lc_times          db 'times', 0
    lc_alpha          db 'alpha', 0
    lc_gamma          db 'gamma', 0
    lc_Gamma          db 'Gamma', 0
    lc_delta          db 'delta', 0
    lc_Delta          db 'Delta', 0
    lc_theta          db 'theta', 0
    lc_Theta          db 'Theta', 0
    lc_sigma          db 'sigma', 0
    lc_Sigma          db 'Sigma', 0
    lc_omega          db 'omega', 0
    lc_Omega          db 'Omega', 0
    lc_equiv          db 'equiv', 0
    lc_infty          db 'infty', 0
    lc_nabla          db 'nabla', 0
    lc_beta           db 'beta', 0
    lc_cdot           db 'cdot', 0
    lc_iint           db 'iint', 0
    lc_oint           db 'oint', 0
    lc_prod           db 'prod', 0
    lc_div            db 'div', 0
    lc_int            db 'int', 0
    lc_sum            db 'sum', 0
    lc_rho            db 'rho', 0
    lc_tau            db 'tau', 0
    lc_phi            db 'phi', 0
    lc_Phi            db 'Phi', 0
    lc_psi            db 'psi', 0
    lc_Psi            db 'Psi', 0
    lc_cup            db 'cup', 0
    lc_cap            db 'cap', 0
    lc_sin            db 'sin', 0
    u_sin             db 'sin', 0
    lc_cos            db 'cos', 0
    u_cos             db 'cos', 0
    lc_lim            db 'lim', 0
    u_lim             db 'lim', 0
    lc_pm             db 'pm', 0
    lc_mp             db 'mp', 0
    lc_le             db 'le', 0
    lc_ge             db 'ge', 0
    lc_ne             db 'ne', 0
    lc_pi             db 'pi', 0
    lc_Pi             db 'Pi', 0
    lc_mu             db 'mu', 0
    lc_Xi             db 'Xi', 0
    lc_to             db 'to', 0
    lc_in             db 'in', 0

    align 8
    latex_cmd_map:
        dq lc_leftrightarrow, u_lrarr
        dq lc_Leftrightarrow, u_LRarr
        dq lc_rightarrow,     u_to
        dq lc_Rightarrow,     u_Rarr
        dq lc_leftarrow,      u_larr
        dq lc_emptyset,       u_empty
        dq lc_epsilon,        u_eps
        dq lc_partial,        u_part
        dq lc_approx,         u_approx
        dq lc_lambda,         u_lambda
        dq lc_Lambda,         u_Lambda
        dq lc_propto,         u_propto
        dq lc_forall,         u_forall
        dq lc_exists,         u_exists
        dq lc_subset,         u_subset
        dq lc_notin,          u_notin
        dq lc_times,          u_times
        dq lc_alpha,          u_alpha
        dq lc_gamma,          u_gamma
        dq lc_Gamma,          u_Gamma
        dq lc_delta,          u_delta
        dq lc_Delta,          u_Delta
        dq lc_theta,          u_theta
        dq lc_Theta,          u_Theta
        dq lc_sigma,          u_sigma
        dq lc_Sigma,          u_Sigma
        dq lc_omega,          u_omega
        dq lc_Omega,          u_Omega
        dq lc_equiv,          u_equiv
        dq lc_infty,          u_inf
        dq lc_nabla,          u_nabla
        dq lc_beta,           u_beta
        dq lc_cdot,           u_cdot
        dq lc_iint,           u_iint
        dq lc_oint,           u_oint
        dq lc_prod,           u_prod
        dq lc_div,            u_div
        dq lc_int,            u_int
        dq lc_sum,            u_sum
        dq lc_rho,            u_rho
        dq lc_tau,            u_tau
        dq lc_phi,            u_phi
        dq lc_Phi,            u_Phi
        dq lc_psi,            u_psi
        dq lc_Psi,            u_Psi
        dq lc_cup,            u_cup
        dq lc_cap,            u_cap
        dq lc_sin,            u_sin
        dq lc_cos,            u_cos
        dq lc_lim,            u_lim
        dq lc_pm,             u_pm
        dq lc_mp,             u_mp
        dq lc_le,             u_le
        dq lc_ge,             u_ge
        dq lc_ne,             u_ne
        dq lc_pi,             u_pi
        dq lc_Pi,             u_Pi
        dq lc_mu,             u_mu
        dq lc_Xi,             u_Xi
        dq lc_to,             u_to
        dq lc_in,             u_in
        dq 0

    ; Menu Icon Bitmap Structs
    rcMenu16            dd 0, 0, 16, 16
    menuItemInfo        rb 80

    align 8
    menu_icon_table:
        ; File Menu
        dq hSubMenuFile
        dd ID_MENU_NEW, ICO_NEW
        dq hSubMenuFile
        dd ID_MENU_OPEN, ICO_OPEN
        dq hSubMenuFile
        dd ID_MENU_OPEN_DEMO, ICO_OPEN_DEMO
        dq hSubMenuFile
        dd ID_MENU_SAVE, ICO_SAVE
        dq hSubMenuFile
        dd ID_MENU_SAVEAS, ICO_SAVEAS
        dq hSubMenuFile
        dd ID_MENU_EXPORT_PDF, ICO_SAVEAS
        dq hSubMenuFile
        dd ID_MENU_PRINT, ICO_PRINT
        dq hSubMenuFile
        dd ID_MENU_EXIT, ICO_EXIT

        ; Edit Menu
        dq hSubMenuEdit
        dd ID_MENU_UNDO, ICO_UNDO
        dq hSubMenuEdit
        dd ID_MENU_REDO, ICO_REDO
        dq hSubMenuEdit
        dd ID_MENU_CUT, ICO_CUT
        dq hSubMenuEdit
        dd ID_MENU_COPY, ICO_COPY
        dq hSubMenuEdit
        dd ID_MENU_PASTE, ICO_PASTE
        dq hSubMenuEdit
        dd ID_MENU_CLEAR, ICO_CLEAR_FMT
        dq hSubMenuEdit
        dd ID_MENU_SELECT_ALL, ICO_SELECT_ALL
        dq hSubMenuEdit
        dd ID_MENU_FIND, ICO_FIND

        ; View Menu
        dq hSubMenuView
        dd ID_MENU_VIEW_RULER, ICO_RULER
        dq hSubMenuView
        dd ID_MENU_ZOOM_IN, ICO_ZOOM_IN
        dq hSubMenuView
        dd ID_MENU_ZOOM_OUT, ICO_ZOOM_OUT
        dq hSubMenuView
        dd ID_MENU_ZOOM_100, ICO_ZOOM_100

        ; Insert Menu
        dq hSubMenuInsert
        dd ID_MENU_INS_BREAK, ICO_PAGE_BREAK
        dq hSubMenuInsert
        dd ID_MENU_INS_TABLE, ICO_TABLE
        dq hSubMenuInsert
        dd ID_MENU_INS_DATE, ICO_DATE
        dq hSubMenuInsert
        dd ID_MENU_INS_SYMBOL, ICO_SYMBOL
        dq hSubMenuInsert
        dd ID_MENU_INS_TOC, ICO_TOC
        dq hSubMenuInsert
        dd ID_MENU_INS_COMMENT, ICO_COMMENT
        dq hSubMenuInsert
        dd ID_MENU_INS_EQUATION, ICO_EQUATION
        dq hSubMenuInsert
        dd ID_MENU_INS_FORMULA, ICO_FORMULA

        ; Format Menu
        dq hSubMenuFormat
        dd ID_MENU_FMT_BOLD, ICO_BOLD
        dq hSubMenuFormat
        dd ID_MENU_FMT_ITALIC, ICO_ITALIC
        dq hSubMenuFormat
        dd ID_MENU_FMT_UNDER, ICO_UNDER
        dq hSubMenuFormat
        dd ID_MENU_FMT_STRIKE, ICO_STRIKE
        dq hSubMenuFormat
        dd ID_MENU_FMT_INC, ICO_FINC
        dq hSubMenuFormat
        dd ID_MENU_FMT_DEC, ICO_FDEC
        dq hSubMenuFormat
        dd ID_MENU_ALIGN_L, ICO_ALIGN_L
        dq hSubMenuFormat
        dd ID_MENU_ALIGN_C, ICO_ALIGN_C
        dq hSubMenuFormat
        dd ID_MENU_ALIGN_R, ICO_ALIGN_R
        dq hSubMenuFormat
        dd ID_MENU_ALIGN_J, ICO_ALIGN_J
        dq hSubMenuFormat
        dd ID_MENU_BULLETS, ICO_BULLETS
        dq hSubMenuFormat
        dd ID_MENU_FONT_COLOR, ICO_FONT_COLOR
        dq hSubMenuFormat
        dd ID_MENU_HIGHLIGHT, ICO_HIGHLIGHT

        ; Tools Menu
        dq hSubMenuTools
        dd ID_MENU_WORD_COUNT, ICO_WORD_COUNT
        dq hSubMenuTools
        dd ID_MENU_ASM_BENCH, ICO_BENCHMARK
        dq hSubMenuTools
        dd ID_MENU_SHORTCUTS, ICO_SHORTCUTS
        dq hSubMenuTools
        dd ID_MENU_ASM_INFO, ICO_ASM_INFO

        ; Help Menu
        dq hSubMenuHelp
        dd ID_MENU_SHORTCUTS, ICO_SHORTCUTS
        dq hSubMenuHelp
        dd ID_MENU_ASM_INFO, ICO_ASM_INFO
        dq hSubMenuHelp
        dd ID_MENU_OPEN_DEMO, ICO_OPEN_DEMO
        dq hSubMenuHelp
        dd ID_MENU_ABOUT, ICO_ABOUT

        ; Context Menu
        dq hContextMenu
        dd ID_MENU_UNDO, ICO_UNDO
        dq hContextMenu
        dd ID_MENU_CUT, ICO_CUT
        dq hContextMenu
        dd ID_MENU_COPY, ICO_COPY
        dq hContextMenu
        dd ID_MENU_PASTE, ICO_PASTE
        dq hContextMenu
        dd ID_MENU_FMT_BOLD, ICO_BOLD
        dq hContextMenu
        dd ID_MENU_FMT_ITALIC, ICO_ITALIC
        dq hContextMenu
        dd ID_MENU_FMT_UNDER, ICO_UNDER
        dq hContextMenu
        dd ID_BTN_STYLE_H1, ICO_H1
        dq hContextMenu
        dd ID_BTN_STYLE_NORM, ICO_NORM
        dq hContextMenu
        dd ID_MENU_BULLETS, ICO_BULLETS
        dq hContextMenu
        dd ID_MENU_INS_TABLE, ICO_TABLE
        dq hContextMenu
        dd ID_MENU_WORD_COUNT, ICO_WORD_COUNT
        dq hContextMenu
        dd ID_MENU_FIND, ICO_FIND

        ; Table Styles & Borders SubMenu
        dq hSubMenuTable
        dd ID_MENU_TBL_DIALOG, ICO_TABLE
        dq hSubMenuTable
        dd ID_MENU_TBL_STANDARD, ICO_TABLE
        dq hSubMenuTable
        dd ID_MENU_TBL_NO_BORDERS, ICO_TABLE
        dq hSubMenuTable
        dd ID_MENU_TBL_MERGED_HDR, ICO_TABLE
        dq hSubMenuTable
        dd ID_MENU_TBL_ASYM_FORM, ICO_TABLE
        dq hSubMenuTable
        dd ID_MENU_TBL_HORIZONTAL, ICO_TABLE
        dq hSubMenuTable
        dd ID_MENU_TBL_OUTLINE, ICO_TABLE

        ; Equation & LaTeX Formulas SubMenu
        dq hSubMenuEquation
        dd ID_MENU_EDIT_EQUATION, ICO_EQUATION
        dq hSubMenuEquation
        dd ID_MENU_EQ_DIALOG, ICO_EQUATION
        dq hSubMenuEquation
        dd ID_MENU_EQ_QUADRATIC, ICO_EQUATION
        dq hSubMenuEquation
        dd ID_MENU_EQ_EULER, ICO_EQUATION
        dq hSubMenuEquation
        dd ID_MENU_EQ_CIRCLE, ICO_EQUATION
        dq hSubMenuEquation
        dd ID_MENU_EQ_PYTHAGORAS, ICO_EQUATION
        dq hSubMenuEquation
        dd ID_MENU_EQ_ENERGY, ICO_EQUATION
        dq hSubMenuEquation
        dd ID_MENU_EQ_INTEGRAL, ICO_EQUATION
        dq hSubMenuEquation
        dd ID_MENU_EQ_SUM, ICO_EQUATION
        dq hSubMenuEquation
        dd ID_MENU_EQ_FRACTION, ICO_EQUATION
        dq hSubMenuEquation
        dd ID_MENU_EQ_RADICAL, ICO_EQUATION

        ; Layout Orientation & Margins SubMenus
        dq hSubMenuOrient
        dd ID_MENU_ORIENT_PORTRAIT, ICO_NEW
        dq hSubMenuOrient
        dd ID_MENU_ORIENT_LANDSCAPE, ICO_NEW
        dq hSubMenuMargins
        dd ID_MENU_MRG_NORMAL, ICO_RULER
        dq hSubMenuMargins
        dd ID_MENU_MRG_NARROW, ICO_RULER
        dq hSubMenuMargins
        dd ID_MENU_MRG_WIDE, ICO_RULER

        dq 0
        dd 0, 0

    ; =============================================================================
    ; Word 365 Image Properties & Text Wrapping Dialog State & Variables
    ; =============================================================================
    align 8
    szPicPath           rb 512
    wszPicPath          rw 512
    szPicBaseName       rb 128
    szPicDimStr         rb 128
    szPicInfoFile       rb 256
    szPicInfoDims       rb 256
    szPicWrapSnippet    rb 1024
    szImgDimBuf         rb 32
    szImgCaptionBuf     rb 256

    picOrigW            dd 0
    picOrigH            dd 0
    picCurW             dd 0
    picCurH             dd 0
    img_cur_wrapping    dd 0
    img_cur_align       dd 0
    img_dialog_result   dd 0
    imgClassRegistered  dd 0

    align 8
    gdiplusToken        dq 0
    gdiplusStartupInput dd 1, 0, 0, 0, 0, 0
    pGdiplusBitmap      dq 0
    pGdiplusThumb       dq 0
    hGdiplusBmp         dq 0

    hWndImgDlg          dq 0
    hImgStaticFile      dq 0
    hImgStaticDims      dq 0
    hImgCbWrap          dq 0
    hImgCbAlign         dq 0
    hImgEditW           dq 0
    hImgEditH           dq 0
    hImgChkAspect       dq 0
    hImgEditCaption     dq 0
    hImgBtnOk           dq 0
    hImgBtnCancel       dq 0

    align 8
    wcexImg             rb 80

    szImgDlgClass       db 'DocxViewerPro_ImageDlg', 0
    szImgDlgTitle       db 'Формат рисунка и обтекание текстом — Word 365', 0

    szImgGrpInfo        db 'Сведения об изображении', 0
    fmt_img_info_file   db 'Файл:  %s', 0
    fmt_img_info_dims   db 'Исходный размер:  %d x %d px', 0
    szImgGrpWrap        db 'Стиль обтекания текстом', 0
    szImgWrap0          db 'В тексте (In Line with Text)', 0
    szImgWrap1          db 'Вокруг рамки (Square Text Wrapping)', 0
    szImgWrap2          db 'По контуру (Tight Wrapping)', 0
    szImgWrap3          db 'Сверху и снизу (Top and Bottom)', 0
    szImgWrap4          db 'За текстом (Behind Text)', 0
    szImgWrap5          db 'Перед текстом (In Front of Text)', 0

    szImgGrpAlign       db 'Выравнивание на странице', 0
    szImgAlign0         db 'По центру (Center)', 0
    szImgAlign1         db 'По левому краю (Left)', 0
    szImgAlign2         db 'По правому краю (Right)', 0

    szImgGrpSize        db 'Размеры в документе (px)', 0
    szImgLblW           db 'Ширина:', 0
    szImgLblH           db 'Высота:', 0
    szImgLblPx1         db 'px', 0
    szImgLblPx2         db 'px', 0
    szImgChkAspectText  db 'Сохранять пропорции', 0

    szImgGrpCaption     db 'Подпись к рисунку (Caption)', 0
    fmt_img_def_caption db 'Рис. 1 — %s', 0

    szImgBtnOkText      db 'Вставить рисунок', 0
    szImgBtnCancelText  db 'Отмена', 0

    szImgErrLoadTitle   db 'Ошибка загрузки рисунка — Word 365', 0
    szImgErrLoadText    db 'Не удалось загрузить выбранный графический файл. Проверьте формат файла (.png, .jpg, .jpeg, .bmp, .gif, .webp).', 0

    szImgNewLine        db 13, 10, 0
    fmt_img_wrap_tag    db 13, 10, '[ ОБТЕКАНИЕ ТЕКСТОМ: %s | РИСУНОК: %s (%d x %d px) ]', 13, 10, 0

