default rel

section .data
    number db "0099", 0
    buffer times 20 db 0

section .text
    global _start

parse:
    mov rbx, 0
parse_loop:
    movzx rax, byte [rsi]
    cmp rax, 0
    je parse_end
    sub rax, '0'
    imul rbx, 10
    add rbx, rax
    inc rsi
    jmp parse_loop
parse_end:
    ret

print:
    mov rax, rbx
    mov rcx, 10
    mov rsi, buffer + 20
print_loop:
    mov rdx, 0
    div rcx
    add rdx, '0'
    dec rsi
    mov [rsi], dl
    cmp rax, 0
    jne print_loop

    mov rdx, buffer + 20
    sub rdx, rsi
    mov rax, 1
    mov rdi, 1
    syscall
    ret

_start:
    mov rsi, number
    call parse

    add rbx, 1

    call print

    mov rax, 60
    mov rdi, 0
    syscall