#include "cpu.h"
#include "timer.h"

void idt_timer_handler(void)
{
	tick++;
	outb(0x20, 0x20); // EOI
}