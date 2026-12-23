; ==============================================================================
; FASM Modern SDK - SSE2 Vector & Matrix Kernels (x86-64, Zero-CRT)
; File: include/numpy_fast.inc
; Contiguous IEEE-754 float64 array operations with packed SSE2 (2 x f64) loops
; ==============================================================================

proc FasmVecFillF64 uses rdi, pDst, valBits, count
        ; RCX = pDst, RDX = float64 bit pattern, R8 = count
        test    rcx, rcx
        jz      .vf_done
        test    r8, r8
        jle     .vf_done
        mov     rdi, rcx
        mov     rax, rdx
        mov     rcx, r8
        rep     stosq
.vf_done:
        ret
endp


proc FasmVecAddF64, pDst, pA, pB, count
        ; RCX=pDst, RDX=pA, R8=pB, R9=count
        xor     rax, rax
.va_simd:
        lea     r10, [rax + 2]
        cmp     r10, r9
        jg      .va_tail
        movupd  xmm0, [rdx + rax * 8]
        movupd  xmm1, [r8 + rax * 8]
        addpd   xmm0, xmm1
        movupd  [rcx + rax * 8], xmm0
        add     rax, 2
        jmp     .va_simd
.va_tail:
        cmp     rax, r9
        jge     .va_done
        movsd   xmm0, [rdx + rax * 8]
        addsd   xmm0, [r8 + rax * 8]
        movsd   [rcx + rax * 8], xmm0
        inc     rax
        jmp     .va_tail
.va_done:
        ret
endp


proc FasmVecSubF64, pDst, pA, pB, count
        xor     rax, rax
.vs_simd:
        lea     r10, [rax + 2]
        cmp     r10, r9
        jg      .vs_tail
        movupd  xmm0, [rdx + rax * 8]
        movupd  xmm1, [r8 + rax * 8]
        subpd   xmm0, xmm1
        movupd  [rcx + rax * 8], xmm0
        add     rax, 2
        jmp     .vs_simd
.vs_tail:
        cmp     rax, r9
        jge     .vs_done
        movsd   xmm0, [rdx + rax * 8]
        subsd   xmm0, [r8 + rax * 8]
        movsd   [rcx + rax * 8], xmm0
        inc     rax
        jmp     .vs_tail
.vs_done:
        ret
endp


proc FasmVecMulF64, pDst, pA, pB, count
        xor     rax, rax
.vm_simd:
        lea     r10, [rax + 2]
        cmp     r10, r9
        jg      .vm_tail
        movupd  xmm0, [rdx + rax * 8]
        movupd  xmm1, [r8 + rax * 8]
        mulpd   xmm0, xmm1
        movupd  [rcx + rax * 8], xmm0
        add     rax, 2
        jmp     .vm_simd
.vm_tail:
        cmp     rax, r9
        jge     .vm_done
        movsd   xmm0, [rdx + rax * 8]
        mulsd   xmm0, [r8 + rax * 8]
        movsd   [rcx + rax * 8], xmm0
        inc     rax
        jmp     .vm_tail
.vm_done:
        ret
endp


proc FasmVecDivF64, pDst, pA, pB, count
        xor     rax, rax
.vd_simd:
        lea     r10, [rax + 2]
        cmp     r10, r9
        jg      .vd_tail
        movupd  xmm0, [rdx + rax * 8]
        movupd  xmm1, [r8 + rax * 8]
        divpd   xmm0, xmm1
        movupd  [rcx + rax * 8], xmm0
        add     rax, 2
        jmp     .vd_simd
.vd_tail:
        cmp     rax, r9
        jge     .vd_done
        movsd   xmm0, [rdx + rax * 8]
        divsd   xmm0, [r8 + rax * 8]
        movsd   [rcx + rax * 8], xmm0
        inc     rax
        jmp     .vd_tail
.vd_done:
        ret
endp


proc FasmVecScaleF64, pDst, pA, scalarBits, count
        ; RCX=pDst, RDX=pA, R8=scalar float64 bits, R9=count
        movq    xmm2, r8
        unpcklpd xmm2, xmm2
        xor     rax, rax
.vsc_simd:
        lea     r10, [rax + 2]
        cmp     r10, r9
        jg      .vsc_tail
        movupd  xmm0, [rdx + rax * 8]
        mulpd   xmm0, xmm2
        movupd  [rcx + rax * 8], xmm0
        add     rax, 2
        jmp     .vsc_simd
.vsc_tail:
        cmp     rax, r9
        jge     .vsc_done
        movsd   xmm0, [rdx + rax * 8]
        mulsd   xmm0, xmm2
        movsd   [rcx + rax * 8], xmm0
        inc     rax
        jmp     .vsc_tail
.vsc_done:
        ret
endp


proc FasmVecDotF64, pA, pB, count
        ; RCX=pA, RDX=pB, R8=count -> XMM0=dot product
        xorpd   xmm0, xmm0
        xor     rax, rax
.dot_simd:
        lea     r10, [rax + 2]
        cmp     r10, r8
        jg      .dot_hadd
        movupd  xmm1, [rcx + rax * 8]
        movupd  xmm2, [rdx + rax * 8]
        mulpd   xmm1, xmm2
        addpd   xmm0, xmm1
        add     rax, 2
        jmp     .dot_simd
.dot_hadd:
        movapd  xmm1, xmm0
        unpckhpd xmm1, xmm1
        addsd   xmm0, xmm1
.dot_tail:
        cmp     rax, r8
        jge     .dot_done
        movsd   xmm1, [rcx + rax * 8]
        mulsd   xmm1, [rdx + rax * 8]
        addsd   xmm0, xmm1
        inc     rax
        jmp     .dot_tail
.dot_done:
        ret
endp


proc FasmVecSumF64, pA, count
        ; RCX=pA, RDX=count -> XMM0=sum
        xorpd   xmm0, xmm0
        xor     rax, rax
.sum_simd:
        lea     r10, [rax + 2]
        cmp     r10, rdx
        jg      .sum_hadd
        movupd  xmm1, [rcx + rax * 8]
        addpd   xmm0, xmm1
        add     rax, 2
        jmp     .sum_simd
.sum_hadd:
        movapd  xmm1, xmm0
        unpckhpd xmm1, xmm1
        addsd   xmm0, xmm1
.sum_tail:
        cmp     rax, rdx
        jge     .sum_done
        addsd   xmm0, [rcx + rax * 8]
        inc     rax
        jmp     .sum_tail
.sum_done:
        ret
endp


proc FasmVecMinF64, pA, count
        ; RCX=pA, RDX=count (>0) -> XMM0=min (quiet NaN if count <= 0)
        test    rdx, rdx
        jle     .mn_nan
        movsd   xmm0, [rcx]
        mov     rax, 1
.mn_loop:
        cmp     rax, rdx
        jge     .mn_done
        movsd   xmm1, [rcx + rax * 8]
        minsd   xmm0, xmm1
        inc     rax
        jmp     .mn_loop
.mn_nan:
        mov     rax, 07FF8000000000000h
        movq    xmm0, rax
.mn_done:
        ret
endp


proc FasmVecMaxF64, pA, count
        ; RCX=pA, RDX=count (>0) -> XMM0=max (quiet NaN if count <= 0)
        test    rdx, rdx
        jle     .mx_nan
        movsd   xmm0, [rcx]
        mov     rax, 1
.mx_loop:
        cmp     rax, rdx
        jge     .mx_done
        movsd   xmm1, [rcx + rax * 8]
        maxsd   xmm0, xmm1
        inc     rax
        jmp     .mx_loop
.mx_nan:
        mov     rax, 07FF8000000000000h
        movq    xmm0, rax
.mx_done:
        ret
endp


proc FasmMatMulF64 uses rbx rsi rdi r12 r13 r14 r15, pDst, pA, pB, mRows, kDim, nCols
        ; Cache-friendly i-k-j matrix multiplication: C[m,n] = A[m,k] * B[k,n]
        mov     r12, rcx                ; pDst
        mov     r13, rdx                ; pA
        mov     r14, r8                 ; pB
        mov     r15, r9                 ; M
        mov     rbx, [rbp + 48]         ; K
        mov     rsi, [rbp + 56]         ; N
        test    r15, r15
        jle     .mm_done
        test    rsi, rsi
        jle     .mm_done
        ; Zero destination M * N qwords
        mov     rax, r15
        imul    rax, rsi
        mov     rcx, rax
        mov     rdi, r12
        xor     eax, eax
        rep     stosq
        test    rbx, rbx
        jle     .mm_done
        xor     r8, r8                  ; i = 0
.mm_i:
        cmp     r8, r15
        jge     .mm_done
        xor     r9, r9                  ; k = 0
.mm_k:
        cmp     r9, rbx
        jge     .mm_i_next
        mov     rax, r8
        imul    rax, rbx
        add     rax, r9
        movsd   xmm2, [r13 + rax * 8]   ; a_ik
        unpcklpd xmm2, xmm2
        mov     rcx, r8
        imul    rcx, rsi
        lea     rcx, [r12 + rcx * 8]    ; &C[i, 0]
        mov     rdx, r9
        imul    rdx, rsi
        lea     rdx, [r14 + rdx * 8]    ; &B[k, 0]
        xor     r10, r10                ; j = 0
.mm_j_simd:
        lea     r11, [r10 + 2]
        cmp     r11, rsi
        jg      .mm_j_tail
        movupd  xmm0, [rdx + r10 * 8]
        mulpd   xmm0, xmm2
        movupd  xmm1, [rcx + r10 * 8]
        addpd   xmm1, xmm0
        movupd  [rcx + r10 * 8], xmm1
        add     r10, 2
        jmp     .mm_j_simd
.mm_j_tail:
        cmp     r10, rsi
        jge     .mm_k_next
        movsd   xmm0, [rdx + r10 * 8]
        mulsd   xmm0, xmm2
        addsd   xmm0, [rcx + r10 * 8]
        movsd   [rcx + r10 * 8], xmm0
        inc     r10
        jmp     .mm_j_tail
.mm_k_next:
        inc     r9
        jmp     .mm_k
.mm_i_next:
        inc     r8
        jmp     .mm_i
.mm_done:
        ret
endp


proc FasmMatTransposeF64 uses rbx rsi rdi r12 r13, pDst, pA, rows, cols
        ; C[cols, rows] = transpose(A[rows, cols])
        mov     r12, rcx                ; pDst
        mov     r13, rdx                ; pA
        mov     rbx, r8                 ; rows
        mov     rsi, r9                 ; cols
        xor     rdi, rdi                ; r = 0
.mt_r:
        cmp     rdi, rbx
        jge     .mt_done
        xor     r10, r10                ; c = 0
.mt_c:
        cmp     r10, rsi
        jge     .mt_r_next
        mov     rax, rdi
        imul    rax, rsi
        add     rax, r10
        mov     r11, [r13 + rax * 8]
        mov     rax, r10
        imul    rax, rbx
        add     rax, rdi
        mov     [r12 + rax * 8], r11
        inc     r10
        jmp     .mt_c
.mt_r_next:
        inc     rdi
        jmp     .mt_r
.mt_done:
        ret
endp
