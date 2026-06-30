extern idt_common_handler

%macro IDT_STUB 1
global idt%1_stub
idt%1_stub:
    pusha

    push esp        ; registers_t *
    push dword %1   ; IDT Number

    call idt_common_handler

    add esp, 8

    popa
    iretd
%endmacro

; Exception
IDT_STUB 0 ; divide error

; IRQ
IDT_STUB 32 ; timer
IDT_STUB 33 ; keyboard