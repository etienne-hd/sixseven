#include "device/keyboard/keyboard.h"
#include "gdt.h"
#include "idt.h"
#include "display/vga.h"
#include "console.h"

void kmain(void)
{
	gdt_init();
	idt_init();
	vga_disable_cursor();
	vga_clear();
	console();
}