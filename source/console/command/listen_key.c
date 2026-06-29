#include "console.h"
#include "cpu.h"
#include "display/vga.h"
#include "idt.h"
#include "libc.h"

static u8 is_running;
static u8 esc_count;

static void keyboard_handler(u32 keycode)
{
	if (keycode & 0b10000000)
	{
		if ((keycode & 0b01111111) == 1)
			esc_count++;
		else
			esc_count = 0;
		if (esc_count == 2)
		{
			is_running = 0;
			return ;
		}
		console_putstr("1", VGA_PACK(VGA_GREEN, VGA_BLACK));
	}
	else
		console_putstr("0", VGA_PACK(VGA_RED, VGA_BLACK));
	console_putchar(' ', 0);
	console_putchar(26, VGA_PACK(VGA_CYAN, VGA_BLACK));
	console_putchar(' ', 0);
	console_putstr(itoa(keycode & 0b01111111), VGA_PACK(VGA_WHITE, VGA_BLACK));
	console_putchar('\n', 0);
}

void console_cmd_listen_key(void)
{
	u16 event_id;

	event_id = isr_register_callback(IDT_IRQ_KEYBOARD, keyboard_handler);
	if (!IDT_CALLBACK_VALID(event_id))
	{
		console_putstr("Cannot register callback.\n", VGA_PACK(VGA_LIGHT_RED, VGA_WHITE));
		return ;
	}
	is_running = 1;
	while (is_running)
		cpu_hlt();
	isr_unregister_callback(event_id);
}