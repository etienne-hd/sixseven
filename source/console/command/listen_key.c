#include "console.h"
#include "cpu.h"
#include "device/keyboard/layout.h"
#include "display/vga.h"
#include "idt.h"
#include "libc.h"

static u8 is_running;
static u8 esc_count;
static u8 backspace_count;
static u8 keymaps[0b01111111];
static u32 listen_key_tick;

static void timer_handler(u32 _)
{
	listen_key_tick++;
}

static void keyboard_handler(u32 keycode)
{
	enum keyboard_keys key;
	static enum keyboard_keys last_key;

	console_putstr(itoa(listen_key_tick / 0.0182065), VGA_PACK(VGA_CYAN, VGA_BLACK));
	console_putstr(": ", VGA_PACK(VGA_CYAN, VGA_BLACK));
	key = console_layout(keycode & 0b01111111, last_key, keymaps);
	last_key = keycode & 0b01111111;
	keymaps[keycode & 0b01111111] = (keycode & 0b10000000) == 0;
	if (keycode & 0b10000000)
	{
		esc_count = key == KEY_ESCAPE ? esc_count + 1 : 0;
		backspace_count = key == KEY_BACKSPACE ? backspace_count + 1 : 0;
		console_putstr("1", VGA_PACK(VGA_GREEN, VGA_BLACK));
	}
	else
		console_putstr("0", VGA_PACK(VGA_RED, VGA_BLACK));
	console_putstr(",", VGA_PACK(VGA_CYAN, VGA_BLACK));
	console_putstr(itoa(keycode & 0b01111111), VGA_PACK(VGA_WHITE, VGA_BLACK));
	console_putchar(' ', 0);
	console_putstr("(", VGA_PACK(VGA_LIGHT_RED, VGA_BLACK));
	console_putstr(keyboard_key_name[key], VGA_PACK(VGA_LIGHT_RED, VGA_BLACK));
	console_putstr(")", VGA_PACK(VGA_LIGHT_RED, VGA_BLACK));
	console_putchar('\n', 0);

	if (esc_count == 2)
	{
		is_running = 0;
		esc_count = 0;
		return ;
	}
	else if (backspace_count == 2)
	{
		console_clear();
		backspace_count = 0;
		return ;
	}
}

static void listen_key_help(void)
{
	console_putstr("PRESS TWICE\n", VGA_PACK(VGA_GREEN, VGA_BLACK));
	console_putstr(keyboard_key_name[KEY_BACKSPACE], VGA_PACK(VGA_LIGHT_RED, VGA_BLACK));
	console_putstr(": clear screen\n", VGA_PACK(VGA_WHITE, VGA_BLACK));
	console_putstr(keyboard_key_name[KEY_ESCAPE], VGA_PACK(VGA_LIGHT_RED, VGA_BLACK));
	console_putstr(": quit\n", VGA_PACK(VGA_WHITE, VGA_BLACK));
}

void console_cmd_listen_key(void)
{
	u16 keyboard_event_id;
	u16 timer_event_id;

	keyboard_event_id = isr_register_callback(IDT_IRQ_KEYBOARD, keyboard_handler);
	if (!IDT_CALLBACK_VALID(keyboard_event_id))
	{
		console_putstr("Cannot register callback.\n", VGA_PACK(VGA_LIGHT_RED, VGA_WHITE));
		return ;
	}
	timer_event_id = isr_register_callback(IDT_IRQ_SYSTEM_TIMER, timer_handler);
	if (!IDT_CALLBACK_VALID(timer_event_id))
	{
		isr_unregister_callback(keyboard_event_id);
		console_putstr("Cannot register callback.\n", VGA_PACK(VGA_LIGHT_RED, VGA_WHITE));
		return ;
	}

	listen_key_help();
	listen_key_tick = 0;
	memset(keymaps, 0, sizeof(keymaps));
	is_running = 1;
	while (is_running)
		cpu_hlt();
	isr_unregister_callback(keyboard_event_id);
	isr_unregister_callback(timer_event_id);
}