#include "gdt.h"
#include "idt.h"
#include "display/vga.h"
#include "console.h"
#include "timer.h"

static void init_kernel_isr(void)
{
	isr_register_callback(IDT_IRQ_SYSTEM_TIMER, timer_handler);
}

void kmain(void)
{
	gdt_init();
	idt_init();
	init_kernel_isr();
	vga_disable_cursor();
	vga_clear();
	console();
}