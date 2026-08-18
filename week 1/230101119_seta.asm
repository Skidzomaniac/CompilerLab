; Name - Tushay Gupta
; roll number - 230101119
; Q8 set-A

section .data
    space   db " ", 0
    newline db 10, 0

section .bss
    start_year resd 1
    end_year   resd 1
    buffer     resb 1   ; Buffer size 1 for byte-by-byte reading
    out_buf    resb 12  ; 12 byte buffer for printing numbers

section .text
    global _start

_start:
    call read_int
    mov [start_year], eax
    call read_int
    mov [end_year], eax
    mov eax, [start_year]

year_loop:
    cmp eax, [end_year]
    jg exit_program
    mov ebx, eax

    ; Logic checks (Divisible by 400, 100, 4)
    mov eax, ebx
    xor edx, edx
    mov ecx, 400
    div ecx
    cmp edx, 0
    je next_year

    mov eax, ebx
    xor edx, edx
    mov ecx, 100
    div ecx
    cmp edx, 0
    je print_year

    mov eax, ebx
    xor edx, edx
    mov ecx, 4
    div ecx
    cmp edx, 0
    je next_year

print_year:
    mov eax, ebx
    call print_int
    call print_space

next_year:
    mov eax, ebx
    inc eax
    jmp year_loop

exit_program:
    mov eax, 4
    mov ebx, 1
    mov ecx, newline
    mov edx, 1
    int 0x80

    mov eax, 1
    xor ebx, ebx
    int 0x80

; I/O helpers

read_int:
    push ebx            
    push ecx
    push edx
    push esi
    
    xor esi, esi
    xor edi, edi

.read_char:
    mov eax, 3
    mov ebx, 0
    mov ecx, buffer
    mov edx, 1
    int 0x80

    test eax, eax
    jle .done_reading

    movzx ebx, byte [buffer]

    ; Check for separators
    cmp bl, 32          ; Space
    je .separator_found
    cmp bl, 10          ; Newline
    je .separator_found

    ; If it's a digit
    sub bl, '0'
    imul esi, esi, 10
    add esi, ebx
    mov edi, 1          ; Mark that we have found digits
    jmp .read_char

.separator_found:
    cmp edi, 1
    je .done_reading
    jmp .read_char

.done_reading:
    mov eax, esi
    
    pop esi
    pop edx
    pop ecx
    pop ebx
    ret

print_int:
    push ebx
    mov ecx, out_buf + 11 ; Point to end of buffer
    mov ebx, 10

.convert_loop:
    xor edx, edx
    div ebx
    add dl, '0'
    dec ecx
    mov [ecx], dl
    test eax, eax
    jnz .convert_loop

    ; Print logic
    mov eax, 4
    mov ebx, 1
    mov edx, out_buf + 11
    sub edx, ecx
    int 0x80

    pop ebx
    ret


print_space:
    push ebx
    mov eax, 4
    mov ebx, 1
    mov ecx, space
    mov edx, 1
    int 0x80
    pop ebx
    ret