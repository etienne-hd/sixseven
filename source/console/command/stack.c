#include "console.h"
#include "display/vga.h"
#include "libc.h"

inline void console_cmd_stack(void)
{
    u32 *sp;

    asm volatile("mov %%esp, %0" : "=r"(sp));

    for (int i = 0; i < (VGA_HEIGHT - 2) * 3; i++)
    {
		if (i % 3 == 0)
		{
			if (i != 0)
				console_putstr("\n", VGA_PACK(VGA_WHITE, VGA_BLACK));
		}
		else
			console_putstr("  ", VGA_PACK(VGA_CYAN, VGA_BLACK));
		console_putstr("0x", VGA_PACK(VGA_LIGHT_RED, VGA_BLACK));
		console_putstr(itoh((u32)sp), VGA_PACK(VGA_LIGHT_RED, VGA_BLACK));
		console_putchar(' ', VGA_PACK(VGA_RED, VGA_BLACK));
		console_putchar(26, VGA_PACK(VGA_RED, VGA_BLACK));
		console_putstr(" 0x", VGA_PACK(VGA_WHITE, VGA_BLACK));
		console_putstr(itoh(*sp), VGA_PACK(VGA_WHITE, VGA_BLACK));

        sp++;
    }
}