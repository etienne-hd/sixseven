#include "vga.h"

void kmain(void)
{
	vga_disable_cursor();
	vga_clear();
	vga_put_string("Hello, World!", vga_pack(VGA_WHITE, VGA_BLACK), VGA_POS(0, 0));
	while (1) {}
}