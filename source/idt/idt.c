#include "idt.h"
#include "cpu.h"

static struct idt_entry idt_table[IDT_SIZE];
static struct idtr idtr;
const char *idt_event_name[] = {
	[IDT_DIVIDE_ERROR]						= "DIVIDE_ERROR",
	[IDT_DEBUG_EXCEPTION]					= "DEBUG_EXCEPTION",
	[IDT_NMI_INTERRUPT]						= "NMI_INTERRUPT",
	[IDT_BREAKPOINT]						= "BREAKPOINT",
	[IDT_OVERFLOW]							= "OVERFLOW",
	[IDT_BOUND_RANGE_EXCEEDED]				= "BOUND_RANGE_EXCEEDED",
	[IDT_INVALID_OPCODE]					= "INVALID_OPCODE",
	[IDT_DEVICE_NOT_AVAILABLE]				= "DEVICE_NOT_AVAILABLE",
	[IDT_DOUBLE_FAULT]						= "DOUBLE_FAULT",
	[IDT_COPROCESSOR]						= "COPROCESSOR",
	[IDT_INVALID_TSS]						= "INVALID_TSS",
	[IDT_SEGMENT_NOT_PRESENT]				= "SEGMENT_NOT_PRESENT",
	[IDT_STACK_SEGMENT_FAULT]				= "STACK_SEGMENT_FAULT",
	[IDT_GENERAL_PROTECTION]				= "GENERAL_PROTECTION",
	[IDT_PAGE_FAULT]						= "PAGE_FAULT",
	[IDT_FLOATING_POINT_ERROR]				= "FLOATING_POINT_ERROR",
	[IDT_ALIGNMENT_CHECK]					= "ALIGNMENT_CHECK",
	[IDT_MACHINE_CHECK]						= "MACHINE_CHECK",
	[IDT_FLOATING_POINT_EXCEPTION]			= "FLOATING_POINT_EXCEPTION",
	[IDT_VIRTUALIZATION_EXCEPTION]			= "VIRTUALIZATION_EXCEPTION",
	[IDT_CONTROL_PROTECTION_EXCEPTION]		= "CONTROL_PROTECTION_EXCEPTION",
	[IDT_HYPERVISOR_INJECTION_EXCEPTION]	= "HYPERVISOR_INJECTION_EXCEPTION",
	[IDT_VMM_COMMUNICATION_EXCEPTION]		= "VMM_COMMUNICATION_EXCEPTION",
	[IDT_SECURITY_EXCEPTION]				= "SECURITY_EXCEPTION",
};

static void load_idt_entry(int idt_number, i32 func, i16 selector, u8 flags)
{
	idt_table[idt_number].offset_lowerbits = (u16)(func & 0xFFFF);
	idt_table[idt_number].offset_higherbits = (u16)((func >> 16) & 0xFFFF);
	idt_table[idt_number].selector = selector;
	idt_table[idt_number].flags = flags;
	idt_table[idt_number].zero = 0;
}

static void initialize_idt_pointer(void)
{
	idtr.limit = (u16)((sizeof(struct idt_entry) * IDT_SIZE) - 1);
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

    outb(0x21, 0);
    outb(0xA1, 0xFF);
}

extern void idt0_stub(void);
extern void idt32_stub(void);
extern void idt33_stub(void);

void idt_init(void)
{
	irq_clear();
	initialize_idt_pointer();

	// Exception
	load_idt_entry(IDT_DIVIDE_ERROR, (i32)idt0_stub, 0x08, 0x8E);
	
	// IRQ
	load_idt_entry(IDT_SYSTEM_TIMER, (i32)idt32_stub, 0x08, 0x8E);
	load_idt_entry(IDT_KEYBOARD, (i32)idt33_stub, 0x08, 0x8E);

	idt_load((i32)&idtr);
	initialize_pic();
	cpu_sti();
}