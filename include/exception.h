#ifndef EXCEPTION_H
# define EXCEPTION_H
# include "idt.h"
#include "register.h"

void kernel_panic(idt_event_t exception, registers_t *regs, u32 error_code);

#endif