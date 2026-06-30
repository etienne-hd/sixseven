#include "gdt.h"
#include "idt.h"
#include "display/vga.h"
#include "console.h"
#include "scheduler.h"
#include "timer.h"

static void init_kernel_isr(void)
{
	isr_register_callback(IDT_IRQ_SYSTEM_TIMER, timer_handler);
}

static void test_scheduler(void)
{
	vga_put_string("Scheduler work!", VGA_PACK(VGA_LIGHT_RED, VGA_WHITE), 0);
}

void kmain(void)
{
	gdt_init();
	idt_init();
	init_kernel_isr();

	// TMP FOR EVALUATION
	schedule(10000, test_scheduler);

	vga_disable_cursor();
	vga_clear();
	console();
}