#include "libc.h"

void *memcpy(void *dest, const void *src, u32 n)
{
	u32 i;

	if (!dest && !src)
		return (0);
	i = 0;
	while (i < n)
	{
		((char *)dest)[i] = ((char *)src)[i];
		i++;
	}
	return (dest);
}