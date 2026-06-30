#include "console.h"
#include "display/vga.h"
#include "libc.h"

void console(void)
{
	const char *commands[] = {
		"help",
		"clear",
		"shutdown",
		"time",
		"stack",
		"ascii",
		"listen_key",
		"layout qwerty",
		"layout azerty",
		"scheduler",
		"divide_zero",
		"syscall"
	};
	void (*commands_handler[])(void) = {
		console_cmd_help,
		console_cmd_clear,
		console_cmd_shutdown,
		console_cmd_time,
		console_cmd_stack,
		console_cmd_ascii,
		console_cmd_listen_key,
		console_cmd_layout_qwerty,
		console_cmd_layout_azerty,
		console_cmd_scheduler,
		console_cmd_divide_zero,
		console_cmd_syscall
	};
	const char *input;

	if (console_keyboard_register())
		return ;
	console_clear();
	console_show_header();
	while (1)
	{
		console_prompt();
		input = console_get_input();
		if (!input || input[0] == 0)
			continue;
		console_putchar('\n', VGA_PACK(VGA_WHITE, VGA_BLACK));
		for (u32 i = 0; i < sizeof(commands) / sizeof(char *); i++)
		{
			if (strcmp(commands[i], input) == 0)
			{
				console_keyboard_unregister();
				commands_handler[i]();
				if (console_keyboard_register())
					return ;
				goto for_end;
			}
		}
		console_putstr("Command not found!", VGA_PACK(VGA_LIGHT_RED, VGA_BLACK));
		console_putstr(" (help to see available commands)", VGA_PACK(VGA_RED, VGA_BLACK));
	for_end:
	}
}