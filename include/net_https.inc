; ==============================================================================
; FASM Modern SDK - Native HTTP/HTTPS REST Client (x86-64)
; File: include/net_https.inc
; High-performance HTTP/HTTPS client via WININET.DLL with TLS, timeouts,
; status code inspection, and optional gzip decoding (via zlib_fast.inc).
;
; Exports:
;   HttpsGet(pUrl, pUserAgent, pOutBuf, maxBytes) -> rax (bytes read, 0 on err)
;   HttpGetEx(pUrl, pHeaders, pOutBuf, maxBytes, timeoutMs, pStatusCode)
;       (available when InternetConnectA, HttpOpenRequestA, HttpSendRequestA,
;        HttpQueryInfoA, InternetSetOptionA are imported)
;       -> rax = raw bytes read (>= 0), -1 = network error, -2 = timeout
;   HttpMaybeGunzip(pSrc, srcLen, pDst, dstCap, pOutLen)
;       (available when zlib_fast.inc is included)
;       -> eax = 0 OK (copied or decompressed), nonzero zlib error code
; ==============================================================================

proc HttpsGet uses rbx rsi rdi r12 r13, pUrl, pUserAgent, pOutBuf, maxBytes
        ; RCX = pUrl ("https://..." or "http://...")
        ; RDX = pUserAgent
        ; R8  = pOutBuf (allocated buffer for response)
        ; R9  = maxBytes (buffer size, including trailing NUL byte)
        ; Returns RAX = bytes read (0 on error)
        mov     rsi, rcx
        mov     rbx, rdx
        mov     rdi, r8
        mov     r12, r9

        test    rsi, rsi
        jz      .net_err
        test    rdi, rdi
        jz      .net_err
        test    r12, r12
        jz      .net_err
        dec     r12                     ; reserve 1 byte for NUL terminator

        ; Detect https:// vs http:// so local loopback URLs work cleanly
        xor     r13d, r13d
        movzx   eax, byte [rsi]
        or      al, 20h
        cmp     al, 'h'
        jne     .hg_scheme_done
        movzx   eax, byte [rsi + 1]
        or      al, 20h
        cmp     al, 't'
        jne     .hg_scheme_done
        movzx   eax, byte [rsi + 2]
        or      al, 20h
        cmp     al, 't'
        jne     .hg_scheme_done
        movzx   eax, byte [rsi + 3]
        or      al, 20h
        cmp     al, 'p'
        jne     .hg_scheme_done
        movzx   eax, byte [rsi + 4]
        or      al, 20h
        cmp     al, 's'
        jne     .hg_scheme_done
        cmp     byte [rsi + 5], ':'
        jne     .hg_scheme_done
        mov     r13d, 00800000h         ; INTERNET_FLAG_SECURE
.hg_scheme_done:

        ; 1. InternetOpen
        invoke  InternetOpen, rbx, 0, 0, 0, 0 ; INTERNET_OPEN_TYPE_PRECONFIG
        test    rax, rax
        jz      .net_err
        mov     rbx, rax                ; rbx = hInternet

        ; 2. InternetOpenUrl (Reload + NoCache + optional Secure)
        mov     eax, 84000000h
        or      eax, r13d
        invoke  InternetOpenUrl, rbx, rsi, 0, 0, rax, 0
        test    rax, rax
        jz      .close_internet
        mov     rsi, rax                ; rsi = hUrl

        ; 3. Loop InternetReadFile until EOF or buffer full
        xor     r13, r13                ; total bytes read
        sub     rsp, 16
.read_loop:
        test    r12, r12
        jz      .read_done
        mov     r8, r12
        mov     rax, 7FFFFFFFh
        cmp     r8, rax
        jbe     @f
        mov     r8, rax
@@:
        mov     dword [rsp], 0
        lea     r9, [rsp]               ; &bytesRead
        invoke  InternetReadFile, rsi, rdi, r8d, r9
        test    eax, eax
        jz      .read_done
        mov     eax, dword [rsp]        ; bytes read this chunk
        test    eax, eax
        jz      .read_done
        add     rdi, rax
        add     r13, rax
        sub     r12, rax
        jmp     .read_loop
.read_done:
        add     rsp, 16

        ; Null-terminate response
        mov     byte [rdi], 0

        ; Close handles
        invoke  InternetCloseHandle, rsi
        invoke  InternetCloseHandle, rbx

        mov     rax, r13
        ret

.close_internet:
        invoke  InternetCloseHandle, rbx
.net_err:
        xor     eax, eax
        ret
endp

if used HttpMaybeGunzip
proc HttpMaybeGunzip uses rbx rsi rdi, pSrc, srcLen, pDst, dstCap, pOutLen
        mov     rsi, rcx
        mov     rbx, rdx
        mov     rdi, r8
        mov     r10, r9
        mov     r11, [pOutLen]

        test    rsi, rsi
        jz      .hmg_err
        test    rdi, rdi
        jz      .hmg_err
        test    r11, r11
        jz      .hmg_err

        ; Check gzip magic bytes 0x1F 0x8B
        cmp     rbx, 10
        jb      .hmg_copy
        cmp     byte [rsi], 1Fh
        jne     .hmg_copy
        cmp     byte [rsi + 1], 8Bh
        jne     .hmg_copy

        mov     rcx, rsi
        mov     rdx, rbx
        mov     r8, rdi
        mov     r9, r10
        sub     rsp, 48
        mov     [rsp + 32], r11
        call    FasmZlibInflateGzip
        add     rsp, 48
        ret

.hmg_copy:
        cmp     rbx, r10
        ja      .hmg_toobig
        mov     rcx, rbx
        rep     movsb
        mov     [r11], rbx
        xor     eax, eax
        ret
.hmg_toobig:
        mov     eax, 2
        ret
.hmg_err:
        mov     eax, 5
        ret
endp
end if

; Full-featured HTTP/HTTPS GET using InternetConnectA + HttpOpenRequestA +
; HttpSendRequestA + HttpQueryInfoA + InternetSetOptionA (timeouts & HTTP_DECODING).
;
; Args (MS x64 ABI):
;   RCX = pUrl (e.g. "https://api.stackexchange.com/2.3/..." or "http://127.0.0.1:8080/...")
;   RDX = pHeaders (optional "Key: Val\r\n..." or NULL)
;   R8  = pOutBuf (destination buffer; NUL-terminated when total < maxBytes)
;   R9  = maxBytes (capacity of pOutBuf, including space for NUL)
;   [timeoutMs]   = connect/receive timeout in ms (0 -> 15000)
;   [pStatusCode] = optional ptr to DWORD receiving HTTP status code (e.g. 200, 429)
; Returns:
;   RAX >= 0: raw byte count stored in pOutBuf
;   RAX = -1: network / URL error
;   RAX = -2: timeout (ERROR_INTERNET_TIMEOUT = 12002)
if used HttpGetEx
proc HttpGetEx uses rbx rsi rdi r12 r13 r14 r15, pUrl, pHeaders, pOutBuf, maxBytes, timeoutMs, pStatusCode
        local   hNet:QWORD
        local   hConn:QWORD
        local   hReq:QWORD
        local   pHdrs:QWORD
        local   pDest:QWORD
        local   capRem:QWORD
        local   pStOut:QWORD
        local   dwTimeout:DWORD
        local   dwOne:DWORD
        local   dwStatus:DWORD
        local   dwLen:DWORD
        local   dwRead:DWORD
        local   dwPort:DWORD
        local   isHttps:DWORD
        local   szAgent:rb 48
        local   szHttpVer:rb 12
        local   szHost:rb 256
        local   szPath:rb 2048

        mov     rsi, rcx
        mov     [pHdrs], rdx
        mov     [pDest], r8
        mov     [capRem], r9
        mov     rax, [timeoutMs]
        cmp     eax, 0
        jg      .hge_tm_ok
        mov     eax, 15000
.hge_tm_ok:
        mov     [dwTimeout], eax
        mov     rax, [pStatusCode]
        mov     [pStOut], rax
        test    rax, rax
        jz      @f
        mov     dword [rax], 0
@@:
        mov     [hNet], 0
        mov     [hConn], 0
        mov     [hReq], 0

        test    rsi, rsi
        jz      .hge_err
        cmp     [pDest], 0
        je      .hge_err
        cmp     [capRem], 1
        jbe     .hge_err
        dec     [capRem]                ; reserve 1 byte for NUL

        ; Parse scheme ("https://" or "http://")
        mov     [isHttps], 0
        mov     [dwPort], 80
        movzx   eax, byte [rsi]
        or      al, 20h
        cmp     al, 'h'
        jne     .hge_err
        movzx   eax, byte [rsi + 1]
        or      al, 20h
        cmp     al, 't'
        jne     .hge_err
        movzx   eax, byte [rsi + 2]
        or      al, 20h
        cmp     al, 't'
        jne     .hge_err
        movzx   eax, byte [rsi + 3]
        or      al, 20h
        cmp     al, 'p'
        jne     .hge_err
        add     rsi, 4
        movzx   eax, byte [rsi]
        or      al, 20h
        cmp     al, 's'
        jne     .hge_chk_sep
        mov     [isHttps], 1
        mov     [dwPort], 443
        inc     rsi
.hge_chk_sep:
        cmp     byte [rsi], ':'
        jne     .hge_err
        cmp     byte [rsi + 1], '/'
        jne     .hge_err
        cmp     byte [rsi + 2], '/'
        jne     .hge_err
        add     rsi, 3

        ; Parse host (stop at ':', '/', '?', '#', or NUL)
        lea     rdi, [szHost]
        xor     ecx, ecx
.hge_host:
        mov     al, [rsi]
        test    al, al
        jz      .hge_host_end
        cmp     al, ':'
        je      .hge_host_end
        cmp     al, '/'
        je      .hge_host_end
        cmp     al, '?'
        je      .hge_host_end
        cmp     al, '#'
        je      .hge_host_end
        cmp     ecx, 254
        jae     .hge_err
        mov     [rdi + rcx], al
        inc     ecx
        inc     rsi
        jmp     .hge_host
.hge_host_end:
        test    ecx, ecx
        jz      .hge_err
        mov     byte [rdi + rcx], 0

        ; Optional :port
        cmp     byte [rsi], ':'
        jne     .hge_parse_path
        inc     rsi
        xor     eax, eax
        xor     ecx, ecx
.hge_port:
        movzx   edx, byte [rsi]
        cmp     dl, '0'
        jb      .hge_port_end
        cmp     dl, '9'
        ja      .hge_port_end
        sub     dl, '0'
        imul    eax, 10
        add     eax, edx
        inc     ecx
        inc     rsi
        jmp     .hge_port
.hge_port_end:
        test    ecx, ecx
        jz      .hge_err
        test    eax, eax
        jz      .hge_err
        cmp     eax, 65535
        ja      .hge_err
        mov     [dwPort], eax

.hge_parse_path:
        ; Copy path+query (stop at '#' or NUL); default to "/"
        lea     rdi, [szPath]
        xor     ecx, ecx
        mov     al, [rsi]
        test    al, al
        jz      .hge_root_path
        cmp     al, '#'
        je      .hge_root_path
        cmp     al, '/'
        je      .hge_path_loop
        mov     byte [rdi], '/'
        inc     ecx
.hge_path_loop:
        mov     al, [rsi]
        test    al, al
        jz      .hge_path_end
        cmp     al, '#'
        je      .hge_path_end
        cmp     ecx, 2046
        jae     .hge_err
        mov     [rdi + rcx], al
        inc     ecx
        inc     rsi
        jmp     .hge_path_loop
.hge_root_path:
        mov     byte [rdi], '/'
        mov     ecx, 1
.hge_path_end:
        mov     byte [rdi + rcx], 0

        ; Build local User-Agent & HTTP/1.1 strings (zero .data dependency!)
        lea     rdi, [szAgent]
        mov     rax, 'FasmSDK/'
        mov     [rdi], rax
        mov     rax, '1.73.36'
        mov     [rdi + 8], rax          ; null-padded in qword
        lea     rdi, [szHttpVer]
        mov     rax, 'HTTP/1.1'
        mov     [rdi], rax
        mov     byte [rdi + 8], 0

        ; 1. InternetOpenA
        lea     rcx, [szAgent]
        invoke  InternetOpen, rcx, 0, 0, 0, 0
        test    rax, rax
        jz      .hge_err
        mov     [hNet], rax

        ; Connect timeout (2), Receive timeout (6), Send timeout (5)
        lea     r8, [dwTimeout]
        invoke  InternetSetOptionA, [hNet], 2, r8, 4
        lea     r8, [dwTimeout]
        invoke  InternetSetOptionA, [hNet], 5, r8, 4
        lea     r8, [dwTimeout]
        invoke  InternetSetOptionA, [hNet], 6, r8, 4

        ; Enable WinINet transparent gzip/deflate decoding (INTERNET_OPTION_HTTP_DECODING = 65)
        mov     [dwOne], 1
        lea     r8, [dwOne]
        invoke  InternetSetOptionA, [hNet], 65, r8, 4

        ; 2. InternetConnectA
        lea     rdx, [szHost]
        movzx   r8d, word [dwPort]
        invoke  InternetConnectA, [hNet], rdx, r8, 0, 0, 3, 0, 0
        test    rax, rax
        jz      .hge_fail_net
        mov     [hConn], rax

        ; 3. HttpOpenRequestA("GET", szPath, "HTTP/1.1", ...)
        mov     eax, 84000000h          ; RELOAD | NO_CACHE_WRITE
        cmp     [isHttps], 0
        je      @f
        or      eax, 00800000h          ; INTERNET_FLAG_SECURE
@@:
        ; Stack-local "GET\0" in szAgent+24
        lea     rdx, [szAgent + 24]
        mov     dword [rdx], 'GET'
        lea     r8, [szPath]
        lea     r9, [szHttpVer]
        invoke  HttpOpenRequestA, [hConn], rdx, r8, r9, 0, 0, rax, 0
        test    rax, rax
        jz      .hge_fail_conn
        mov     [hReq], rax

        ; Compute header length if supplied
        xor     r8d, r8d
        mov     rdx, [pHdrs]
        test    rdx, rdx
        jz      .hge_send
        mov     rdi, rdx
        xor     eax, eax
        mov     rcx, -1
        repne   scasb
        not     rcx
        dec     rcx
        mov     r8, rcx
        test    r8, r8
        jnz     .hge_send
        xor     edx, edx
.hge_send:
        invoke  HttpSendRequestA, [hReq], rdx, r8d, 0, 0
        test    eax, eax
        jz      .hge_send_err

        ; Query HTTP status code
        mov     [dwStatus], 200
        mov     [dwLen], 4
        lea     r8, [dwStatus]
        lea     r9, [dwLen]
        invoke  HttpQueryInfoA, [hReq], 20000013h, r8, r9, 0
        mov     r10, [pStOut]
        test    r10, r10
        jz      @f
        mov     eax, [dwStatus]
        mov     [r10], eax
@@:

        ; Read response bytes into [pDest]
        mov     rdi, [pDest]
        mov     r12, [capRem]
        xor     r13, r13
.hge_read:
        test    r12, r12
        jz      .hge_read_done
        mov     r8, r12
        mov     rax, 7FFFFFFFh
        cmp     r8, rax
        jbe     @f
        mov     r8, rax
@@:
        mov     [dwRead], 0
        lea     r9, [dwRead]
        invoke  InternetReadFile, [hReq], rdi, r8d, r9
        test    eax, eax
        jz      .hge_read_done
        mov     eax, [dwRead]
        test    eax, eax
        jz      .hge_read_done
        add     rdi, rax
        add     r13, rax
        sub     r12, rax
        jmp     .hge_read
.hge_read_done:
        mov     byte [rdi], 0

        invoke  InternetCloseHandle, [hReq]
        invoke  InternetCloseHandle, [hConn]
        invoke  InternetCloseHandle, [hNet]
        mov     rax, r13
        ret

.hge_send_err:
        invoke  GetLastError
        mov     r15d, eax
        invoke  InternetCloseHandle, [hReq]
        invoke  InternetCloseHandle, [hConn]
        invoke  InternetCloseHandle, [hNet]
        cmp     r15d, 12002             ; ERROR_INTERNET_TIMEOUT
        jne     .hge_err
        mov     rax, -2
        ret

.hge_fail_conn:
        invoke  InternetCloseHandle, [hConn]
.hge_fail_net:
        invoke  InternetCloseHandle, [hNet]
.hge_err:
        mov     rax, -1
        ret
endp

end if
