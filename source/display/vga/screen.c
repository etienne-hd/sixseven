#include "display/vga.h"
#include "libc.h"

u16 *VGA_BUFFER = (u16 *)0xB8000;

void vga_put_char(char c, u8 color, i32 position)
{
	VGA_BUFFER[position] = color << 8 | c;
};

void vga_put_string(const char *string, u8 color, i32 position)
{
	for (i32 i = 0; string[i]; i++)
		VGA_BUFFER[i + position] = color << 8 | string[i];
};

void vga_clear(void)
{
	memset(VGA_BUFFER, 0, VGA_WIDTH * VGA_HEIGHT * 2);
}

void	vga_fill(char c, u8 color)
{
	for (i32 i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++)
		VGA_BUFFER[i] = color << 8 | c;
}
