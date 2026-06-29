#include "console.h"
#include "cpu.h"
#include "device/keyboard/layout/qwerty.h"
#include "display/vga.h"
#include "idt.h"
#include "utils/queue.h"

static t_queue keyboard_queue;

static void keyboard_handler(enum idt_event event)
{
	queue_push(&keyboard_queue, inb(0x60));
}

static u8 keyboard_get(void)
{
	if (queue_size(&keyboard_queue) == 0)
		return (0);
	return(queue_pull(&keyboard_queue));
}

const char *console_get_input(void)
{
	static char input[INPUT_SIZE];
	u32 i;
	u8 keycode;
	u8 c;
	u16 event_id;

	keyboard_queue.cursor = 0;
	keyboard_queue.end = 0;
	event_id = isr_register_callback(IDT_IRQ_KEYBOARD, keyboard_handler);
	if (!IDT_CALLBACK_VALID(event_id))
		return (0);
	i = 0;
	vga_enable_cursor(13, 14);
	vga_set_cursor(VGA_POS(console_pos[0], console_pos[1]));
	while (i < INPUT_SIZE - 1)
	{
		while (queue_size(&keyboard_queue) != 0 && i < INPUT_SIZE - 1)
		{
			keycode = keyboard_get();
			if ((c = layout_qwerty(keycode))) {
				console_putchar(c, VGA_PACK(VGA_WHITE, VGA_BLACK));
				input[i++] = c;
			} else if (keycode == KEY_BACKSPACE && i != 0)
			{
				if (console_pos[0] == 0)
				{
					console_pos[0] = VGA_WIDTH - 1;
					console_pos[1]--;
				}
				else
					console_pos[0] -= 1;
				vga_put_char(0, 0, VGA_POS(console_pos[0], console_pos[1]));
				i--;
			} else if (keycode == KEY_ENTER)
				goto loop_end;
			vga_set_cursor(VGA_POS(console_pos[0], console_pos[1]));
		}
		vga_put_char(0, VGA_PACK(VGA_WHITE, VGA_BLACK), VGA_POS(console_pos[0], console_pos[1]));
		cpu_hlt();
	}

loop_end:
	isr_unregister_callback(event_id);
	input[i] = 0;
	vga_disable_cursor();
	return (input);
}