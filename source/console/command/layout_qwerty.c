#include "console.h"
#include "device/keyboard/layout.h"
#include "display/vga.h"

void console_cmd_layout_qwerty(void)
{
	console_layout = layout_qwerty;
	console_putstr("Keyboard layout changed to qwerty!\n", VGA_PACK(VGA_LIGHT_CYAN, VGA_BLACK));
}