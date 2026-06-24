#ifndef IDT_H
# define IDT_H
# include "types.h"

struct Idt_Entry
{
	uint16 offset_lowerbits;
	uint16 selector;
	uint8 zero;
	uint8 flags;
	uint16 offset_higherbits;
} __attribute__((packed));

struct IDTR
{
	uint16 limit;
	uint32 base;
} __attribute__((packed));

void idt_init(void);
void idt_load(uint32 ptr);

// handler
void idt_keyboard_handler(void);

#endif