#include "display/vga.h"

static uint16 *VGA_BUFFER = (uint16 *)0xB8000;

inline uint8 vga_pack(uint8 foreground, uint8 background)
{
	return (((background & 0x0F) << 4) | (foreground & 0x0F));
}

void vga_put_char(char c, uint8 color, uint32 position)
{
	VGA_BUFFER[position] = color << 8 | c;
};

void vga_put_string(const char *string, uint8 color, uint32 position)
{
	for (uint32 i = 0; string[i]; i++)
		VGA_BUFFER[i + position] = color << 8 | string[i];
};

void vga_clear(void)
{
	for (uint32 i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++)
		VGA_BUFFER[i] = vga_pack(VGA_WHITE, VGA_BLACK) << 8 | ' ';
}
