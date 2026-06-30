#include "display/vga.h"
#include "syscall.h"

void syscall_hello_world(void)
{
	vga_put_string("Hello, Syscall!", VGA_PACK(VGA_WHITE, VGA_GREEN), 0);
}