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

        push    rbx                     ; сохранение регистра rbx

        mov     r10, 0                  ; счетчик
                                        ; а r11 - переменная written

.loop:  cmp     r10, r9
        jnl     .exit
        movzx   rbx, word [r8 + r10]    ; code point, utf32
        inc     r10

        cmp     rbx, 0xD800             ; проверка на суррогатную пару
        jl      .lns                    ; loop -> no surrogate
        cmp     rbx, 0xDBFF
        jg      .lns

        cmp     r10, r9
        jge     .lse                    ; loop -> surrogate -> else
        cmp     word [r8 + r10], 0xDC00
        jl      .lse
        cmp     word [r8 + r10], 0xDFFF
        jg      .lse

.lse:   ; доделать

.lns:   cmp     rbx, 0xDC00
        jl      .lcp1
        cmp     rbx, 0xDFFF
        jg      .lcp1
        mov     rbx, 0xFFFD             ; одинокий младший суррогат

.lcp1:  cmp     rbx, 0x80
        jge     .lcp2


.exit:  mov     rax, r11                ; written
        ret
.errNP: xor     rax, rax
        ret
