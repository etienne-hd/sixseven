#include "idt.h"
#include "cpu.h"

void idt_keyboard_handler(void)
{
	// uint8 scancode = inb(0x60);
	outb(0x20, 0x20); // EOI
}