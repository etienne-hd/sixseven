global outb
outb:
    mov dx, [esp + 4]   ; port
    mov al, [esp + 8]   ; value
    out dx, al
    ret

global inb
inb:
    mov dx, [esp + 4]
    xor eax, eax
    in al, dx
    ret

global outw
outw:
    mov dx, [esp + 4]   ; port
    mov ax, [esp + 8]   ; value
    out dx, ax
    ret

global inw
inw:
    mov dx, [esp + 4]
    xor eax, eax
    in ax, dx
    ret

global cpu_sti
cpu_sti:
    sti
    ret

global cpu_hlt
cpu_hlt:
    hlt
    ret