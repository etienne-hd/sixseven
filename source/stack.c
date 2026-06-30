#include "stack.h"

void stack_save(u32 esp, u32 *stack_dump, u32 n)
{
	u32 *stack;

	stack = (u32 *)esp;
	for (u32 i = 0; i < n; i++)
		stack_dump[i] = stack[i];
}