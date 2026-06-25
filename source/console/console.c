#include "console.h"
#include "cpu.h"


void console(void)
{
	const char *input;

	console_clear();
	while (1)
	{
		console_prompt();
		input = console_get_input();
	}
}