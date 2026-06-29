#include "device/keyboard/keyboard.h"
#include "cpu.h"
#include "idt.h"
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

void keyboard_handler(enum idt_event event)
{
	u8 scancode = inb(0x60);
	keyboard_state[scancode & 0b01111111] = scancode < 0x80;
	queue_push(&keyboard_queue, scancode); 
}