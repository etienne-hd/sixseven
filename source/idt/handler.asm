extern idt_common_handler

%macro IDT_STUB 1
global idt%1_stub
idt%1_stub:
    pusha

    push dword 0    ; no cpu error
    push esp        ; registers_t *
    push dword %1   ; IDT Number

    call idt_common_handler

    add esp, 12

    popa
    iretd
%endmacro

%macro IDT_STUB_ERR 1
global idt%1_stub
idt%1_stub:
    pop eax

    pusha

    push eax        ; cpu error
    push esp        ; registers_t *
    push dword %1   ; IDT Number

    call idt_common_handler

    add esp, 12

    popa
    iretd
%endmacro

IDT_STUB 0       ; Divide Error
IDT_STUB 1       ; Debug Exception
IDT_STUB 2       ; NMI Interrupt
IDT_STUB 3       ; Breakpoint
IDT_STUB 4       ; Overflow
IDT_STUB 5       ; Bound Range Exceeded
IDT_STUB 6       ; Invalid Opcode
IDT_STUB 7       ; Device Not Available
IDT_STUB_ERR 8   ; Double Fault
IDT_STUB 9       ; Coprocessor Segment Overrun (legacy)
IDT_STUB_ERR 10  ; Invalid TSS
IDT_STUB_ERR 11  ; Segment Not Present
IDT_STUB_ERR 12  ; Stack-Segment Fault
IDT_STUB_ERR 13  ; General Protection Fault
IDT_STUB_ERR 14  ; Page Fault
IDT_STUB 15
IDT_STUB 16      ; Floating Point Error
IDT_STUB_ERR 17  ; Alignment Check
IDT_STUB 18      ; Machine Check
IDT_STUB 19      ; Floating Point Exception
IDT_STUB 20      ; Virtualization Exception
IDT_STUB_ERR 21  ; Control Protection Exception
IDT_STUB 22
IDT_STUB 23
IDT_STUB 24
IDT_STUB 25
IDT_STUB 26
IDT_STUB 27
IDT_STUB 28      ; Hypervisor Injection Exception
IDT_STUB_ERR 29  ; VMM Communication Exception
IDT_STUB_ERR 30  ; Security Exception
IDT_STUB 31

; IRQ
IDT_STUB 32 ; timer
IDT_STUB 33 ; keyboard

; SYSCALL
IDT_STUB 48