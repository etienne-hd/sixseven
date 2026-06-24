#include "libc.h"

uint32 strlen(const char *string)
{
	uint32 i = 0;

	while (string[i])
		i++;
	return (i);
}