#include "console.h"
#include "display/vga.h"

void console_cmd_help(void)
{
	console_putstr("help", VGA_PACK(VGA_BLACK, VGA_WHITE));
	console_putstr(" : show this help text\n", VGA_PACK(VGA_WHITE, VGA_BLACK));
	console_putstr("clear", VGA_PACK(VGA_BLACK, VGA_WHITE));
	console_putstr(" : clear the console screen\n", VGA_PACK(VGA_WHITE, VGA_BLACK));
	console_putstr("shutdown", VGA_PACK(VGA_BLACK, VGA_WHITE));
	console_putstr(" : shutdown computer\n", VGA_PACK(VGA_WHITE, VGA_BLACK));
	console_putstr("time", VGA_PACK(VGA_BLACK, VGA_WHITE));
	console_putstr(" : show timer value (tick, second(s) and more)\n", VGA_PACK(VGA_WHITE, VGA_BLACK));
	console_putstr("ascii", VGA_PACK(VGA_BLACK, VGA_WHITE));
	console_putstr(" : show ascii\n", VGA_PACK(VGA_WHITE, VGA_BLACK));
	console_putstr("stack", VGA_PACK(VGA_BLACK, VGA_WHITE));
	console_putstr(" : show stack\n", VGA_PACK(VGA_WHITE, VGA_BLACK));
	console_putstr("listen_key", VGA_PACK(VGA_BLACK, VGA_WHITE));
	console_putstr(" : debug keyboard raw keycode\n", VGA_PACK(VGA_WHITE, VGA_BLACK));
	console_putstr("layout [layout]", VGA_PACK(VGA_BLACK, VGA_WHITE));
	console_putstr(" : change keyboard layout\n", VGA_PACK(VGA_WHITE, VGA_BLACK));
	console_putstr("scheduler", VGA_PACK(VGA_BLACK, VGA_WHITE));
	console_putstr(" : show scheduled task\n", VGA_PACK(VGA_WHITE, VGA_BLACK));
	console_putstr("divide_zero", VGA_PACK(VGA_BLACK, VGA_WHITE));
	console_putstr(" : do a division by zero\n", VGA_PACK(VGA_WHITE, VGA_BLACK));
	console_putstr("syscall", VGA_PACK(VGA_BLACK, VGA_WHITE));
	console_putstr(" : do a system call\n", VGA_PACK(VGA_WHITE, VGA_BLACK));
}