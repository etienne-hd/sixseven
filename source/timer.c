#include "types.h"
#include "timer.h"

u32 tick = 0;
static u16 timer_event_id = 0b10000000;

void timer_handler(u32 value)
{
	tick++;
}

inline u32 timer_get_seconds(void)
{
	return (tick / 18.2065);
}

inline u32 timer_get_milliseconds(void)
{
	return (tick / 0.0182065);
}