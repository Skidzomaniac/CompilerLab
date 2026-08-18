; Name - Tushay Gupta
; Roll number - 230101119
; problem 3 (setB q8)


section .data
    prompt_msg db "Enter a sentence: ", 0
    len_prompt equ $ - prompt_msg

    msg_min db 10, "Smallest Words having length: ", 0
    len_msg_min equ $ - msg_min

    msg_max db 10, "Largest Words having length: ", 0
    len_msg_max equ $ - msg_max

    newline db 10, 0

section .bss
    buffer resb 2048 ; buffer for input document
    buffer_len resd 1       
    
    min_len resd 1
    max_len resd 1
    
    ; Parsing variables
    curr_len resd 1
    curr_start resd 1
    target_len resd 1
    
    ; for printing numbers
    num_buf resb 10

section .text
    global _start

_start:
    ; 1. Print Prompt
    mov ecx, prompt_msg
    mov edx, len_prompt
    call print_string

    ; 2. Read User Input
    mov eax, 3 
    mov ebx, 0 
    mov ecx, buffer
    mov edx, 2048
    int 0x80

    ; Check if input is empty
    cmp eax, 0
    jle exit_prog
    
    mov [buffer_len], eax
    mov byte [buffer + eax], 0 ; We put a 0 at buffer[eax] to make it a safe string.

    ; PASS 1 to find min and max lengths
    mov dword [min_len], 0x7FFFFFFF ; initializing min and max lengths
    mov dword [max_len], 0
    
    mov esi, buffer
    call process_pass_1

    ; PASS 2 to print smallest words
    
    ; Print Header
    mov ecx, msg_min
    mov edx, len_msg_min ; approx length
    call print_string
    mov eax, [min_len]
    call print_number
    mov ecx, newline
    mov edx, 1
    call print_string

    ; Print Words
    mov eax, [min_len]
    mov [target_len], eax
    mov esi, buffer
    call process_pass_2

    ; PASS 3 to print largest words
    
    ; Print Header
    mov ecx, msg_max
    mov edx, len_msg_max
    call print_string
    mov eax, [max_len]
    call print_number
    mov ecx, newline
    mov edx, 1
    call print_string

    ; Print Words
    mov eax, [max_len]
    mov [target_len], eax
    mov esi, buffer
    call process_pass_2

exit_prog:
    mov eax, 0x0A
    call print_char ; Final newline for clean output
    mov eax, 1 ; sys_exit
    xor ebx, ebx
    int 0x80

; Process Pass 1: updates [min_len] and [max_len]

process_pass_1:
    mov dword [curr_len], 0

p1_loop:
    mov al, byte [esi]
    
    ; Check delimiters
    cmp al, 0           ; Null 
    je  p1_check_word
    cmp al, 10          ; Newline 
    je  p1_check_word
    cmp al, 32          ; Space
    je  p1_check_word
    cmp al, 9           ; Tab
    je  p1_check_word

    inc dword [curr_len]
    inc esi
    jmp p1_loop

p1_check_word:
    cmp dword [curr_len], 0
    je  p1_next_char ; If len is 0, it was just multiple spaces

    ; Check Max
    mov ecx, [curr_len]
    cmp ecx, [max_len]
    jle p1_try_min
    mov [max_len], ecx

p1_try_min:
    ; Check Min
    cmp ecx, [min_len]
    jge p1_reset
    mov [min_len], ecx

p1_reset:
    mov dword [curr_len], 0
    
    ; if pointing to null, then done
    cmp byte [esi], 0
    je  p1_ret
    
    inc esi
    jmp p1_loop

p1_next_char:
    cmp byte [esi], 0
    je  p1_ret
    inc esi
    jmp p1_loop

p1_ret:
    ret


; Process Pass 2: Scans buffer and prints words having len == target_len

process_pass_2:
    mov dword [curr_len], 0
    mov [curr_start], esi ; Assuming word starts here

p2_loop:
    mov al, byte [esi]
    
    ; Check delimiters
    cmp al, 0
    je  p2_check_word
    cmp al, 10
    je  p2_check_word
    cmp al, 32
    je  p2_check_word
    cmp al, 9
    je  p2_check_word

    ; If curr_len is 0, this is the start of a new word
    cmp dword [curr_len], 0
    jne p2_inc
    mov [curr_start], esi

p2_inc:
    inc dword [curr_len]
    inc esi
    jmp p2_loop

p2_check_word:
    cmp dword [curr_len], 0
    je  p2_advance      ; Multiple delimiters, skip

    ; Check if length matches target
    mov ecx, [curr_len]
    cmp ecx, [target_len]
    jne p2_reset_counters

    ; match found
    mov ecx, [curr_start]   ; Start of word
    mov edx, [curr_len]     ; Length
    call print_string
    
    mov eax, 10           ; Print newline
    call print_char

p2_reset_counters:
    mov dword [curr_len], 0

p2_advance:
    cmp byte [esi], 0       ; End of string?
    je  p2_ret
    inc esi                 ; Skip delimiter
    jmp p2_loop

p2_ret:
    ret


; I/O Helpers

; Print String
print_string:
    push eax
    push ebx
    mov eax, 4
    mov ebx, 1
    int 0x80
    pop ebx
    pop eax
    ret

; Print Single Char
print_char:
    push eax
    push ebx
    push ecx
    push edx
    mov [num_buf], al
    mov eax, 4
    mov ebx, 1
    mov ecx, num_buf
    mov edx, 1
    int 0x80
    pop edx
    pop ecx
    pop ebx
    pop eax
    ret

; Print Number
print_number:
    pusha
    mov ecx, num_buf
    add ecx, 9
    mov byte [ecx], 0
    mov ebx, 10
    
pn_loop:
    dec ecx
    xor edx, edx
    div ebx
    add dl, '0'
    mov [ecx], dl
    test eax, eax
    jnz pn_loop
    
    mov edx, num_buf
    add edx, 9
    sub edx, ecx
    call print_string
    popa
    ret