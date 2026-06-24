#ifndef CPU_H
# define CPU_H
# include "types.h"

uint8 inb(uint16 port);
void outb(uint16 port, uint8 value);
void asm_sti(void);
void asm_hlt(void);

#endif