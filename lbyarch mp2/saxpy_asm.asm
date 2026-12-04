;   Z[i] = A * X[i] + Y[i]     for i = 0 .. n-1

section .text
bits 64
default rel

global saxpy_asm

saxpy_asm:
    mov     rax, [rsp+40]           ; RAX = z (5th argument, from the stack)
    test    rcx, rcx                ; n <= 0 ? nothing to do
    jle     .done
    xor     rdx, rdx                ; RDX = i = 0

.loop:
    movss   xmm0, [r8 + rdx*4]      ; XMM0 = x[i]
    mulss   xmm0, xmm1              ; XMM0 = a * x[i]
    addss   xmm0, [r9 + rdx*4]      ; XMM0 = a * x[i] + y[i]
    movss   [rax + rdx*4], xmm0     ; z[i] = XMM0
    inc     rdx                     ; i++
    cmp     rdx, rcx
    jl      .loop                   ; while i < n

.done:
    ret
