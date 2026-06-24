#include "cpu.h"
#include "display/vga.h"

void vga_set_cursor(uint32 position)
{
	outb(0x3D4, 0x0F);
	outb(0x3D5, (uint8)(position & 0xFF));
	outb(0x3D4, 0x0E);
	outb(0x3D5, (uint8)((position >> 8) & 0xFF));
}

uint16 vga_get_cursor(void)
{
	uint16 pos = 0;

	outb(0x3D4, 0x0F);
	pos |= inb(0x3D5);
	outb (0x3D4, 0x0E);
	pos |= ((uint16)inb(0x3D5)) << 8;
	return pos;
}

void vga_enable_cursor(uint8 cursor_start, uint8 cursor_end)
{
	outb(0x3D4, 0x0A);
	outb(0x3D5, (inb(0x3D5) & 0xC0) | cursor_start);

	outb(0x3D4, 0x0B);
	outb(0x3D5, (inb(0x3D5) & 0xE0) | cursor_end);
}

void vga_disable_cursor(void)
{
	outb(0x3D4, 0x0A);
	outb(0x3D5, 0x20);
}