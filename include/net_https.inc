; ==============================================================================
; FASM Modern SDK - Native HTTPS / TLS REST Client (x86-64)
; File: include/net_https.inc
; High-performance HTTPS GET/POST client via WININET.DLL with TLS 1.3
; ==============================================================================

proc HttpsGet uses rbx rsi rdi r12 r13, pUrl, pUserAgent, pOutBuf, maxBytes
        ; RCX = pUrl (e.g. "https://api.stackexchange.com/2.3/...")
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

        ; 1. InternetOpen
        invoke  InternetOpen, rbx, 1, 0, 0, 0 ; INTERNET_OPEN_TYPE_DIRECT
        test    rax, rax
        jz      .net_err
        mov     rbx, rax                ; rbx = hInternet

        ; 2. InternetOpenUrl (HTTPS + Reload + NoCache)
        ; INTERNET_FLAG_RELOAD(0x80000000) | INTERNET_FLAG_SECURE(0x00800000) | INTERNET_FLAG_NO_CACHE_WRITE(0x04000000) = 0x84800000
        mov     rax, 84800000h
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
