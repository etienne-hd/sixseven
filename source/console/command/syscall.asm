global console_cmd_syscall
console_cmd_syscall:
    mov eax, 0
    int 0x80 
    ret