#include "types.h"
#include "timer.h"

u32 tick = 0;

inline u32 timer_get_seconds(void)
{
	return (tick / 18.2065);
}

inline u32 timer_get_milliseconds(void)
{
	return (tick / 0.182065);
}