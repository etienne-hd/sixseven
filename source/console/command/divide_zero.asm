global console_cmd_divide_zero
console_cmd_divide_zero:
    mov eax, 10
    mov ebx, 0

    div ebx 
    ret