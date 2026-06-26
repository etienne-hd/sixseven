#include "idt.h"
#include "cpu.h"

static struct Idt_Entry idt_table[256];
static struct IDTR idtr;

static void load_idt_entry(int isr_number, i32 func, i16 selector, u8 flags)
{
	idt_table[isr_number].offset_lowerbits = (u16)(func & 0xFFFF);
	idt_table[isr_number].offset_higherbits = (u16)((func >> 16) & 0xFFFF);
	idt_table[isr_number].selector = selector;
	idt_table[isr_number].flags = flags;
	idt_table[isr_number].zero = 0;
}

static void initialize_idt_pointer(void)
{
	idtr.limit = (u16)((sizeof(struct Idt_Entry) * 256) - 1);
	idtr.base = (i32)idt_table;
}

static void initialize_pic(void)
{
	/* ICW1 - begin initialization */
	outb(0x20, 0x11);
	outb(0xA0, 0x11);

	/* ICW2 - remap offset address of idt_table */
	/*
	* In x86 protected mode, we have to remap the PICs beyond 0x20 because
	* Intel have designated the first 32 interrupts as "reserved" for cpu exceptions
	*/
	outb(0x21, 0x20);
	outb(0xA1, 0x28);

	/* ICW3 - setup cascading */
	outb(0x21, 0x04);
	outb(0xA1, 0x02);

	/* ICW4 - environment info */
	outb(0x21, 0x01);
	outb(0xA1, 0x01);
	/* Initialization finished */

    outb(0x21, 0b11111100);
    outb(0xA1, 0xFF);
}

extern void timer_handler_stub(void);
extern void keyboard_handler_stub(void);

void idt_init(void)
{
	initialize_idt_pointer();
	load_idt_entry(0x20, (i32)timer_handler_stub, 0x08, 0x8E);
	load_idt_entry(0x21, (i32)keyboard_handler_stub, 0x08, 0x8E);
	idt_load((i32)&idtr);
	initialize_pic();
	asm_sti();
}