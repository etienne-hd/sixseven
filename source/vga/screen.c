#include "vga.h"

static uint16_t *VGA_BUFFER = (uint16_t *)0xB8000;

inline uint8_t vga_pack(uint8_t foreground, uint8_t background)
{
	return (((background & 0x0F) << 4) | (foreground & 0x0F));
}

void vga_put_string(const char *string, uint8_t color, uint32_t position)
{
	for (uint32_t i = 0; string[i]; i++)
		VGA_BUFFER[i + position] = color << 8 | string[i];
};

void vga_clear(void)
{
	for (uint32_t i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++)
		VGA_BUFFER[i] = vga_pack(VGA_WHITE, VGA_BLACK) << 8 | ' ';
}
