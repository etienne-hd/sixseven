#ifndef IDT_H
# define IDT_H
# include "types.h"

struct idt_entry
{
	u16 offset_lowerbits;
	u16 selector;
	u8 zero;
	u8 flags;
	u16 offset_higherbits;
} __attribute__((packed));

struct idtr
{
	u16 limit;
	i32 base;
} __attribute__((packed));

void idt_init(void);
void idt_load(i32 ptr);

// handler
void idt_keyboard_handler(void);

#endif