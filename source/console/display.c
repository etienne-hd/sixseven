#include "console.h"
#include "cpu.h"
#include "device/keyboard/keyboard.h"
#include "device/keyboard/layout/qwerty.h"
#include "display/vga.h"
#include "libc.h"

static u32 pos[2];

static void console_scroll(void)
{
	memcpy(VGA_BUFFER, VGA_BUFFER + VGA_WIDTH, (VGA_HEIGHT - 1) * VGA_WIDTH * 2);
	memset(VGA_BUFFER + (VGA_WIDTH * (VGA_HEIGHT - 1)), 0, VGA_WIDTH * 2);
	pos[0] = 0;
}

inline void console_putchar(char c, u8 color)
{
	if (c == '\n')
	{
		if (pos[1] + 1 >= VGA_HEIGHT)
			console_scroll();
		else 
		{
			pos[1]++;
			pos[0] = 0;
		}
	}
	else
	{
		vga_put_char(c, color, VGA_POS(pos[0], pos[1]));
		if ((pos[0] + 1) % VGA_WIDTH == 0)
		{
			if (pos[1] + 1 >= VGA_HEIGHT)
				console_scroll();
			else
			{
				pos[0] = 0;
				pos[1]++;
			}
		}
		else
			pos[0]++;
	}
}

void console_putstr(const char *s, u8 color)
{
	for (u32 i = 0; s[i]; i++)
		console_putchar(s[i], color);
}

const char *console_get_input(void)
{
	static char input[INPUT_SIZE];
	u32 i;
	u8 keycode;
	u8 c;

	i = 0;
	vga_enable_cursor(13, 14);
	vga_set_cursor(VGA_POS(pos[0], pos[1]));
	while (i < INPUT_SIZE - 1)
	{
		while (queue_size(&keyboard_queue) != 0 && i < INPUT_SIZE - 1)
		{
			keycode = keyboard_get();
			if ((c = layout_qwerty(keycode))) {
				console_putchar(c, VGA_PACK(VGA_WHITE, VGA_BLACK));
				input[i++] = c;
			} else if (keycode == KEY_BACKSPACE && i != 0)
			{
				if (pos[0] == 0)
				{
					pos[0] = VGA_WIDTH - 1;
					pos[1]--;
				}
				else
					pos[0] -= 1;
				vga_put_char(0, 0, VGA_POS(pos[0], pos[1]));
				i--;
			} else if (keycode == KEY_ENTER)
				goto loop_end;
			vga_set_cursor(VGA_POS(pos[0], pos[1]));
		}
		vga_put_char(0, VGA_PACK(VGA_WHITE, VGA_BLACK), VGA_POS(pos[0], pos[1]));
		cpu_hlt();
	}

loop_end:
	input[i] = 0;
	vga_disable_cursor();
	return (input);
}

void console_prompt(void)
{
	if (pos[0] != 0)
		console_putstr("\n>", VGA_PACK(VGA_LIGHT_RED, VGA_BLACK));
	else
		console_putstr(">", VGA_PACK(VGA_LIGHT_RED, VGA_BLACK));
	console_putstr(" ", VGA_PACK(VGA_WHITE, VGA_BLACK));
}

void console_clear(void)
{
	pos[0] = 0;
	pos[1] = 0;
	vga_clear();
	console_putstr(".dP\"Y8 88 Yb  dP .dP\"Y8 888888 Yb    dP 888888 88b 88\n", VGA_PACK(VGA_LIGHT_GREEN, VGA_BLACK));
	console_putstr("`Ybo.\" 88  YbdP  `Ybo.\" 88__    Yb  dP  88__   88Yb88\n", VGA_PACK(VGA_LIGHT_GREEN, VGA_BLACK));
	console_putstr("o.`Y8b 88  dPYb  o.`Y8b 88\"\"     YbdP   88\"\"   88 Y88\n", VGA_PACK(VGA_LIGHT_GREEN, VGA_BLACK));
	console_putstr("8bodP' 88 dP  Yb 8bodP' 888888    YP    888888 88  Y8\n\n", VGA_PACK(VGA_LIGHT_GREEN, VGA_BLACK));
}