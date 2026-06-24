#ifndef CPU_H
# define CPU_H
# include "types.h"

u8 inb(u16 port);
void outb(u16 port, u8 value);
void asm_sti(void);
void asm_hlt(void);

#endif