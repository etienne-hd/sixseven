#include "device/keyboard/layout.h"
#include "display/vga.h"
#include "utils/queue.h"
#include "cpu.h"
#include "idt.h"

t_queue console_keyboard;
static u16 keyboard_callback_event_id = 0b10000000;
static u8 keymaps[0b01111111];
static enum keyboard_keys (*layout)(u8, u8 *) = layout_qwerty;

static void console_keyboard_handler(enum idt_event event)
{
	u8 keycode;
	enum keyboard_keys key;

	keycode = inb(0x60);
	keymaps[keycode & 0b01111111] = (keycode & 0b10000000) == 0;
	if ((keycode & 0b10000000) == 0)
	{
		key = layout(keycode, keymaps);
		if (key)
			queue_push(&console_keyboard, key);
	}
}

i8 console_keyboard_register(void)
{
	keyboard_callback_event_id = isr_register_callback(IDT_IRQ_KEYBOARD, console_keyboard_handler);
	return (!(IDT_CALLBACK_VALID(keyboard_callback_event_id)));
}

void console_keyboard_unregister(void)
{
	if (IDT_CALLBACK_VALID(keyboard_callback_event_id))
	{
		isr_unregister_callback(keyboard_callback_event_id);
		keyboard_callback_event_id = 0b1000000;
	}
}

enum keyboard_keys console_keyboard_get(void)
{
	if (queue_size(&console_keyboard) == 0)
		return (0);
	return(queue_pull(&console_keyboard));
}