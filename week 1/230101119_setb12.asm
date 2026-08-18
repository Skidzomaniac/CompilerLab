; Name - Tushay Gupta
; roll number - 230101119
; problem 2 (setB q12)

section .data
    msg_size db "Enter array size: ", 0
    len_size equ $ - msg_size
    
    msg_input db "Enter number: ", 0
    len_input equ $ - msg_input
    
    msg_err_p db " Ignored (Not Prime)", 0xA, 0
    len_err_p equ $ - msg_err_p
    
    msg_err_d db " Ignored (Duplicate)", 0xA, 0
    len_err_d equ $ - msg_err_d
    
    msg_result db "Resultant Array: ", 0xA, 0
    len_result equ $ - msg_result
    
    newline     db 10, 0
    space       db " ", 0

section .bss
    array       resd 100
    n           resd 1
    count       resd 1
    num_in      resd 1
    buffer      resb 10

section .text
    global _start

_start:
    mov eax, 4
    mov ebx, 1
    mov ecx, msg_size
    mov edx, len_size
    int 0x80

    call read_int
    mov [n], eax
    
    mov dword [count], 0

input_loop:
    mov eax, [count]
    cmp eax, [n]
    jge print_array_start

    mov eax, 4
    mov ebx, 1
    mov ecx, msg_input
    mov edx, len_input
    int 0x80

    call read_int
    mov [num_in], eax

    ; Check for Prime
    mov eax, [num_in]
    call is_prime
    cmp eax, 0
    je not_prime_msg

    ; Check for Duplicate
    mov eax, [num_in]
    call is_duplicate
    cmp eax, 1
    je duplicate_msg

    mov eax, [count]
    mov ebx, [num_in]
    mov [array + eax*4], ebx
    
    inc dword [count]
    jmp input_loop

not_prime_msg:
    mov eax, 4
    mov ebx, 1
    mov ecx, msg_err_p
    mov edx, len_err_p
    int 0x80
    jmp input_loop

duplicate_msg:
    mov eax, 4
    mov ebx, 1
    mov ecx, msg_err_d
    mov edx, len_err_d
    int 0x80
    jmp input_loop

print_array_start:
    mov eax, 4
    mov ebx, 1
    mov ecx, msg_result
    mov edx, len_result
    int 0x80

    mov esi, 0

print_loop:
    cmp esi, [n]
    jge exit_prog

    ; Get number from array
    mov eax, [array + esi*4]
    call print_int

    ; Print space
    mov eax, 4
    mov ebx, 1
    mov ecx, space
    mov edx, 1
    int 0x80

    inc esi
    jmp print_loop

exit_prog:
    mov eax, 4
    mov ebx, 1
    mov ecx, newline
    mov edx, 1
    int 0x80

    ; Exit
    mov eax, 1
    xor ebx, ebx
    int 0x80

is_prime:
    push ecx
    push edx
    push ebx

    cmp eax, 2
    jl .not_prime
    je .yes_prime

    mov ebx, eax
    mov ecx, 2

.prime_loop:
    mov eax, ebx
    xor edx, edx
    div ecx
    
    cmp edx, 0
    je .not_prime

    inc ecx
    cmp ecx, ebx
    jl .prime_loop

.yes_prime:
    pop ebx
    pop edx
    pop ecx
    mov eax, 1
    ret

.not_prime:
    pop ebx
    pop edx
    pop ecx
    mov eax, 0
    ret

is_duplicate:
    push ecx
    push ebx
    push esi

    mov ebx, eax
    mov ecx, 0

.dup_loop:
    cmp ecx, [count]
    jge .unique

    cmp [array + ecx*4], ebx
    je .found_dup

    inc ecx
    jmp .dup_loop

.found_dup:
    pop esi
    pop ebx
    pop ecx
    mov eax, 1
    ret

.unique:
    pop esi
    pop ebx
    pop ecx
    mov eax, 0
    ret

read_int:
    push ebx
    push ecx
    push edx
    push esi

    mov eax, 3
    mov ebx, 0
    mov ecx, buffer
    mov edx, 10
    int 0x80

    mov esi, buffer
    xor eax, eax
    xor ebx, ebx

.convert_loop:
    mov bl, [esi]
    cmp bl, 0xA
    je .done_read
    cmp bl, 0
    je .done_read
    cmp bl, '0'
    jl .done_read
    cmp bl, '9'
    jg .done_read

    sub bl, '0'
    imul eax, 10
    add eax, ebx

    inc esi
    jmp .convert_loop

.done_read:
    pop esi
    pop edx
    pop ecx
    pop ebx
    ret

print_string:
    pusha
    mov ecx, eax
    xor edx, edx

.strlen:
    cmp byte [ecx + edx], 0
    je .print
    inc edx
    jmp .strlen

.print:
    mov eax, 4
    mov ebx, 1
    int 0x80
    popa
    ret

print_int:
    push eax
    push ebx
    push ecx
    push edx
    push esi

    cmp eax, 0
    jne .process_digits
    
    push 0x30
    mov ecx, esp
    mov eax, 4
    mov ebx, 1
    mov edx, 1
    int 0x80
    add esp, 4
    jmp .print_done

.process_digits:
    mov ecx, 0
    mov ebx, 10

.divide_loop:
    xor edx, edx
    div ebx
    add edx, '0'
    push edx
    inc ecx
    test eax, eax
    jnz .divide_loop

.print_stack_loop:
    mov eax, 4
    mov ebx, 1
    mov edx, 1
    mov esi, esp
    
    push ecx
    mov ecx, esi
    int 0x80
    pop ecx
    
    pop eax             
    loop .print_stack_loop

.print_done:
    pop esi
    pop edx
    pop ecx
    pop ebx
    pop eax
    ret