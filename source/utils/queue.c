#include "queue.h"

void queue_push(t_queue *queue, uint8 value)
{
	queue->buffer[queue->end] = value;
	queue->end = (queue->end + 1) % QUEUE_SIZE;
	if (queue->end == queue->cursor)
		queue->cursor = (queue->cursor + 1) % QUEUE_SIZE;
}

uint8 queue_pull(t_queue *queue)
{
	uint8 value;

	value = queue->buffer[queue->cursor];
	queue->cursor = (queue->cursor + 1) % QUEUE_SIZE;
	return (value);
}

inline uint8 queue_size(t_queue *queue)
{
	return (queue->end >= queue->cursor ? queue->end - queue->cursor : queue->end + QUEUE_SIZE - queue->cursor);
}