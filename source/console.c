#include "console.h"
#include "display/vga.h"
#include "cpu.h"

static void set_header(void)
{
	vga_put_string(".dP\"Y8 88 Yb  dP .dP\"Y8 888888 Yb    dP 888888 88b 88", VGA_PACK(VGA_LIGHT_GREEN, VGA_BLACK), VGA_POS(2, 1));
	vga_put_string("`Ybo.\" 88  YbdP  `Ybo.\" 88__    Yb  dP  88__   88Yb88", VGA_PACK(VGA_LIGHT_GREEN, VGA_BLACK), VGA_POS(2, 2));
	vga_put_string("o.`Y8b 88  dPYb  o.`Y8b 88\"\"     YbdP   88\"\"   88 Y88", VGA_PACK(VGA_LIGHT_GREEN, VGA_BLACK), VGA_POS(2, 3));
	vga_put_string("8bodP' 88 dP  Yb 8bodP' 888888    YP    888888 88  Y8", VGA_PACK(VGA_LIGHT_GREEN, VGA_BLACK), VGA_POS(2, 4));
}

void console(void)
{
	u32 pos[2] = {1, 6};
	
	set_header();
	vga_put_string("> ", VGA_PACK(VGA_LIGHT_RED, VGA_BLACK), VGA_POS(pos[0], pos[1]));
	vga_set_cursor(VGA_POS(pos[0] + 1, pos[1]));
	vga_enable_cursor(13, 14);
	while (1)
	{
		asm_hlt();
	}
}