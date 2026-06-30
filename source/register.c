#include "register.h"
#include "libc.h"

inline void register_clean(registers_t *reg)
{
	memset(reg, 0, sizeof(registers_t));
}