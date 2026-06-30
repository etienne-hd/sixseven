#ifndef SYSCALL_H
# define SYSCALL_H
# include "register.h"

typedef enum
{
	SYSCALL_HELLO_WORLD
} syscall_t;

typedef void (*syscall_handler_t)(void);
extern syscall_handler_t syscall_handlers[];
void syscall_handler(registers_t *regs);

// syscall
void syscall_hello_world(void);

#endif