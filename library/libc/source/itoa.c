#include "libc.h"

const int8 *itoa(int32 value)
{
	static int8 buffer[12];
	uint8 is_neg = value < 0;
	uint8 i = sizeof(buffer) / sizeof(uint8) - 2;

	if (is_neg)
		value *= -1;
	if (value == 0)
		buffer[i] = '0';
	while (value != 0)
	{
		buffer[i] = value % 10 + '0';
		value /= 10;
		if (value != 0)
			i--;
	}
	if (is_neg)
	{
		i--;
		buffer[i] = '-';
	}
	return (&buffer[i]);
}