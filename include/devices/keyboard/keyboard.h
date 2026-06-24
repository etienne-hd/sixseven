#ifndef KEYBOARD_H
# define KEYBOARD_H
# include "queue.h"

extern t_queue keyboard_queue;
extern uint8 keyboard_state[0b01111111];

uint8 keyboard_get(void);

#endif