#include "display/vga.h"
#include "syscall.h"
#include "register.h"
#include "libc.h"

syscall_handler_t syscall_handlers[] = {
	[SYSCALL_HELLO_WORLD] = syscall_hello_world
};

void syscall_handler(registers_t *regs)
{
	syscall_handlers[regs->eax]();
}