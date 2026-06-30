#include "console.h"
#include "scheduler.h"
#include "display/vga.h"
#include "libc.h"

void console_cmd_scheduler(void)
{
	u32 scheduled_task;

	scheduled_task = 0;
	for (u32 i = 0; i < SCHEDULE_MAX; i++)
	{
		if (schedules[i].handler)
		{
			console_putstr("0x", VGA_PACK(VGA_LIGHT_RED, VGA_BLACK));
			console_putstr(itoh((u32)schedules[i].handler), VGA_PACK(VGA_LIGHT_RED, VGA_BLACK));
			console_putstr(" in ", VGA_PACK(VGA_WHITE, VGA_BLACK));
			console_putstr(itoa((schedules[i].tick - scheduler_tick) / 0.0182065), VGA_PACK(VGA_YELLOW, VGA_BLACK));
			console_putstr("ms\n", VGA_PACK(VGA_YELLOW, VGA_BLACK));
			scheduled_task++;
		}
	}
	if (scheduled_task == 0)
		console_putstr("No task scheduled!\n", VGA_PACK(VGA_LIGHT_RED, VGA_BLACK));
}