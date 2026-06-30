#include "scheduler.h"
#include "display/vga.h"
#include "idt.h"

t_schedule schedules[MAX_SCHEDULE];
u32 scheduler_tick;
static u32 timer_event_id = 0b10000000;

static void schedule_timer_handler(u32 _)
{
	scheduler_tick++;
	for (u32 i = 0; i < MAX_SCHEDULE; i++)
	{
		if (schedules[i].handler && scheduler_tick >= schedules[i].tick)
		{
			schedules[i].handler();
			schedules[i].handler = 0;
		}
	}
}

i32 schedule(u32 ms, t_schedule_handler handler)
{
	if (!handler)
		return (-1);
	if (!IDT_CALLBACK_VALID(timer_event_id))
	{
		timer_event_id = isr_register_callback(IDT_IRQ_SYSTEM_TIMER, schedule_timer_handler);
		if (!IDT_CALLBACK_VALID(timer_event_id))
			return (-1);
	}
	for (u32 i = 0; i < MAX_SCHEDULE; i++)
	{
		if (schedules[i].handler == 0)
		{
			schedules[i].handler = handler;
			schedules[i].tick = scheduler_tick + (ms * 0.0182065);
			return (i);
		}
	}
	return (-1);
}

void schedule_cancel(i32 schedule_id)
{
	if (schedule_id < 0 || schedule_id >= MAX_SCHEDULE)
		return ;
	schedules[schedule_id].handler = 0;
}