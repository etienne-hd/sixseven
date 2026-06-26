#include "libc.h"

void *memset(void *s, int c, u32 n)
{
	u32 i;

	i = 0;
	while (i < n)
		((char *)s)[i++] = c;
	return (s);
}