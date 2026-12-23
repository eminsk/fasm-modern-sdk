; =============================================================================
; Word Viewer Pro - shared x64 routines (FASM)
;   DocxXmlToText(xml, len, out, cap) -> rax = bytes written (UTF-8)
;   TextStats(utf8, len, out3)        -> out3[0]=words, [1]=chars, [2]=paragraphs
;   Fnv1a64(ptr, len)                 -> rax = hash
; Microsoft x64 ABI, leaf functions (only rbx/rsi/rdi preserved via push/pop).
; =============================================================================

DocxXmlToText:
    push rbx
    push rsi
    push rdi
    mov rsi, rcx
    lea r10, [rcx+rdx]
    mov rdi, r8
    xor eax, eax
    cmp r9, 16
    jb .finish
    lea r11, [r8+r9-8]
    xor ebx, ebx                    ; in <w:t> flag
.loop:
    cmp rsi, r10
    jae .done
    cmp rdi, r11
    jae .done
    mov al, [rsi]
    cmp al, '<'
    je .tag
    test ebx, ebx
    jz .next
    cmp al, '&'
    je .entity
    mov [rdi], al
    inc rdi
.next:
    inc rsi
    jmp .loop

.tag:
    mov rdx, r10
    sub rdx, rsi
    cmp rdx, 8
    jb .skiptag
    mov eax, [rsi]
    cmp eax, '<w:t'
    je .check_t_open
    cmp eax, '<m:t'
    je .check_t_open
    jmp .not_wt
.check_t_open:
    mov cl, [rsi+4]
    cmp cl, '>'
    je .set_text
    cmp cl, ' '
    je .set_text
    cmp dword [rsi+3], 'tab/'
    jne .skiptag
    mov byte [rdi], 9
    inc rdi
    jmp .skiptag
.set_text:
    mov ebx, 1
    jmp .skiptag
.not_wt:
    cmp eax, '</w:'
    je .check_close
    cmp eax, '</m:'
    je .check_close
    jmp .not_close
.check_close:
    mov ecx, [rsi+4]
    cmp cx, 't>'
    je .clear_text
    cmp cx, 'p>'
    je .para
    and ecx, 0FFFFFFh
    cmp ecx, 'tc>'
    je .cell
    cmp ecx, 'tr>'
    je .para
    jmp .skiptag
.not_close:
    cmp eax, '<w:b'
    jne .skiptag
    cmp byte [rsi+4], 'r'
    jne .skiptag
    mov cl, [rsi+5]
    cmp cl, '/'
    je .para
    cmp cl, ' '
    je .para
    jmp .skiptag
.para:
    mov word [rdi], 0A0Dh
    add rdi, 2
    jmp .skiptag
.cell:
    mov byte [rdi], 9
    inc rdi
    jmp .skiptag
.clear_text:
    xor ebx, ebx
.skiptag:
    inc rsi
    cmp rsi, r10
    jae .done
    cmp byte [rsi], '>'
    jne .skiptag
    inc rsi
    jmp .loop

.entity:
    mov rdx, r10
    sub rdx, rsi
    cmp rdx, 6
    jb .raw_amp
    mov eax, [rsi+1]
    cmp eax, 'amp;'
    je .e_amp
    cmp eax, 'quot'
    je .e_quot
    cmp eax, 'apos'
    je .e_apos
    and eax, 0FFFFFFh
    cmp eax, 'lt;'
    je .e_lt
    cmp eax, 'gt;'
    je .e_gt
.raw_amp:
    mov byte [rdi], '&'
    inc rdi
    inc rsi
    jmp .loop
.e_amp:
    mov byte [rdi], '&'
    add rsi, 5
    jmp .e_store
.e_quot:
    mov byte [rdi], '"'
    add rsi, 6
    jmp .e_store
.e_apos:
    mov byte [rdi], 27h
    add rsi, 6
    jmp .e_store
.e_lt:
    mov byte [rdi], '<'
    add rsi, 4
    jmp .e_store
.e_gt:
    mov byte [rdi], '>'
    add rsi, 4
.e_store:
    inc rdi
    jmp .loop

.done:
    mov byte [rdi], 0
    mov rax, rdi
    sub rax, r8
.finish:
    pop rdi
    pop rsi
    pop rbx
    ret

; -----------------------------------------------------------------------------
TextStats:                          ; rcx=ptr, rdx=len, r8=out (3 qwords)
    push rbx
    push rsi
    xor eax, eax                    ; words
    xor r9d, r9d                    ; chars
    xor r10d, r10d                  ; paragraphs
    xor r11d, r11d                  ; in_word
    xor ebx, ebx                    ; line_has_text
    test rcx, rcx
    jz .store
    mov rsi, rcx
.l:
    test rdx, rdx
    jz .eol
    movzx ecx, byte [rsi]
    inc rsi
    dec rdx
    cmp cl, 10
    je .nl
    cmp cl, 13
    je .nl
    mov ecx, ecx
    and cl, 0C0h
    cmp cl, 80h
    je .l                           ; UTF-8 continuation byte
    movzx ecx, byte [rsi-1]
    inc r9
    cmp cl, ' '
    jbe .ws
    mov ebx, 1
    test r11d, r11d
    jnz .l
    mov r11d, 1
    inc rax
    jmp .l
.ws:
    xor r11d, r11d
    jmp .l
.nl:
    xor r11d, r11d
    add r10, rbx
    xor ebx, ebx
    jmp .l
.eol:
    add r10, rbx
.store:
    mov [r8], rax
    mov [r8+8], r9
    mov [r8+16], r10
    pop rsi
    pop rbx
    ret

; -----------------------------------------------------------------------------
Fnv1a64:                            ; rcx=ptr, rdx=len
    mov rax, 0CBF29CE484222325h
    mov r8, 100000001B3h
    test rcx, rcx
    jz .r
.h:
    test rdx, rdx
    jz .r
    movzx r9d, byte [rcx]
    xor rax, r9
    imul rax, r8
    inc rcx
    dec rdx
    jmp .h
.r:
    ret
