#include "idt.h"
#include "cpu.h"
#include "utils/queue.h"
#include "devices/keyboard/keyboard.h"

void idt_keyboard_handler(void)
{
	u8 scancode = inb(0x60);
	keyboard_state[scancode & 0b01111111] = scancode < 0x80;
	queue_push(&keyboard_queue, scancode); 
	outb(0x20, 0x20); // EOI
}