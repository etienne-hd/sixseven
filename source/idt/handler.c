#include "cpu.h"
#include "idt.h"
#include "syscall.h"
#include "exception.h"

void idt_common_handler(idt_event_t event, registers_t *regs, u32 error_code)
{
	// Exception
	if (event <= 31)
		kernel_panic(event, regs, error_code);
	// IRQ
	if (event < 48)
		irq_call((irq_event_t)event - 32);
	// Syscall
	else if (event == IDT_SYSCALL)
		syscall_handler(regs);
	outb(0x20, 0x20); // EOI
}