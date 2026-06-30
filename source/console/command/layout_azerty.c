#include "console.h"
#include "device/keyboard/layout.h"
#include "display/vga.h"

void console_cmd_layout_azerty(void)
{
	console_layout = layout_azerty;
	console_putstr("Keyboard layout changed to azerty!\n", VGA_PACK(VGA_LIGHT_CYAN, VGA_BLACK));
}