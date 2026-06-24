#ifndef QUEUE_H
# define QUEUE_H
# include "types.h"

# define QUEUE_SIZE 255

typedef struct s_queue
{
	uint8 buffer[QUEUE_SIZE];
	uint8 cursor;
	uint8 end;
} t_queue;

void queue_push(t_queue *queue, uint8 value);
uint8 queue_pull(t_queue *queue);
uint8 queue_size(t_queue *queue);

#endif