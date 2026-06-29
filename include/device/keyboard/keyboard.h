#ifndef KEYBOARD_H
# define KEYBOARD_H
# include "utils/queue.h"
# include "idt.h"

extern t_queue keyboard_queue;
extern u8 keyboard_state[0b01111111];

u8 keyboard_get(void);
void keyboard_handler(enum idt_event event);

#endif