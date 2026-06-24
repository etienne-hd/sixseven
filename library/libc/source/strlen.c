#include "libc.h"

i32 strlen(const char *string)
{
	i32 i = 0;

	while (string[i])
		i++;
	return (i);
}