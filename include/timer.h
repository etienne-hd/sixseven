#ifndef TIMER_H
# define TIMER_H
# include "types.h"

extern u32 tick;

u32 timer_get_seconds(void);
u32 timer_get_milliseconds(void);

#endif