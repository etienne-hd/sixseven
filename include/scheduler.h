#ifndef SCHEDULER_H
# define SCHEDULER_H
# include "types.h"
# define MAX_SCHEDULE 32

typedef void (*t_schedule_handler)(void);
typedef struct s_schedule
{
	t_schedule_handler	handler;
	u32					tick;
} t_schedule;

extern t_schedule schedules[MAX_SCHEDULE];
extern u32 scheduler_tick;

i32 schedule(u32 ms, t_schedule_handler handler);
void schedule_cancel(i32 schedule_id);

#endif