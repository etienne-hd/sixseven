#include "libc.h"

const i8 *itoh(u32 value)
{
	static i8 buffer[10];
	i8 i = sizeof(buffer) / sizeof(u8) - 2;

	if (value == 0)
		buffer[(u8)i] = '0';
	while (i >= 0)
	{
		buffer[(u8)i] = "0123456789abcdef"[value % 16];
		value /= 16;
		i--;
	}
	return (buffer);
}