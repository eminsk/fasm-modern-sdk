; ============================================================================
; Word Viewer Pro — File I/O (.docx, .rtf, .txt, .md) & Status Bar Engine
; ============================================================================

; =============================================================================
; LoadDemoDocument
; Populates the editor with the built-in Executive Architecture & Report demo.
; =============================================================================
LoadDemoDocument:
    push rbp
    mov rbp, rsp
    sub rsp, 30h

    mov byte [szFileName], 0

    lea rcx, [demo_doc_text]
    call EditorLoadRtf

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

    mov rcx, [hWnd]
    lea rdx, [wnd_title_demo]
    call [SetWindowTextA]

    call UpdateDocumentStats
    call UpdateVScrollPos

    lea rcx, [msg_demo_loaded]
    call ShowInfoStatus

    leave
    ret


; =============================================================================
; DoFileNew
; Clears the document editor and resets title to Document1.
; =============================================================================
DoFileNew:
    push rbp
    mov rbp, rsp
    sub rsp, 30h

    mov byte [szFileName], 0
    mov byte [szTemp], 0

    mov rcx, [hEditor]
    lea rdx, [szTemp]
    call [SetWindowTextA]

    mov rcx, [hWnd]
    lea rdx, [wnd_title]
    call [SetWindowTextA]

    call EditorClearFormatting
    call UpdateDocumentStats
    call UpdateVScrollPos

    lea rcx, [sb_ready_txt]
    call ShowInfoStatus

    leave
    ret


; =============================================================================
; DoFileOpen
; Opens a standard Win32 GetOpenFileNameA dialog and loads the selected file.
; =============================================================================
DoFileOpen:
    push rbp
    mov rbp, rsp
    sub rsp, 40h
    mov [rbp-08h], rsi
    mov [rbp-10h], rdi

    lea rdi, [ofn]
    xor eax, eax
    mov ecx, 152
    rep stosb

    mov byte [szOpenFileBuf], 0

    mov dword [ofn], 152                ; lStructSize (OPENFILENAMEA = 152 on x64)
    mov rax, [hWnd]
    mov qword [ofn+8], rax              ; hwndOwner
    lea rax, [doc_filter]
    mov qword [ofn+24], rax             ; lpstrFilter
    mov dword [ofn+44], 1               ; nFilterIndex
    lea rax, [szOpenFileBuf]
    mov qword [ofn+48], rax             ; lpstrFile
    mov dword [ofn+56], 510             ; nMaxFile
    lea rax, [ofn_title_open]
    mov qword [ofn+88], rax             ; lpstrTitle (offset 88 on x64)
    mov dword [ofn+96], 00081804h       ; Flags (offset 96 on x64): OFN_EXPLORER | OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_HIDEREADONLY
    lea rax, [def_ext_doc]
    mov qword [ofn+104], rax            ; lpstrDefExt (offset 104 on x64)

    lea rcx, [ofn]
    call [GetOpenFileNameA]
    test eax, eax
    jz .open_cancelled

    ; Copy selected file path into szFileName
    lea rsi, [szOpenFileBuf]
    lea rdi, [szFileName]
.copy_open_fn:
    lodsb
    stosb
    test al, al
    jnz .copy_open_fn

    call DoFileOpenDirect

.open_cancelled:
    mov rsi, [rbp-08h]
    mov rdi, [rbp-10h]
    leave
    ret


; =============================================================================
; DoFileOpenDirect
; Loads the file currently stored in [szFileName].
; Automatically detects ZIP/DOCX files ('PK' header) and extracts
; word/document.xml directly in RAM using pure FASM Modern SDK routines
; (zlib_fast.inc + zip_ooxml.inc + xml_fast.inc) with zero python.exe,
; zero tar.exe, and zero temp files!
; =============================================================================
DoFileOpenDirect:
    push rbp
    mov rbp, rsp
    sub rsp, 0B0h
    mov [rbp-08h], rbx
    mov [rbp-10h], rsi
    mov [rbp-18h], rdi
    mov [rbp-20h], r12
    mov [rbp-28h], r13
    mov [rbp-30h], r14
    mov [rbp-38h], r15

    ; Open input file via Win32 KERNEL32.CreateFileA to inspect header
    lea rcx, [szFileName]
    mov edx, 80000000h      ; GENERIC_READ
    mov r8d, 1              ; FILE_SHARE_READ
    xor r9d, r9d
    mov qword [rsp+20h], 3  ; OPEN_EXISTING
    mov qword [rsp+28h], 80h
    mov qword [rsp+30h], 0
    call [CreateFileA]
    cmp rax, -1
    je .open_done
    test rax, rax
    jz .open_done
    mov r12, rax            ; r12 = HANDLE

    ; Read first 4 bytes to check for 'PK' ZIP/DOCX or '%PDF' signature
    mov dword [rbp-40h], 0
    mov dword [rbp-44h], 0
    mov rcx, r12
    lea rdx, [rbp-40h]
    mov r8d, 4
    lea r9, [rbp-44h]
    mov qword [rsp+20h], 0
    call [ReadFile]

    mov rcx, r12
    call [CloseHandle]

    ; Check if ZIP/DOCX magic 'PK' (0x50, 0x4B)
    mov eax, [rbp-40h]
    cmp ax, 4B50h           ; 'PK'
    je .open_as_docx

    ; Check if PDF magic '%PDF' (0x25, 0x50, 0x44, 0x46)
    cmp eax, 46445025h      ; '%PDF'
    je .open_as_pdf

    ; Check if file extension is .pdf (case-insensitive)
    lea rcx, [szFileName]
    call [strlen]
    cmp rax, 4
    jl .load_direct
    lea rcx, [szFileName + rax - 4]
    lea rdx, [ext_pdf_str]
    call [lstrcmpiA]
    test eax, eax
    jz .open_as_pdf

.load_direct:
    ; Not a ZIP or PDF archive -> Load file directly
    lea rcx, [szFileName]
    call LoadRawFileIntoEditor
    jmp .update_wnd_title

.open_as_docx:
    ; Pure in-memory DOCX extraction via fasm-modern-sdk:
    ;   CreateFileA -> ReadFile -> FasmZipFindEntry -> FasmZipExtractEntry -> FasmDocxXmlToText
    lea rcx, [szFileName]
    mov edx, 80000000h      ; GENERIC_READ
    mov r8d, 1              ; FILE_SHARE_READ
    xor r9d, r9d
    mov qword [rsp+20h], 3  ; OPEN_EXISTING
    mov qword [rsp+28h], 80h
    mov qword [rsp+30h], 0
    call [CreateFileA]
    cmp rax, -1
    je .open_done
    test rax, rax
    jz .open_done
    mov rbx, rax            ; rbx = HANDLE

    mov rcx, rbx
    xor edx, edx
    call [GetFileSize]
    cmp eax, -1
    je .docx_close_fail
    test eax, eax
    jz .docx_close_fail
    mov r12d, eax           ; r12 = zip file size (uint32)
    cmp r12, 64 * 1024 * 1024
    ja .docx_close_fail

    mov ecx, GMEM_ZEROINIT
    lea rdx, [r12 + 16]
    call [GlobalAlloc]
    test rax, rax
    jz .docx_close_fail
    mov r13, rax            ; r13 = zipBuf

    mov dword [rbp-44h], 0
    mov rcx, rbx
    mov rdx, r13
    mov r8d, r12d
    lea r9, [rbp-44h]
    mov qword [rsp+20h], 0
    call [ReadFile]
    mov r12d, [rbp-44h]

    mov rcx, rbx
    call [CloseHandle]

    test r12, r12
    jz .docx_free_zip_fail

    ; Locate word/document.xml inside ZIP to obtain uncompressed size
    ; FasmZipFindEntry(pZip, zipLen, pName, nameLen, pDataOut, pCompOut, pUncompOut, pMethodOut)
    mov qword [rbp-48h], 0  ; pData
    mov qword [rbp-50h], 0  ; compSize
    mov qword [rbp-58h], 0  ; uncompSize
    mov qword [rbp-60h], 0  ; method
    lea rax, [rbp-48h]
    mov [rsp+20h], rax
    lea rax, [rbp-50h]
    mov [rsp+28h], rax
    lea rax, [rbp-58h]
    mov [rsp+30h], rax
    lea rax, [rbp-60h]
    mov [rsp+38h], rax
    mov rcx, r13
    mov rdx, r12
    lea r8, [szDocxXmlEntry]
    mov r9d, 17             ; strlen("word/document.xml")
    call FasmZipFindEntry
    test eax, eax
    jnz .docx_free_zip_fail

    mov rbx, [rbp-58h]      ; rbx = uncompSize
    cmp rbx, 64 * 1024 * 1024
    ja .docx_free_zip_fail
    add rbx, 64             ; safety margin

    mov ecx, GMEM_ZEROINIT
    mov rdx, rbx
    call [GlobalAlloc]
    test rax, rax
    jz .docx_free_zip_fail
    mov r14, rax            ; r14 = xmlBuf

    ; Extract word/document.xml into r14
    ; FasmZipExtractEntry(pZip, zipLen, pName, nameLen, pDst, dstCap, pOutLen)
    mov qword [rbp-68h], 0  ; outLen
    mov [rsp+20h], r14
    mov [rsp+28h], rbx
    lea rax, [rbp-68h]
    mov [rsp+30h], rax
    mov rcx, r13
    mov rdx, r12
    lea r8, [szDocxXmlEntry]
    mov r9d, 17
    call FasmZipExtractEntry
    test eax, eax
    jnz .docx_free_xml_fail

    ; Free zipBuf early
    mov rcx, r13
    call [GlobalFree]
    xor r13d, r13d

    mov r12, [rbp-68h]      ; r12 = actual xmlLen
    mov ecx, GMEM_ZEROINIT
    lea rdx, [r12 + 64]
    call [GlobalAlloc]
    test rax, rax
    jz .docx_free_xml_fail
    mov r15, rax            ; r15 = txtBuf

    ; Convert OOXML to UTF-8 text via SDK FasmDocxXmlToText
    mov rcx, r14
    mov rdx, r12
    mov r8, r15
    lea r9, [r12 + 48]
    call FasmDocxXmlToText

    mov rcx, r15
    call EditorSetTextUtf8

    mov rcx, r15
    call [GlobalFree]
    mov rcx, r14
    call [GlobalFree]
    jmp .update_wnd_title

.docx_close_fail:
    mov rcx, rbx
    call [CloseHandle]
    lea rcx, [msg_docx_err]
    call ShowInfoStatus
    jmp .open_done

.docx_free_xml_fail:
    mov rcx, r14
    call [GlobalFree]
.docx_free_zip_fail:
    test r13, r13
    jz @f
    mov rcx, r13
    call [GlobalFree]
@@:
    lea rcx, [msg_docx_err]
    call ShowInfoStatus
    jmp .open_done

.open_as_pdf:
    ; Build temp path for converted RTF
    mov ecx, 500
    lea rdx, [szTemp]
    call [GetTempPathA]

    lea rcx, [szTempRtfPath]
    lea rdx, [fmt_docx_temp_rtf]
    lea r8, [szTemp]
    call [sprintf]

    ; Convert PDF to rich Word RTF via Python docx_viewer engine
    sub rsp, 40h
    lea rcx, [szCmdBuf]
    lea rdx, [fmt_docx_rtf_cmd]
    lea r8, [szFileName]
    lea r9, [szTempRtfPath]
    mov [rsp+20h], r8
    mov [rsp+28h], r9
    call [sprintf]
    add rsp, 40h

    lea rcx, [szCmdBuf]
    call [system]

    ; Check if RTF file was created and is valid (> 50 bytes)
    lea rcx, [szTempRtfPath]
    lea rdx, [mode_rb]
    call [fopen]
    test rax, rax
    jz .pdf_fallback_raw
    mov r12, rax

    mov rcx, r12
    xor edx, edx
    mov r8d, 2              ; SEEK_END
    call [fseek]

    mov rcx, r12
    call [ftell]
    mov r13, rax

    mov rcx, r12
    call [fclose]

    cmp r13, 50
    jl .pdf_fallback_raw

    ; RTF successfully generated! Load rich formatted document into editor
    lea rcx, [szTempRtfPath]
    call LoadRawFileIntoEditor

    lea rcx, [szTempRtfPath]
    call [remove]
    jmp .update_wnd_title

.pdf_fallback_raw:
    lea rcx, [szFileName]
    call LoadRawFileIntoEditor

.update_wnd_title:
    ; Update window title with opened file path
    lea rcx, [szCmdBuf]
    lea rdx, [fmt_title_opened]
    lea r8, [szFileName]
    call [sprintf]

    mov rcx, [hWnd]
    lea rdx, [szCmdBuf]
    call [SetWindowTextA]

    call UpdateDocumentStats
    call UpdateVScrollPos

    lea rcx, [msg_opened_ok]
    call ShowInfoStatus

.open_done:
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
; LoadRawFileIntoEditor
; Reads the file at RCX into memory via pure Win32 KERNEL32 API. If it begins
; with '<' (XML / Word XML), runs SDK FasmDocxXmlToText to extract UTF-8 text.
; Otherwise loads the text directly into hEditor.
; Input: RCX = file path string
; =============================================================================
LoadRawFileIntoEditor:
    push rbp
    mov rbp, rsp
    sub rsp, 70h
    mov [rbp-08h], rbx
    mov [rbp-10h], r12
    mov [rbp-18h], r13
    mov [rbp-20h], r14
    mov [rbp-28h], r15

    mov edx, 80000000h      ; GENERIC_READ
    mov r8d, 1              ; FILE_SHARE_READ
    xor r9d, r9d
    mov qword [rsp+20h], 3  ; OPEN_EXISTING
    mov qword [rsp+28h], 80h
    mov qword [rsp+30h], 0
    call [CreateFileA]
    cmp rax, -1
    je .lrf_done
    test rax, rax
    jz .lrf_done
    mov r12, rax            ; r12 = HANDLE

    ; Get file size
    mov rcx, r12
    xor edx, edx
    call [GetFileSize]
    cmp eax, -1
    je .lrf_close_only
    test eax, eax
    jz .lrf_close_only
    mov r13d, eax           ; r13 = file size

    ; Allocate buffer for raw file content (r13 + 16 bytes)
    mov ecx, GMEM_ZEROINIT
    mov rdx, r13
    add rdx, 16
    call [GlobalAlloc]
    test rax, rax
    jz .lrf_close_only
    mov r14, rax            ; r14 = raw buffer

    ; Read file into r14
    mov dword [rbp-30h], 0
    mov rcx, r12
    mov rdx, r14
    mov r8d, r13d
    lea r9, [rbp-30h]
    mov qword [rsp+20h], 0
    call [ReadFile]
    mov r13d, [rbp-30h]     ; actual bytes read
    mov byte [r14 + r13], 0

    mov rcx, r12
    call [CloseHandle]

    ; Skip UTF-8 BOM (EF BB BF) if present when inspecting header
    mov rbx, r14
    cmp byte [rbx], 0EFh
    jne .check_rtf_hdr
    cmp byte [rbx+1], 0BBh
    jne .check_rtf_hdr
    cmp byte [rbx+2], 0BFh
    jne .check_rtf_hdr
    add rbx, 3

.check_rtf_hdr:
    ; Check if content starts with "{\rtf" (Rich Text Format)
    cmp byte [rbx], '{'
    jne .check_xml
    cmp byte [rbx+1], '\'
    jne .check_xml
    cmp byte [rbx+2], 'r'
    jne .check_xml
    cmp byte [rbx+3], 't'
    jne .check_xml
    cmp byte [rbx+4], 'f'
    jne .check_xml

    mov rcx, rbx
    call EditorLoadRtf
    jmp .free_raw

.check_xml:
    ; Check if content starts with '<' (XML / document.xml)
    movzx eax, byte [rbx]
    cmp al, '<'
    jne .set_raw_text

    ; Allocate output buffer for DocxXmlToText (r13 + 64 bytes)
    mov ecx, GMEM_ZEROINIT
    mov rdx, r13
    add rdx, 64
    call [GlobalAlloc]
    test rax, rax
    jz .set_raw_text
    mov r15, rax            ; r15 = parsed text buffer

    ; Call native SDK FasmDocxXmlToText(xml_ptr=r14, xml_len=r13, out_ptr=r15, out_cap=r13+32)
    mov rcx, r14
    mov rdx, r13
    mov r8, r15
    mov r9, r13
    add r9, 32
    call FasmDocxXmlToText

    ; Load UTF-8 parsed text into RichEdit
    mov rcx, r15
    call EditorSetTextUtf8

    mov rcx, r15
    call [GlobalFree]
    jmp .free_raw

.set_raw_text:
    mov rcx, r14
    call EditorSetTextUtf8

.free_raw:
    mov rcx, r14
    call [GlobalFree]
    jmp .lrf_done

.lrf_close_only:
    mov rcx, r12
    call [CloseHandle]

.lrf_done:
    mov rbx, [rbp-08h]
    mov r12, [rbp-10h]
    mov r13, [rbp-18h]
    mov r14, [rbp-20h]
    mov r15, [rbp-28h]
    leave
    ret


; =============================================================================
; DoFileSave & DoFileSaveAs
; Saves the current document to disk (.rtf via EM_STREAMOUT or .txt/.md in UTF-8).
; =============================================================================
DoFileSave:
    push rbp
    mov rbp, rsp
    sub rsp, 30h

    cmp byte [szFileName], 0
    je .need_save_as

    ; If the currently opened file is a .docx archive, prompt Save As (.rtf / .txt / .md)
    lea rcx, [szFileName]
    call [strlen]
    cmp rax, 5
    jl .do_direct_save
    lea rcx, [szFileName + rax - 5]
    cmp byte [rcx], '.'
    jne .do_direct_save
    movzx edx, byte [rcx+1]
    or dl, 20h
    cmp dl, 'd'
    jne .do_direct_save
    movzx edx, byte [rcx+2]
    or dl, 20h
    cmp dl, 'o'
    jne .do_direct_save
    movzx edx, byte [rcx+3]
    or dl, 20h
    cmp dl, 'c'
    jne .do_direct_save
    jmp .need_save_as

.do_direct_save:
    call SaveEditorToFile
    leave
    ret

.need_save_as:
    call DoFileSaveAs
    leave
    ret


DoFileSaveAs:
    push rbp
    mov rbp, rsp
    sub rsp, 40h
    mov [rbp-08h], rsi
    mov [rbp-10h], rdi

    lea rdi, [ofn]
    xor eax, eax
    mov ecx, 152
    rep stosb

    ; Initialize szOpenFileBuf with default save name or current filename
    lea rsi, [def_save_name]
    cmp byte [szFileName], 0
    je .init_save_fn
    lea rsi, [szFileName]
.init_save_fn:
    lea rdi, [szOpenFileBuf]
.cp_init_save:
    lodsb
    stosb
    test al, al
    jnz .cp_init_save

    mov dword [ofn], 152
    mov rax, [hWnd]
    mov qword [ofn+8], rax
    lea rax, [save_filter]
    mov qword [ofn+24], rax
    mov dword [ofn+44], 1
    lea rax, [szOpenFileBuf]
    mov qword [ofn+48], rax
    mov dword [ofn+56], 510
    lea rax, [ofn_title_save]
    mov qword [ofn+88], rax             ; lpstrTitle (offset 88 on x64)
    mov dword [ofn+96], 00080806h       ; Flags (offset 96 on x64): OFN_EXPLORER | OFN_OVERWRITEPROMPT | OFN_HIDEREADONLY
    lea rax, [def_ext_doc]
    mov qword [ofn+104], rax            ; lpstrDefExt (offset 104 on x64)

    lea rcx, [ofn]
    call [GetSaveFileNameA]
    test eax, eax
    jz .save_cancelled

    ; Copy chosen path into szFileName
    lea rsi, [szOpenFileBuf]
    lea rdi, [szFileName]
.cp_chosen_save:
    lodsb
    stosb
    test al, al
    jnz .cp_chosen_save

    call SaveEditorToFile

.save_cancelled:
    mov rsi, [rbp-08h]
    mov rdi, [rbp-10h]
    leave
    ret


; =============================================================================
; DoExportPdf
; Opens Win32 GetSaveFileNameA dialog for PDF and exports current document.
; =============================================================================
DoExportPdf:
    push rbp
    mov rbp, rsp
    sub rsp, 40h
    mov [rbp-08h], rsi
    mov [rbp-10h], rdi

    lea rdi, [ofn]
    xor eax, eax
    mov ecx, 152
    rep stosb

    ; Set default PDF name or derive from szFileName
    lea rsi, [def_save_pdf]
    cmp byte [szFileName], 0
    je .init_pdf_fn
    lea rsi, [szFileName]
.init_pdf_fn:
    lea rdi, [szOpenFileBuf]
.cp_init_pdf:
    lodsb
    stosb
    test al, al
    jnz .cp_init_pdf

    ; Ensure szOpenFileBuf ends with .pdf
    lea rcx, [szOpenFileBuf]
    call [strlen]
    cmp rax, 4
    jl .append_pdf_ext
    lea rcx, [szOpenFileBuf + rax - 4]
    lea rdx, [ext_pdf_str]
    call [lstrcmpiA]
    test eax, eax
    jz .pdf_ext_ready
    ; Remove existing 4-character extension like .rtf or .txt if dot present
    cmp byte [szOpenFileBuf + rax - 4], '.'
    jne .append_pdf_ext
    mov byte [szOpenFileBuf + rax - 4], 0
.append_pdf_ext:
    lea rcx, [szOpenFileBuf]
    call [strlen]
    lea rdi, [szOpenFileBuf + rax]
    mov dword [rdi], 6664702Eh      ; '.pdf'
    mov byte [rdi+4], 0
.pdf_ext_ready:

    mov dword [ofn], 152
    mov rax, [hWnd]
    mov qword [ofn+8], rax
    lea rax, [save_pdf_filter]
    mov qword [ofn+24], rax
    mov dword [ofn+44], 1
    lea rax, [szOpenFileBuf]
    mov qword [ofn+48], rax
    mov dword [ofn+56], 510
    lea rax, [ofn_title_export_pdf]
    mov qword [ofn+88], rax
    mov dword [ofn+96], 00080806h       ; OFN_EXPLORER | OFN_OVERWRITEPROMPT | OFN_HIDEREADONLY
    lea rax, [def_ext_pdf]
    mov qword [ofn+104], rax

    lea rcx, [ofn]
    call [GetSaveFileNameA]
    test eax, eax
    jz .pdf_cancelled

    ; Copy chosen path into szFileName
    lea rsi, [szOpenFileBuf]
    lea rdi, [szFileName]
.cp_chosen_pdf:
    lodsb
    stosb
    test al, al
    jnz .cp_chosen_pdf

    call SaveEditorToFile

.pdf_cancelled:
    mov rsi, [rbp-08h]
    mov rdi, [rbp-10h]
    leave
    ret


SaveEditorToFile:
    push rbp
    mov rbp, rsp
    sub rsp, 60h
    mov [rbp-08h], rbx
    mov [rbp-10h], r12
    mov [rbp-18h], r13
    mov [rbp-20h], r14
    mov [rbp-28h], r15

    ; Check if target filename ends with ".pdf" (case-insensitive)
    lea rcx, [szFileName]
    call [strlen]
    cmp rax, 4
    jl .check_rtf
    lea rcx, [szFileName + rax - 4]
    lea rdx, [ext_pdf_str]
    call [lstrcmpiA]
    test eax, eax
    jz .save_as_pdf

.check_rtf:
    ; Check if target filename ends with ".rtf" (case-insensitive)
    lea rcx, [szFileName]
    call [strlen]
    cmp rax, 4
    jl .save_as_utf8
    lea rcx, [szFileName + rax - 4]
    lea rdx, [ext_rtf_str]
    call [lstrcmpiA]
    test eax, eax
    jnz .save_as_utf8

    ; --- Save as Rich Text Format (.rtf) via EM_STREAMOUT ---
    lea rcx, [szFileName]
    lea rdx, [mode_wb]
    call [fopen]
    test rax, rax
    jz .save_done
    mov r12, rax            ; r12 = FILE*

    mov [rtfEditStream], r12
    mov dword [rtfEditStream+8], 0
    lea rax, [RtfStreamOutCallback]
    mov [rtfEditStream+12], rax

    mov rcx, [hEditor]
    mov edx, EM_STREAMOUT
    mov r8d, SF_RTF
    lea r9, [rtfEditStream]
    call [SendMessageA]

    mov rcx, r12
    call [fclose]
    jmp .save_update_ui

.save_as_utf8:
    ; --- Save as UTF-8 Plain Text / Markdown (.txt / .md) ---
    mov rcx, [hEditor]
    mov edx, WM_GETTEXTLENGTH
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageW]
    mov r13d, eax           ; r13d = wide char count

    mov ecx, GMEM_ZEROINIT
    mov edx, r13d
    add edx, 16
    shl edx, 1
    call [GlobalAlloc]
    test rax, rax
    jz .save_done
    mov r14, rax            ; r14 = wide char buffer

    mov rcx, [hEditor]
    mov edx, WM_GETTEXT
    mov r8d, r13d
    add r8d, 4
    mov r9, r14
    call [SendMessageW]

    ; Allocate UTF-8 output buffer: r13d * 4 + 32
    mov ecx, GMEM_ZEROINIT
    mov edx, r13d
    shl edx, 2
    add edx, 32
    mov ebx, edx            ; ebx = UTF-8 buffer capacity
    call [GlobalAlloc]
    test rax, rax
    jz .free_wide_only
    mov r15, rax            ; r15 = UTF-8 buffer

    mov ecx, 65001          ; CP_UTF8
    xor edx, edx
    mov r8, r14
    mov r9d, -1
    mov [rsp+20h], r15
    mov [rsp+28h], ebx
    mov qword [rsp+30h], 0
    mov qword [rsp+38h], 0
    call [WideCharToMultiByte]
    cmp eax, 1
    jl .close_utf8_bufs
    dec eax                 ; exclude null terminator
    mov r13d, eax           ; r13d = UTF-8 byte count

    lea rcx, [szFileName]
    lea rdx, [mode_wb]
    call [fopen]
    test rax, rax
    jz .close_utf8_bufs
    mov r12, rax

    mov rcx, r15
    mov edx, 1
    movsxd r8, r13d
    mov r9, r12
    call [fwrite]

    mov rcx, r12
    call [fclose]

.close_utf8_bufs:
    mov rcx, r15
    call [GlobalFree]

.free_wide_only:
    mov rcx, r14
    call [GlobalFree]

.save_as_pdf:
    ; --- Save as PDF Document via RTF stream + docx_viewer --pdf ---
    mov ecx, 500
    lea rdx, [szTemp]
    call [GetTempPathA]

    lea rcx, [szTempRtfPath]
    lea rdx, [fmt_docx_temp_save_rtf]
    lea r8, [szTemp]
    call [sprintf]

    lea rcx, [szTempRtfPath]
    lea rdx, [mode_wb]
    call [fopen]
    test rax, rax
    jz .save_done
    mov r12, rax

    mov [rtfEditStream], r12
    mov dword [rtfEditStream+8], 0
    lea rax, [RtfStreamOutCallback]
    mov [rtfEditStream+12], rax

    mov rcx, [hEditor]
    mov edx, EM_STREAMOUT
    mov r8d, SF_RTF
    lea r9, [rtfEditStream]
    call [SendMessageA]

    mov rcx, r12
    call [fclose]

    sub rsp, 40h
    lea rcx, [szCmdBuf]
    lea rdx, [fmt_docx_pdf_cmd]
    lea r8, [szTempRtfPath]
    lea r9, [szFileName]
    mov [rsp+20h], r8
    mov [rsp+28h], r9
    call [sprintf]
    add rsp, 40h

    lea rcx, [szCmdBuf]
    call [system]

    lea rcx, [szTempRtfPath]
    call [remove]

    lea rcx, [msg_pdf_exported]
    call ShowInfoStatus

.save_update_title_only:
    lea rcx, [szCmdBuf]
    lea rdx, [fmt_title_opened]
    lea r8, [szFileName]
    call [sprintf]

    mov rcx, [hWnd]
    lea rdx, [szCmdBuf]
    call [SetWindowTextA]
    jmp .save_done

.save_update_ui:
    ; Update window title with saved file path
    lea rcx, [szCmdBuf]
    lea rdx, [fmt_title_opened]
    lea r8, [szFileName]
    call [sprintf]

    mov rcx, [hWnd]
    lea rdx, [szCmdBuf]
    call [SetWindowTextA]

    lea rcx, [msg_saved_ok]
    call ShowInfoStatus

.save_done:
    mov rbx, [rbp-08h]
    mov r12, [rbp-10h]
    mov r13, [rbp-18h]
    mov r14, [rbp-20h]
    mov r15, [rbp-28h]
    leave
    ret


; =============================================================================
; UpdateDocumentStats
; Computes real-time document statistics using the x86-64 assembly routines
; TextStats and Fnv1a64 (from docx_parse.inc) and updates the 5-part StatusBar!
; =============================================================================
UpdateDocumentStats:
    push rbp
    mov rbp, rsp
    sub rsp, 60h
    mov [rbp-08h], rbx
    mov [rbp-10h], r12
    mov [rbp-18h], r13

    mov rcx, [hEditor]
    test rcx, rcx
    jz .uds_done

    call [GetWindowTextLengthA]
    mov r12d, eax

    mov ecx, GMEM_ZEROINIT
    mov edx, r12d
    add edx, 16
    call [GlobalAlloc]
    test rax, rax
    jz .uds_done
    mov r13, rax            ; r13 = text buffer

    mov rcx, [hEditor]
    mov rdx, r13
    mov r8d, r12d
    add r8d, 4
    call [GetWindowTextA]

    mov rcx, r13
    call [strlen]
    mov r12, rax            ; actual byte length

    ; 1. Call x64 Assembly TextStats(text_ptr=r13, text_len=r12, out_stats=&stats_out)
    mov rcx, r13
    mov rdx, r12
    lea r8, [stats_out]
    call TextStats

    ; 2. Call x64 Assembly Fnv1a64(data_ptr=r13, data_len=r12)
    mov rcx, r13
    mov rdx, r12
    call Fnv1a64
    mov [doc_hash_val], rax

    ; Free text buffer
    mov rcx, r13
    call [GlobalFree]

    ; Compute Page Estimate: 1 + (words / 250)
    mov rax, [stats_out]      ; out[0] = words
    xor edx, edx
    mov ecx, 250
    div ecx
    inc eax
    mov ebx, eax            ; ebx = total pages

    ; Update StatusBar Part 1: " Page 1 of X  |  Line Y"
    lea rcx, [szStatusBuf]
    lea rdx, [sb_page_fmt]
    mov r8d, 1
    mov r9d, ebx
    mov rax, [stats_out + 16] ; out[2] = paragraphs
    test rax, rax
    jnz @f
    mov eax, 1
@@:
    mov dword [rsp+20h], eax
    call [sprintf]

    mov rcx, [hStatusBar]
    mov edx, SB_SETTEXTA
    mov r8d, 1
    lea r9, [szStatusBuf]
    call [SendMessageA]

    ; Update StatusBar Part 2: " Words: W  |  Chars: C  |  Paragraphs: P"
    lea rcx, [szStatusBuf]
    lea rdx, [sb_stats_fmt]
    mov r8, [stats_out]       ; out[0] = words
    mov r9, [stats_out + 8]   ; out[1] = chars
    mov rax, [stats_out + 16] ; out[2] = paragraphs
    mov qword [rsp+20h], rax
    call [sprintf]

    mov rcx, [hStatusBar]
    mov edx, SB_SETTEXTA
    mov r8d, 2
    lea r9, [szStatusBuf]
    call [SendMessageA]

    ; Update StatusBar Part 3: " FNV-1a64: 0xHHHHHHHHLLLLLLLL"
    mov rax, [doc_hash_val]
    mov r9d, eax            ; low 32 bits
    shr rax, 32
    mov r8d, eax            ; high 32 bits
    lea rcx, [szStatusBuf]
    lea rdx, [sb_hash_fmt]
    call [sprintf]

    mov rcx, [hStatusBar]
    mov edx, SB_SETTEXTA
    mov r8d, 3
    lea r9, [szStatusBuf]
    call [SendMessageA]

    ; Update StatusBar Part 4: Zoom
    call UpdateStatusZoom

    ; Update Desk Vertical ScrollBar position
    call UpdateVScrollPos

.uds_done:
    mov rbx, [rbp-08h]
    mov r12, [rbp-10h]
    mov r13, [rbp-18h]
    leave
    ret


UpdateStatusZoom:
    push rbp
    mov rbp, rsp
    sub rsp, 30h

    lea r9, [sb_orient_port]
    cmp dword [cur_page_width], 1060
    jne .fmt_zoom
    lea r9, [sb_orient_land]
.fmt_zoom:
    lea rcx, [szStatusBuf]
    lea rdx, [sb_zoom_fmt]
    mov r8d, [cur_zoom_pct]
    call [sprintf]

    mov rcx, [hStatusBar]
    test rcx, rcx
    jz .usz_done
    mov edx, SB_SETTEXTA
    mov r8d, 4
    lea r9, [szStatusBuf]
    call [SendMessageA]
.usz_done:
    leave
    ret


ShowInfoStatus:
    push rbp
    mov rbp, rsp
    sub rsp, 20h
    mov r9, rcx
    mov rcx, [hStatusBar]
    test rcx, rcx
    jz .sis_done
    mov edx, SB_SETTEXTA
    xor r8d, r8d            ; Part 0
    call [SendMessageA]
.sis_done:
    leave
    ret


; =============================================================================
; DoInsertPicture
; Prompts the user to select an image file (*.png;*.jpg;*.jpeg;*.bmp;*.gif;*.webp),
; loads the image using Windows GDI+, displays the interactive Word 365
; "Формат рисунка и обтекание текстом" dialog to configure layout, wrapping,
; size and caption, and then pastes the real graphical bitmap natively into
; the document canvas (RichEdit), complete with layout formatting.
; =============================================================================
DoInsertPicture:
    push rbp
    mov rbp, rsp
    sub rsp, 80h
    mov [rbp-08h], rbx
    mov [rbp-10h], rsi
    mov [rbp-18h], rdi

    ; 1. Setup OPENFILENAMEA for image files
    lea rdi, [ofn]
    xor eax, eax
    mov ecx, 152
    rep stosb

    mov byte [szPicPath], 0

    mov dword [ofn], 152                ; lStructSize (OPENFILENAMEA = 152 on x64)
    mov rax, [hWnd]
    mov qword [ofn+8], rax              ; hwndOwner
    lea rax, [ofn_filter_pics]
    mov qword [ofn+24], rax             ; lpstrFilter
    mov dword [ofn+44], 1               ; nFilterIndex
    lea rax, [szPicPath]
    mov qword [ofn+48], rax             ; lpstrFile
    mov dword [ofn+56], 510             ; nMaxFile
    lea rax, [ofn_title_insert_pic]
    mov qword [ofn+88], rax             ; lpstrTitle (offset 88 on x64)
    mov dword [ofn+96], 00081804h       ; Flags: OFN_EXPLORER | OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_HIDEREADONLY
    lea rax, [def_ext_pic]
    mov qword [ofn+104], rax            ; lpstrDefExt (offset 104 on x64)

    lea rcx, [ofn]
    call [GetOpenFileNameA]
    test eax, eax
    jz .ins_pic_done                    ; user cancelled file picker

    ; 2. Convert ANSI szPicPath to UTF-16 wszPicPath
    xor ecx, ecx                        ; CP_ACP = 0
    xor edx, edx                        ; dwFlags = 0
    lea r8, [szPicPath]                 ; lpMultiByteStr
    mov r9d, -1                         ; cbMultiByte = -1 (null-terminated)
    lea rax, [wszPicPath]
    mov [rsp+20h], rax                  ; lpWideCharStr
    mov dword [rsp+28h], 512            ; cchWideChar
    call [MultiByteToWideChar]
    test eax, eax
    jz .ins_pic_error

    ; 3. Startup GDI+
    lea rcx, [gdiplusToken]
    lea rdx, [gdiplusStartupInput]
    xor r8d, r8d
    call [GdiplusStartup]
    test eax, eax
    jnz .ins_pic_error

    ; 4. Load Image from file via GDI+
    lea rcx, [wszPicPath]
    lea rdx, [pGdiplusBitmap]
    call [GdipCreateBitmapFromFile]
    test eax, eax
    jnz .ins_pic_gdi_error

    ; 5. Get Image Dimensions
    mov rcx, [pGdiplusBitmap]
    lea rdx, [picOrigW]
    call [GdipGetImageWidth]

    mov rcx, [pGdiplusBitmap]
    lea rdx, [picOrigH]
    call [GdipGetImageHeight]

    ; Default scaled width & height (max 480 px width for standard page margins)
    mov eax, [picOrigW]
    mov edx, [picOrigH]
    cmp eax, 480
    jle .keep_orig_dims

    ; picCurW = 480, picCurH = picOrigH * 480 / picOrigW
    mov dword [picCurW], 480
    imul rdx, 480
    xor r8d, r8d
    mov ecx, eax
    mov rax, rdx
    xor rdx, rdx
    div rcx
    mov [picCurH], eax
    jmp .dims_ready

.keep_orig_dims:
    mov [picCurW], eax
    mov [picCurH], edx

.dims_ready:
    ; Extract filename basename from szPicPath into szPicBaseName
    lea rsi, [szPicPath]
    mov rbx, rsi
.find_last_slash:
    lodsb
    test al, al
    jz .slash_found
    cmp al, '\'
    je .mark_slash
    cmp al, '/'
    je .mark_slash
    jmp .find_last_slash
.mark_slash:
    mov rbx, rsi
    jmp .find_last_slash
.slash_found:
    ; Copy from rbx into szPicBaseName
    mov rsi, rbx
    lea rdi, [szPicBaseName]
    mov ecx, 120
.copy_base:
    lodsb
    stosb
    test al, al
    jz .base_copied
    dec ecx
    jnz .copy_base
    mov byte [rdi], 0
.base_copied:

    ; Prepare default caption: "Рис. 1 — %s"
    lea rcx, [szImgCaptionBuf]
    lea rdx, [fmt_img_def_caption]
    lea r8, [szPicBaseName]
    call [sprintf]

    ; 6. Show Interactive Image Properties & Text Wrapping Dialog
    call ShowImagePropertiesDialog
    cmp dword [img_dialog_result], 1
    jne .ins_pic_cleanup_image

    ; 7. Create HBITMAP (scaled if dimensions changed)
    mov eax, [picCurW]
    mov edx, [picCurH]
    cmp eax, [picOrigW]
    jne .scale_image
    cmp edx, [picOrigH]
    jne .scale_image

    ; Use original bitmap directly
    mov rcx, [pGdiplusBitmap]
    lea rdx, [hGdiplusBmp]
    mov r8d, 0FFFFFFFFh                 ; White background for alpha
    call [GdipCreateHBITMAPFromBitmap]
    jmp .bitmap_ready

.scale_image:
    ; Create scaled thumbnail
    mov rcx, [pGdiplusBitmap]
    mov edx, [picCurW]
    mov r8d, [picCurH]
    lea r9, [pGdiplusThumb]
    mov qword [rsp+20h], 0
    mov qword [rsp+28h], 0
    call [GdipGetImageThumbnail]
    test eax, eax
    jnz .fallback_unscaled

    mov rcx, [pGdiplusThumb]
    lea rdx, [hGdiplusBmp]
    mov r8d, 0FFFFFFFFh
    call [GdipCreateHBITMAPFromBitmap]

    mov rcx, [pGdiplusThumb]
    call [GdipDisposeImage]
    jmp .bitmap_ready

.fallback_unscaled:
    mov rcx, [pGdiplusBitmap]
    lea rdx, [hGdiplusBmp]
    mov r8d, 0FFFFFFFFh
    call [GdipCreateHBITMAPFromBitmap]

.bitmap_ready:
    ; 8. Put HBITMAP to Windows Clipboard
    mov rcx, [hWnd]
    call [OpenClipboard]
    call [EmptyClipboard]

    mov ecx, 2                          ; CF_BITMAP
    mov rdx, [hGdiplusBmp]
    call [SetClipboardData]

    call [CloseClipboard]

    ; 9. Set Alignment in RichEdit before pasting
    mov eax, [img_cur_align]
    cmp eax, 1
    je .align_left
    cmp eax, 2
    je .align_right
    ; Center default
    mov ecx, PFA_CENTER
    call EditorSetAlignment
    jmp .do_paste

.align_left:
    mov ecx, PFA_LEFT
    call EditorSetAlignment
    jmp .do_paste

.align_right:
    mov ecx, PFA_RIGHT
    call EditorSetAlignment

.do_paste:
    ; 10. Paste bitmap into RichEdit!
    mov rcx, [hEditor]
    mov edx, WM_PASTE
    xor r8d, r8d
    xor r9d, r9d
    call [SendMessageA]

    ; Move caret after pasted image object
    mov rcx, [hEditor]
    mov edx, WM_KEYDOWN
    mov r8d, 27h                       ; VK_RIGHT
    xor r9d, r9d
    call [SendMessageA]

    ; 11. Delete HBITMAP (RichEdit keeps its own copy)
    mov rcx, [hGdiplusBmp]
    call [DeleteObject]

    ; 12. If caption entered, insert newline and caption
    cmp byte [szImgCaptionBuf], 0
    jz .check_wrapping_text

    ; Insert newline + caption + newline
    lea rcx, [szImgNewLine]
    call EditorInsertUnicode
    lea rcx, [szImgCaptionBuf]
    call EditorInsertUnicode
    lea rcx, [szImgNewLine]
    call EditorInsertUnicode

.check_wrapping_text:
    ; If wrapping mode is NOT inline (i.e. > 0), insert layout info block
    mov eax, [img_cur_wrapping]
    test eax, eax
    jz .after_insert_text

    ; Format wrapping notification tag
    lea rcx, [szPicWrapSnippet]
    lea rdx, [fmt_img_wrap_tag]
    lea r10, [szImgWrap0]
    cmp eax, 1
    jne @f
    lea r10, [szImgWrap1]
    jmp .wrap_name_ok
@@: cmp eax, 2
    jne @f
    lea r10, [szImgWrap2]
    jmp .wrap_name_ok
@@: cmp eax, 3
    jne @f
    lea r10, [szImgWrap3]
    jmp .wrap_name_ok
@@: cmp eax, 4
    jne @f
    lea r10, [szImgWrap4]
    jmp .wrap_name_ok
@@: lea r10, [szImgWrap5]
.wrap_name_ok:
    mov r8, r10
    lea r9, [szPicBaseName]
    mov eax, [picCurW]
    mov [rsp+20h], rax
    mov eax, [picCurH]
    mov [rsp+28h], rax
    call [sprintf]

    lea rcx, [szPicWrapSnippet]
    call EditorInsertUnicode

.after_insert_text:
    call UpdateDocumentStats
    call UpdateVScrollPos

.ins_pic_cleanup_image:
    mov rcx, [pGdiplusBitmap]
    test rcx, rcx
    jz .ins_pic_cleanup_gdi
    call [GdipDisposeImage]

.ins_pic_cleanup_gdi:
    mov rcx, [gdiplusToken]
    test rcx, rcx
    jz .ins_pic_done
    call [GdiplusShutdown]
    jmp .ins_pic_done

.ins_pic_gdi_error:
    mov rcx, [gdiplusToken]
    call [GdiplusShutdown]

.ins_pic_error:
    mov rcx, [hWnd]
    lea rdx, [szImgErrLoadText]
    lea r8, [szImgErrLoadTitle]
    mov r9d, 00000010h                  ; MB_ICONSTOP
    call [MessageBoxA]

.ins_pic_done:
    mov rbx, [rbp-08h]
    mov rsi, [rbp-10h]
    mov rdi, [rbp-18h]
    leave
    ret

