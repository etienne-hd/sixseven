#include "cpu.h"
#include "idt.h"

void idt_common_handler(enum idt_event event)
{
	isr_call(event);
	outb(0x20, 0x20); // EOI
}