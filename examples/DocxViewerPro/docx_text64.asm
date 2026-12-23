; =============================================================================
; Word Viewer Pro - x64 text acceleration DLL (FASM)
; Exports: docx_xml_to_text, text_stats, fnv1a64
; =============================================================================

format PE64 GUI 5.0 DLL
entry DllEntryPoint

include 'win64a.inc'

section '.text' code readable executable

DllEntryPoint:
    mov eax, 1
    ret

docx_xml_to_text:
    jmp DocxXmlToText
text_stats:
    jmp TextStats
fnv1a64:
    jmp Fnv1a64

include 'docx_parse.inc'

section '.edata' export data readable

export 'docx_text64.dll',\
       docx_xml_to_text, 'docx_xml_to_text',\
       fnv1a64, 'fnv1a64',\
       text_stats, 'text_stats'

section '.reloc' fixups data readable discardable
    if $ = $$
        dd 0, 8
    end if
