#include "console.h"
#include "cpu.h"

void console_cmd_shutdown(void)
{
	outw(0x604, 0x2000);
}