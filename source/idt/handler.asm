extern idt_common_handler

%macro IRQ_STUB 2
global irq%1_stub
irq%1_stub:
    pusha

    push esp        ; struct registers *
    push dword %2   ; numéro IRQ

    call idt_common_handler

    add esp, 8

    popa
    iretd
%endmacro

IRQ_STUB 0, 32 ; timer
IRQ_STUB 1, 33 ; keyboard