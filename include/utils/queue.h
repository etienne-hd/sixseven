#ifndef QUEUE_H
# define QUEUE_H
# include "types.h"

# define QUEUE_SIZE 255

typedef struct s_queue
{
	u32 buffer[QUEUE_SIZE];
	u8 cursor;
	u8 end;
} t_queue;

void queue_push(t_queue *queue, u32 value);
u32 queue_pull(t_queue *queue);
u8 queue_size(t_queue *queue);

#endif