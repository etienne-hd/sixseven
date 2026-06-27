#include "console.h"
#include "display/vga.h"
#include "libc.h"

void console_cmd_ascii(void)
{
	for (u8 i = 0; i <= 127; i++)
	{
		if (i != 0 && i % 8 == 0)
			console_putchar('\n', VGA_PACK(VGA_WHITE, VGA_BLACK));
		console_putstr(itoa(i), VGA_PACK(VGA_LIGHT_RED, VGA_BLACK));
		console_putstr(": ", VGA_PACK(VGA_RED, VGA_BLACK));
		for (u32 j = i == 0 ? 1 : i; j < 100; j *= 10)
			console_putchar(' ', VGA_PACK(VGA_WHITE, VGA_BLACK));
		console_putchar('"', VGA_PACK(VGA_RED, VGA_BLACK));
		if (i == '\n')
			console_putchar(' ', VGA_PACK(VGA_WHITE, VGA_BLACK));
		else
			console_putchar(i, VGA_PACK(VGA_WHITE, VGA_BLACK));
		console_putstr("\"", VGA_PACK(VGA_RED, VGA_BLACK));
		console_putchar(' ', VGA_PACK(VGA_WHITE, VGA_BLACK));
	}
}