; ==============================================================================
; FASM Modern SDK - Zero-Allocation Depth-Aware JSON Parser Engine (x86-64)
; File: include/json_fast.inc
; Zero-CRT, zero-DLL, zero-heap, reentrant Microsoft x64 ABI routines.
;
; Exports:
;   JsonSkipValue(pVal) -> rax (ptr right after value, or 0 on error)
;   JsonFindItemEnd(pObj) -> rax (ptr right after matching '}', or 0 on error)
;   JsonArrayFirst(pArray) -> rax (ptr to first element, or 0 if empty/error)
;   JsonArrayNext(pElem) -> rax (ptr to next element, or 0 if end/error)
;   JsonFindKey(pObj, pKey) -> rax (ptr to value at top level of object, or 0)
;   JsonCopyStrVal(pQuote, pOutBuf, maxLen) -> rax (UTF-8 bytes written)
;   JsonGetStr(pJson, pKey, pOutBuf, maxLen) -> rax (UTF-8 bytes written)
;   JsonGetInt(pJson, pKey, defaultVal) -> rax (64-bit signed integer)
;   JsonGetBool(pJson, pKey, defaultVal) -> rax (1=true, 0=false, or defaultVal)
; ==============================================================================

; Skip JSON string starting at RSI ('"'). Advances RSI past closing '"'.
; Returns EAX = 1 if OK, 0 if unterminated.
proc _JsonSkipStrRaw uses rsi
        mov     rsi, rcx
        test    rsi, rsi
        jz      .jss_err
        cmp     byte [rsi], '"'
        jne     .jss_err
        inc     rsi
.jss_loop:
        mov     al, [rsi]
        test    al, al
        jz      .jss_err
        cmp     al, '\'
        jne     .jss_chk_end
        inc     rsi
        cmp     byte [rsi], 0
        je      .jss_err
        inc     rsi
        jmp     .jss_loop
.jss_chk_end:
        cmp     al, '"'
        je      .jss_ok
        inc     rsi
        jmp     .jss_loop
.jss_ok:
        lea     rax, [rsi + 1]
        ret
.jss_err:
        xor     eax, eax
        ret
endp

; Returns pointer one byte past matching '}' or ']'.
; RCX = pStart (pointing at '{' or '[').
proc _JsonSkipBalanced uses rsi
        mov     rsi, rcx
        test    rsi, rsi
        jz      .jsb_err
        mov     al, [rsi]
        cmp     al, '{'
        je      .jsb_go
        cmp     al, '['
        jne     .jsb_err
.jsb_go:
        inc     rsi
        mov     r8d, 1                  ; depth = 1
        xor     r9d, r9d                ; inStr = 0
.jsb_loop:
        mov     al, [rsi]
        test    al, al
        jz      .jsb_err
        test    r9d, r9d
        jnz     .jsb_instr
        cmp     al, '"'
        jne     .jsb_chk_open
        mov     r9d, 1
        inc     rsi
        jmp     .jsb_loop
.jsb_chk_open:
        cmp     al, '{'
        je      .jsb_inc
        cmp     al, '['
        je      .jsb_inc
        cmp     al, '}'
        je      .jsb_dec
        cmp     al, ']'
        je      .jsb_dec
        inc     rsi
        jmp     .jsb_loop
.jsb_inc:
        inc     r8d
        inc     rsi
        jmp     .jsb_loop
.jsb_dec:
        inc     rsi
        dec     r8d
        jz      .jsb_done
        jmp     .jsb_loop
.jsb_instr:
        cmp     al, '\'
        jne     .jsb_str_end
        inc     rsi
        cmp     byte [rsi], 0
        je      .jsb_err
        inc     rsi
        jmp     .jsb_loop
.jsb_str_end:
        cmp     al, '"'
        jne     .jsb_str_next
        xor     r9d, r9d
.jsb_str_next:
        inc     rsi
        jmp     .jsb_loop
.jsb_done:
        mov     rax, rsi
        ret
.jsb_err:
        xor     eax, eax
        ret
endp

; Skip any single JSON value starting at RCX (after optional whitespace).
proc JsonSkipValue uses rsi
        mov     rsi, rcx
        test    rsi, rsi
        jz      .jsv_err
.jsv_ws:
        mov     al, [rsi]
        cmp     al, ' '
        je      .jsv_adv
        cmp     al, 9
        je      .jsv_adv
        cmp     al, 13
        je      .jsv_adv
        cmp     al, 10
        je      .jsv_adv
        jmp     .jsv_dispatch
.jsv_adv:
        inc     rsi
        jmp     .jsv_ws
.jsv_dispatch:
        test    al, al
        jz      .jsv_err
        cmp     al, '"'
        jne     .jsv_chk_obj
        mov     rcx, rsi
        call    _JsonSkipStrRaw
        ret
.jsv_chk_obj:
        cmp     al, '{'
        je      .jsv_bal
        cmp     al, '['
        je      .jsv_bal
        ; Primitive (number / true / false / null)
.jsv_prim:
        mov     al, [rsi]
        test    al, al
        jz      .jsv_done
        cmp     al, ','
        je      .jsv_done
        cmp     al, '}'
        je      .jsv_done
        cmp     al, ']'
        je      .jsv_done
        cmp     al, ' '
        je      .jsv_done
        cmp     al, 9
        je      .jsv_done
        cmp     al, 13
        je      .jsv_done
        cmp     al, 10
        je      .jsv_done
        inc     rsi
        jmp     .jsv_prim
.jsv_done:
        mov     rax, rsi
        ret
.jsv_bal:
        mov     rcx, rsi
        call    _JsonSkipBalanced
        ret
.jsv_err:
        xor     eax, eax
        ret
endp

; Find pointer one byte past matching '}' for object starting at RCX.
proc JsonFindItemEnd uses rsi
        mov     rsi, rcx
        test    rsi, rsi
        jz      .jfie_err
.jfie_ws:
        mov     al, [rsi]
        cmp     al, ' '
        je      .jfie_adv
        cmp     al, 9
        je      .jfie_adv
        cmp     al, 13
        je      .jfie_adv
        cmp     al, 10
        je      .jfie_adv
        jmp     .jfie_go
.jfie_adv:
        inc     rsi
        jmp     .jfie_ws
.jfie_go:
        cmp     al, '{'
        jne     .jfie_err
        mov     rcx, rsi
        call    _JsonSkipBalanced
        ret
.jfie_err:
        xor     eax, eax
        ret
endp

; Given pointer to JSON array '[' in RCX, returns pointer to first element, or 0 if empty/invalid.
proc JsonArrayFirst uses rsi
        mov     rsi, rcx
        test    rsi, rsi
        jz      .jaf_err
.jaf_ws1:
        mov     al, [rsi]
        cmp     al, ' '
        je      .jaf_a1
        cmp     al, 9
        je      .jaf_a1
        cmp     al, 13
        je      .jaf_a1
        cmp     al, 10
        je      .jaf_a1
        jmp     .jaf_brk
.jaf_a1:
        inc     rsi
        jmp     .jaf_ws1
.jaf_brk:
        cmp     al, '['
        jne     .jaf_err
        inc     rsi
.jaf_ws2:
        mov     al, [rsi]
        cmp     al, ' '
        je      .jaf_a2
        cmp     al, 9
        je      .jaf_a2
        cmp     al, 13
        je      .jaf_a2
        cmp     al, 10
        je      .jaf_a2
        jmp     .jaf_chk
.jaf_a2:
        inc     rsi
        jmp     .jaf_ws2
.jaf_chk:
        test    al, al
        jz      .jaf_err
        cmp     al, ']'
        je      .jaf_err
        mov     rax, rsi
        ret
.jaf_err:
        xor     eax, eax
        ret
endp

; Given pointer to current element in RCX, returns pointer to next element in enclosing array, or 0.
proc JsonArrayNext uses rsi
        test    rcx, rcx
        jz      .jan_err
        call    JsonSkipValue
        test    rax, rax
        jz      .jan_err
        mov     rsi, rax
.jan_ws1:
        mov     al, [rsi]
        cmp     al, ' '
        je      .jan_a1
        cmp     al, 9
        je      .jan_a1
        cmp     al, 13
        je      .jan_a1
        cmp     al, 10
        je      .jan_a1
        jmp     .jan_comma
.jan_a1:
        inc     rsi
        jmp     .jan_ws1
.jan_comma:
        cmp     al, ','
        jne     .jan_err
        inc     rsi
.jan_ws2:
        mov     al, [rsi]
        cmp     al, ' '
        je      .jan_a2
        cmp     al, 9
        je      .jan_a2
        cmp     al, 13
        je      .jan_a2
        cmp     al, 10
        je      .jan_a2
        jmp     .jan_ret
.jan_a2:
        inc     rsi
        jmp     .jan_ws2
.jan_ret:
        test    al, al
        jz      .jan_err
        cmp     al, ']'
        je      .jan_err
        mov     rax, rsi
        ret
.jan_err:
        xor     eax, eax
        ret
endp

; Depth-aware & string-escape-aware key lookup on the current JSON object.
; RCX = pObj (starts with '{' or is a flat '"k":v,...' fragment), RDX = pKey.
; Returns RAX = pointer to value byte (whitespace skipped), or 0 if not found.
proc JsonFindKey uses rbx rsi rdi r12 r13, pObj, pKey
        mov     rsi, rcx
        mov     rbx, rdx
        test    rsi, rsi
        jz      .jfk_none
        test    rbx, rbx
        jz      .jfk_none

        ; Compute key length in r13
        mov     rdi, rbx
        xor     eax, eax
        mov     rcx, -1
        repne   scasb
        not     rcx
        dec     rcx
        mov     r13, rcx
        test    r13, r13
        jz      .jfk_none

        ; Skip leading whitespace; step past opening '{' if present
.jfk_lead:
        mov     al, [rsi]
        cmp     al, ' '
        je      .jfk_lws
        cmp     al, 9
        je      .jfk_lws
        cmp     al, 13
        je      .jfk_lws
        cmp     al, 10
        je      .jfk_lws
        jmp     .jfk_open
.jfk_lws:
        inc     rsi
        jmp     .jfk_lead
.jfk_open:
        cmp     al, '{'
        jne     .jfk_pair
        inc     rsi

.jfk_pair:
        ; Skip whitespace and commas before key
.jfk_ws1:
        mov     al, [rsi]
        cmp     al, ' '
        je      .jfk_a1
        cmp     al, 9
        je      .jfk_a1
        cmp     al, 13
        je      .jfk_a1
        cmp     al, 10
        je      .jfk_a1
        cmp     al, ','
        je      .jfk_a1
        jmp     .jfk_chk_key
.jfk_a1:
        inc     rsi
        jmp     .jfk_ws1
.jfk_chk_key:
        test    al, al
        jz      .jfk_none
        cmp     al, '}'
        je      .jfk_none
        cmp     al, '"'
        jne     .jfk_none

        ; Save start of key quote in r12
        mov     r12, rsi
        inc     rsi
        mov     rdi, rbx
        mov     rcx, r13
.jfk_cmp:
        mov     al, [rsi]
        cmp     al, [rdi]
        jne     .jfk_mismatch
        inc     rsi
        inc     rdi
        dec     rcx
        jnz     .jfk_cmp
        cmp     byte [rsi], '"'
        jne     .jfk_mismatch
        ; Key matched! Advance past closing quote and require ':'
        inc     rsi
        mov     r12d, 1                 ; matched = 1
        jmp     .jfk_colon

.jfk_mismatch:
        ; Skip full key string properly (respecting escapes)
        mov     rcx, r12
        call    _JsonSkipStrRaw
        test    rax, rax
        jz      .jfk_none
        mov     rsi, rax
        xor     r12d, r12d              ; matched = 0

.jfk_colon:
        mov     al, [rsi]
        cmp     al, ' '
        je      .jfk_cws
        cmp     al, 9
        je      .jfk_cws
        cmp     al, 13
        je      .jfk_cws
        cmp     al, 10
        je      .jfk_cws
        jmp     .jfk_cchk
.jfk_cws:
        inc     rsi
        jmp     .jfk_colon
.jfk_cchk:
        cmp     al, ':'
        jne     .jfk_none
        inc     rsi

        ; Skip whitespace before value
.jfk_vws:
        mov     al, [rsi]
        cmp     al, ' '
        je      .jfk_va
        cmp     al, 9
        je      .jfk_va
        cmp     al, 13
        je      .jfk_va
        cmp     al, 10
        je      .jfk_va
        jmp     .jfk_vchk
.jfk_va:
        inc     rsi
        jmp     .jfk_vws
.jfk_vchk:
        test    r12d, r12d
        jnz     .jfk_found
        ; Skip this non-matching value completely (handles strings, nested {}, [])
        mov     rcx, rsi
        call    JsonSkipValue
        test    rax, rax
        jz      .jfk_none
        mov     rsi, rax
        jmp     .jfk_pair

.jfk_found:
        mov     rax, rsi
        ret
.jfk_none:
        xor     eax, eax
        ret
endp

; Parse 4 hex digits at [rsi] into eax. Returns r8d = 1 if valid, 0 otherwise.
proc _JsonParseHex4
        xor     eax, eax
        xor     r8d, r8d
        xor     edx, edx
.jph_loop:
        movzx   r9d, byte [rcx + rdx]
        cmp     r9b, '0'
        jb      .jph_bad
        cmp     r9b, '9'
        jbe     .jph_dig
        or      r9b, 20h
        cmp     r9b, 'a'
        jb      .jph_bad
        cmp     r9b, 'f'
        ja      .jph_bad
        sub     r9b, 'a' - 10
        jmp     .jph_add
.jph_dig:
        sub     r9b, '0'
.jph_add:
        shl     eax, 4
        or      eax, r9d
        inc     edx
        cmp     edx, 4
        jb      .jph_loop
        mov     r8d, 1
        ret
.jph_bad:
        xor     r8d, r8d
        ret
endp

; Decode JSON string literal starting at pQuote ('"') into pOutBuf (UTF-8, maxLen includes NUL).
; Decodes \", \\, \/, \n, \r, \t, \b, \f, and \uXXXX (including UTF-16 surrogate pairs).
; Returns RAX = bytes written (excluding NUL).
proc JsonCopyStrVal uses rbx rsi rdi r12 r13, pQuote, pOutBuf, maxLen
        mov     rsi, rcx
        mov     rdi, rdx
        mov     r12, r8

        test    rdi, rdi
        jz      .jcs_zero
        test    r12, r12
        jz      .jcs_zero
        dec     r12                     ; reserve NUL byte
        test    rsi, rsi
        jz      .jcs_empty
        cmp     byte [rsi], '"'
        jne     .jcs_empty
        inc     rsi
        xor     rbx, rbx                ; outLen

.jcs_loop:
        mov     al, [rsi]
        test    al, al
        jz      .jcs_done
        cmp     al, '"'
        je      .jcs_done
        cmp     al, '\'
        jne     .jcs_emit1

        inc     rsi
        mov     al, [rsi]
        test    al, al
        jz      .jcs_done
        cmp     al, 'u'
        je      .jcs_unicode
        cmp     al, '"'
        je      .jcs_emit1
        cmp     al, '\'
        je      .jcs_emit1
        cmp     al, '/'
        je      .jcs_emit1
        cmp     al, 'n'
        jne     @f
        mov     al, 10
        jmp     .jcs_emit1
@@:
        cmp     al, 'r'
        jne     @f
        mov     al, 13
        jmp     .jcs_emit1
@@:
        cmp     al, 't'
        jne     @f
        mov     al, 9
        jmp     .jcs_emit1
@@:
        cmp     al, 'b'
        jne     @f
        mov     al, 8
        jmp     .jcs_emit1
@@:
        cmp     al, 'f'
        jne     .jcs_emit1
        mov     al, 12

.jcs_emit1:
        cmp     rbx, r12
        jae     .jcs_done
        mov     [rdi + rbx], al
        inc     rbx
        inc     rsi
        jmp     .jcs_loop

.jcs_unicode:
        ; rsi points at 'u'; need 4 hex digits at [rsi + 1..4]
        lea     rcx, [rsi + 1]
        call    _JsonParseHex4
        test    r8d, r8d
        jnz     .jcs_u_ok
        mov     al, 'u'
        jmp     .jcs_emit1              ; invalid \u -> emit literal 'u'
.jcs_u_ok:
        mov     r13d, eax               ; code unit 1
        add     rsi, 5                  ; advance past uXXXX

        ; Check UTF-16 high surrogate (0xD800..0xDBFF)
        cmp     r13d, 0D800h
        jb      .jcs_chk_low_alone
        cmp     r13d, 0DBFFh
        ja      .jcs_chk_low_alone
        cmp     byte [rsi], '\'
        jne     .jcs_repl
        cmp     byte [rsi + 1], 'u'
        jne     .jcs_repl
        lea     rcx, [rsi + 2]
        call    _JsonParseHex4
        test    r8d, r8d
        jz      .jcs_repl
        cmp     eax, 0DC00h
        jb      .jcs_repl
        cmp     eax, 0DFFFh
        ja      .jcs_repl
        ; Valid surrogate pair!
        sub     r13d, 0D800h
        shl     r13d, 10
        sub     eax, 0DC00h
        or      r13d, eax
        add     r13d, 10000h
        add     rsi, 6
        jmp     .jcs_encode_cp

.jcs_chk_low_alone:
        cmp     r13d, 0DC00h
        jb      .jcs_encode_cp
        cmp     r13d, 0DFFFh
        ja      .jcs_encode_cp
.jcs_repl:
        mov     r13d, 0FFFDh

.jcs_encode_cp:
        cmp     r13d, 7Fh
        ja      .jcs_u2
        cmp     rbx, r12
        jae     .jcs_done
        mov     [rdi + rbx], r13b
        inc     rbx
        jmp     .jcs_loop
.jcs_u2:
        cmp     r13d, 7FFh
        ja      .jcs_u3
        lea     rax, [rbx + 2]
        cmp     rax, r12
        ja      .jcs_done
        mov     eax, r13d
        shr     eax, 6
        or      eax, 0C0h
        mov     [rdi + rbx], al
        mov     eax, r13d
        and     eax, 3Fh
        or      eax, 80h
        mov     [rdi + rbx + 1], al
        add     rbx, 2
        jmp     .jcs_loop
.jcs_u3:
        cmp     r13d, 0FFFFh
        ja      .jcs_u4
        lea     rax, [rbx + 3]
        cmp     rax, r12
        ja      .jcs_done
        mov     eax, r13d
        shr     eax, 12
        or      eax, 0E0h
        mov     [rdi + rbx], al
        mov     eax, r13d
        shr     eax, 6
        and     eax, 3Fh
        or      eax, 80h
        mov     [rdi + rbx + 1], al
        mov     eax, r13d
        and     eax, 3Fh
        or      eax, 80h
        mov     [rdi + rbx + 2], al
        add     rbx, 3
        jmp     .jcs_loop
.jcs_u4:
        lea     rax, [rbx + 4]
        cmp     rax, r12
        ja      .jcs_done
        mov     eax, r13d
        shr     eax, 18
        or      eax, 0F0h
        mov     [rdi + rbx], al
        mov     eax, r13d
        shr     eax, 12
        and     eax, 3Fh
        or      eax, 80h
        mov     [rdi + rbx + 1], al
        mov     eax, r13d
        shr     eax, 6
        and     eax, 3Fh
        or      eax, 80h
        mov     [rdi + rbx + 2], al
        mov     eax, r13d
        and     eax, 3Fh
        or      eax, 80h
        mov     [rdi + rbx + 3], al
        add     rbx, 4
        jmp     .jcs_loop

.jcs_done:
        mov     byte [rdi + rbx], 0
        mov     rax, rbx
        ret
.jcs_empty:
        mov     byte [rdi], 0
.jcs_zero:
        xor     eax, eax
        ret
endp

; RCX = pJson, RDX = pKey, R8 = pOutBuf, R9 = maxLen
proc JsonGetStr uses rbx rsi rdi, pJson, pKey, pOutBuf, maxLen
        mov     rbx, r8
        mov     rsi, r9
        test    rbx, rbx
        jz      .jgs_zero
        test    rsi, rsi
        jz      .jgs_zero
        mov     byte [rbx], 0
        call    JsonFindKey
        test    rax, rax
        jz      .jgs_zero
        cmp     byte [rax], '"'
        jne     .jgs_zero
        mov     rcx, rax
        mov     rdx, rbx
        mov     r8, rsi
        call    JsonCopyStrVal
        ret
.jgs_zero:
        xor     eax, eax
        ret
endp

; RCX = pJson, RDX = pKey, R8 = defaultVal -> RAX = signed 64-bit integer
proc JsonGetInt uses rbx rsi, pJson, pKey, defaultVal
        mov     rbx, r8
        call    JsonFindKey
        test    rax, rax
        jz      .jgi_def
        mov     rsi, rax
        xor     r9d, r9d
        cmp     byte [rsi], '-'
        jne     .jgi_dig
        mov     r9d, 1
        inc     rsi
.jgi_dig:
        xor     rax, rax
        xor     r10d, r10d
.jgi_loop:
        movzx   ecx, byte [rsi]
        cmp     cl, '0'
        jb      .jgi_done
        cmp     cl, '9'
        ja      .jgi_done
        mov     r10d, 1
        sub     cl, '0'
        imul    rax, 10
        add     rax, rcx
        inc     rsi
        jmp     .jgi_loop
.jgi_done:
        test    r10d, r10d
        jz      .jgi_def
        test    r9d, r9d
        jz      .jgi_ret
        neg     rax
.jgi_ret:
        ret
.jgi_def:
        mov     rax, rbx
        ret
endp

; RCX = pJson, RDX = pKey, R8 = defaultVal -> RAX = 1 (true), 0 (false), or defaultVal
proc JsonGetBool uses rbx rsi, pJson, pKey, defaultVal
        mov     rbx, r8
        call    JsonFindKey
        test    rax, rax
        jz      .jgb_def
        mov     rsi, rax
        cmp     dword [rsi], 'true'
        je      .jgb_true
        cmp     dword [rsi], 'fals'
        jne     .jgb_def
        cmp     byte [rsi + 4], 'e'
        jne     .jgb_def
        xor     eax, eax
        ret
.jgb_true:
        mov     eax, 1
        ret
.jgb_def:
        mov     rax, rbx
        ret
endp
