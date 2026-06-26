#ifndef LIBC_H
# define LIBC_H
# include "types.h"

i32 strlen(const char *string);
const i8 *itoa(i32 value);
i32 strcmp(const char *s1, const char *s2);
void *memcpy(void *dest, const void *src, u32 n);
void *memset(void *s, int c, u32 n);

#endif