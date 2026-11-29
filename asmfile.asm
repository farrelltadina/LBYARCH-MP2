; Del Rosario, Ralph Andrei T.
; Tadina, Farrell B.
; S30I

section .data
mh dq 1000.0 ; 1000M/H
ms dq 3600.0 ; 3600s

; matrix (rcx), results (rdx), Y (r8)

section .text
global compute
compute:
    movsd xmm0, [rcx] ; Vi
    movsd xmm1, [rcx + 8] ; Vf
    movsd xmm2, [rcx + 16] ; T
    
    subsd xmm1, xmm0 ; Vf - Vi
    mulsd xmm1, [mh] ; (Vf - Vi) * 1000M/H
    divsd xmm1, [ms] ; ((Vf - Vi) * 1000M/H) / 3600s
    divsd xmm1, xmm2 ; (((Vf - Vi) * 1000M/H) / 3600s) / T
    
    cvtsd2si eax, xmm1
    mov [rdx], eax
    
    add rcx, 24 ; Moves to next car
    add rdx, 4 ; 4 since int
    
    dec r8d
    jnz compute
    
    ret