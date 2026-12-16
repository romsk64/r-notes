global _main

extern GetStdHandle
extern WriteFile
extern ExitProcess
extern GetCommandLineW
extern CommandLineToArgvW
extern LocalFree
extern CreateFile
extern CreateFileMapping
extern MapViewOfFile
extern FlushViewOfFile
extern UnmapViewOfFile
extern CloseHandle


section .text
_str8Equal:
        test    rcx, rcx
        jz      .errNP
        test    rdx, rdx
        jz      .errNP

.loop:  mov     al, [rcx]
        cmp     al, [rdx]
        jne     .noneq

        test    al, al
        jz      .equal

        inc     rcx
        inc     rdx
        jmp     .loop

.noneq: xor     rax, rax
        ret
.equal: mov     rax, 1
        ret
.errNP: xor     rax, rax
        ret


; rcx - destPtr
; rdx - destSize
; r8  - sourcePtr
; r9  - sourceSize
; rax - written
_utf16_to_utf8:
        test    r8, r8
        jz      .errNP

        ; сохранение регистров
        push    rbx
        push    rdi

        mov     rdi, rcx
        mov     rcx, 0

.loop:  cmp     rcx, r9
        jnl     .exit
        mov     bx, [rdi + rcx]

        ; доделать

.exit:  mov     rax, ; out
        pop     rdi
        pop     rbx
        ret
.errNP: pop     rdi
        pop     rbx
        ; mov     rax, 1
        xor     rax, rax
        ret
