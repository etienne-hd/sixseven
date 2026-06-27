#include "console.h"
#include "cpu.h"
#include "device/keyboard/layout/qwerty.h"
#include "display/vga.h"
#include "timer.h"
#include "device/keyboard/keyboard.h"

void console_cmd_sixseven(void)
{
	u32 current_tick = 0;
	u8 color;
	u8 keycode;

	while (1)
	{
		if (tick % 4 != 0)
			cpu_hlt();
		else
		{
			current_tick = tick;
			u8 fg = 0, bg = 0;
			for (u32 i = 0; fg == bg; i++)
			{
				fg = (tick / 4 + i) % 16;
				bg = (tick / 4 + i * 7) % 16;
			}
			color = VGA_PACK(fg, bg);
			vga_put_string(".dP\"Y8 88 Yb  dP .dP\"Y8 888888 Yb    dP 888888 88b 88", color, VGA_POS(0, 0));
			vga_put_string("`Ybo.\" 88  YbdP  `Ybo.\" 88__    Yb  dP  88__   88Yb88", color, VGA_POS(0, 1));
			vga_put_string("o.`Y8b 88  dPYb  o.`Y8b 88\"\"     YbdP   88\"\"   88 Y88", color, VGA_POS(0, 2));
			vga_put_string("8bodP' 88 dP  Yb 8bodP' 888888    YP    888888 88  Y8", color, VGA_POS(0, 3));
		}
		while (queue_size(&keyboard_queue))
		{
			keycode = keyboard_get();
			if (keycode == KEY_ESC)
				goto loop_end;
		}
	}
	loop_end:
}