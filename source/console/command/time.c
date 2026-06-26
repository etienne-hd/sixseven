#include "console.h"
#include "display/vga.h"
#include "timer.h"
#include "libc.h"

void console_cmd_time(void)
{
	console_putstr("Tick: ", VGA_PACK(VGA_LIGHT_BLUE, VGA_BLACK));
	console_putstr(itoa(tick), VGA_PACK(VGA_LIGHT_BLUE, VGA_BLACK));
	console_putstr("\nSecond(s): ", VGA_PACK(VGA_LIGHT_BLUE, VGA_BLACK));
	console_putstr(itoa(timer_get_seconds()), VGA_PACK(VGA_LIGHT_BLUE, VGA_BLACK));
	console_putstr("\nMillisecond(s): ", VGA_PACK(VGA_LIGHT_BLUE, VGA_BLACK));
	console_putstr(itoa(timer_get_milliseconds()), VGA_PACK(VGA_LIGHT_BLUE, VGA_BLACK));
}