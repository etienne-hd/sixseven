#ifndef REGISTER_H
# define REGISTER_H
# include "types.h"

typedef struct
{
    u32 edi;
	u32 esi;
	u32 ebp;
	u32 esp;

    u32 ebx;
	u32 edx;
	u32 ecx;
	u32 eax;
} registers_t;

void register_clean(registers_t *reg);

#endif