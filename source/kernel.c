#include "cpu.h"
#include "idt.h"
#include "devices/keyboard/keyboard.h"
#include "devices/keyboard/layout/qwerty.h"
#include "display/vga.h"
#include "console.h"
#include "types.h"

void kmain(void)
{
	idt_init();
	vga_disable_cursor();
	vga_clear();
	console();
}