#include "gdt.h"
#include "idt.h"
#include "mman.h"
#include "display/vga.h"
#include "console.h"
#include "scheduler.h"
#include "timer.h"
#include "multiboot.h"

static void init_kernel_isr(void)
{
	irq_register_callback(IRQ_SYSTEM_TIMER, timer_handler);
}

static void test_scheduler(void)
{
	vga_put_string("Scheduler work!", VGA_PACK(VGA_LIGHT_RED, VGA_WHITE), 0);
}



void kmain(u32 mb_magic, struct multiboot_info *mbi)
{
	if (mb_magic == MULTIBOOT_BOOTLOADER_MAGIC)
		mb_info = mbi;

	phys_init();
	gdt_init();
	idt_init();
	init_kernel_isr();

	// TMP FOR EVALUATION
	schedule(10000, test_scheduler);

	vga_disable_cursor();
	vga_clear();
	console();
}