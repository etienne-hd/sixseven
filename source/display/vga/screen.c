#include "display/vga.h"

static u16 *VGA_BUFFER = (u16 *)0xB8000;

inline u8 vga_pack(u8 foreground, u8 background)
{
	return (((background & 0x0F) << 4) | (foreground & 0x0F));
}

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
	for (i32 i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++)
		VGA_BUFFER[i] = vga_pack(VGA_WHITE, VGA_BLACK) << 8 | ' ';
}
