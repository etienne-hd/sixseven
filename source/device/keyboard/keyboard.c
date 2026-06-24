#include "devices/keyboard/keyboard.h"
#include "utils/queue.h"
#include "types.h"

t_queue keyboard_queue;
u8 keyboard_state[0b01111111];

u8 keyboard_get(void)
{
	if (queue_size(&keyboard_queue) == 0)
		return (0);
	return(queue_pull(&keyboard_queue));
}