#include "console.h"
#include "device/keyboard/layout/qwerty.h"
#include "display/vga.h"
#include "libc.h"

u32 console_pos[2];

static void console_scroll(void)
{
	memcpy(VGA_BUFFER, VGA_BUFFER + VGA_WIDTH, (VGA_HEIGHT - 1) * VGA_WIDTH * 2);
	memset(VGA_BUFFER + (VGA_WIDTH * (VGA_HEIGHT - 1)), 0, VGA_WIDTH * 2);
	console_pos[0] = 0;
}

inline void console_putchar(char c, u8 color)
{
	if (c == '\n')
	{
		if (console_pos[1] + 1 >= VGA_HEIGHT)
			console_scroll();
		else 
		{
			console_pos[1]++;
			console_pos[0] = 0;
		}
	}
	else
	{
		vga_put_char(c, color, VGA_POS(console_pos[0], console_pos[1]));
		if ((console_pos[0] + 1) % VGA_WIDTH == 0)
		{
			if (console_pos[1] + 1 >= VGA_HEIGHT)
				console_scroll();
			else
			{
				console_pos[0] = 0;
				console_pos[1]++;
			}
		}
		else
			console_pos[0]++;
	}
}

void console_putstr(const char *s, u8 color)
{
	for (u32 i = 0; s[i]; i++)
		console_putchar(s[i], color);
}

void console_prompt(void)
{
	if (console_pos[0] != 0)
		console_putstr("\n>", VGA_PACK(VGA_LIGHT_RED, VGA_BLACK));
	else
		console_putstr(">", VGA_PACK(VGA_LIGHT_RED, VGA_BLACK));
	console_putstr(" ", VGA_PACK(VGA_WHITE, VGA_BLACK));
}

void console_clear(void)
{
	console_pos[0] = 0;
	console_pos[1] = 0;
	vga_clear();
	console_putstr(".dP\"Y8 88 Yb  dP .dP\"Y8 888888 Yb    dP 888888 88b 88\n", VGA_PACK(VGA_LIGHT_GREEN, VGA_BLACK));
	console_putstr("`Ybo.\" 88  YbdP  `Ybo.\" 88__    Yb  dP  88__   88Yb88\n", VGA_PACK(VGA_LIGHT_GREEN, VGA_BLACK));
	console_putstr("o.`Y8b 88  dPYb  o.`Y8b 88\"\"     YbdP   88\"\"   88 Y88\n", VGA_PACK(VGA_LIGHT_GREEN, VGA_BLACK));
	console_putstr("8bodP' 88 dP  Yb 8bodP' 888888    YP    888888 88  Y8\n\n", VGA_PACK(VGA_LIGHT_GREEN, VGA_BLACK));
}