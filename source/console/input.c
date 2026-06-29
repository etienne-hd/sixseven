#include "console.h"
#include "cpu.h"
#include "device/keyboard/layout.h"
#include "display/vga.h"
#include "idt.h"
#include "utils/queue.h"

const char *console_get_input(void)
{
	static char input[INPUT_SIZE];
	u32 i;
	enum keyboard_keys key;
	u8 c;
	u16 event_id;

	i = 0;
	vga_enable_cursor(13, 14);
	vga_set_cursor(VGA_POS(console_pos[0], console_pos[1]));
	while (i < INPUT_SIZE - 1)
	{
		while (queue_size(&console_keyboard) != 0 && i < INPUT_SIZE - 1)
		{
			key = console_keyboard_get();
			if ((c = layout_translate(key))) {
				console_putchar(c, VGA_PACK(VGA_WHITE, VGA_BLACK));
				input[i++] = c;
			} else if (key == KEY_BACKSPACE && i != 0)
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
			} else if (key == KEY_ENTER)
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