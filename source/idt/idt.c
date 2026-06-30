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
extern void idt1_stub(void);
extern void idt2_stub(void);
extern void idt3_stub(void);
extern void idt4_stub(void);
extern void idt5_stub(void);
extern void idt6_stub(void);
extern void idt7_stub(void);
extern void idt8_stub(void);
extern void idt9_stub(void);
extern void idt10_stub(void);
extern void idt11_stub(void);
extern void idt12_stub(void);
extern void idt13_stub(void);
extern void idt14_stub(void);
extern void idt15_stub(void);
extern void idt16_stub(void);
extern void idt17_stub(void);
extern void idt18_stub(void);
extern void idt19_stub(void);
extern void idt20_stub(void);
extern void idt21_stub(void);
extern void idt22_stub(void);
extern void idt23_stub(void);
extern void idt24_stub(void);
extern void idt25_stub(void);
extern void idt26_stub(void);
extern void idt27_stub(void);
extern void idt28_stub(void);
extern void idt29_stub(void);
extern void idt30_stub(void);
extern void idt31_stub(void);

extern void idt32_stub(void);
extern void idt33_stub(void);

extern void idt128_stub(void);

void idt_init(void)
{
	irq_clear();
	initialize_idt_pointer();

	// Exception
	load_idt_entry(0,  (i32)idt0_stub,  0x08, 0x8E);
	load_idt_entry(1,  (i32)idt1_stub,  0x08, 0x8E);
	load_idt_entry(2,  (i32)idt2_stub,  0x08, 0x8E);
	load_idt_entry(3,  (i32)idt3_stub,  0x08, 0x8E);
	load_idt_entry(4,  (i32)idt4_stub,  0x08, 0x8E);
	load_idt_entry(5,  (i32)idt5_stub,  0x08, 0x8E);
	load_idt_entry(6,  (i32)idt6_stub,  0x08, 0x8E);
	load_idt_entry(7,  (i32)idt7_stub,  0x08, 0x8E);
	load_idt_entry(8,  (i32)idt8_stub,  0x08, 0x8E);
	load_idt_entry(9,  (i32)idt9_stub,  0x08, 0x8E);
	load_idt_entry(10, (i32)idt10_stub, 0x08, 0x8E);
	load_idt_entry(11, (i32)idt11_stub, 0x08, 0x8E);
	load_idt_entry(12, (i32)idt12_stub, 0x08, 0x8E);
	load_idt_entry(13, (i32)idt13_stub, 0x08, 0x8E);
	load_idt_entry(14, (i32)idt14_stub, 0x08, 0x8E);
	load_idt_entry(15, (i32)idt15_stub, 0x08, 0x8E);
	load_idt_entry(16, (i32)idt16_stub, 0x08, 0x8E);
	load_idt_entry(17, (i32)idt17_stub, 0x08, 0x8E);
	load_idt_entry(18, (i32)idt18_stub, 0x08, 0x8E);
	load_idt_entry(19, (i32)idt19_stub, 0x08, 0x8E);
	load_idt_entry(20, (i32)idt20_stub, 0x08, 0x8E);
	load_idt_entry(21, (i32)idt21_stub, 0x08, 0x8E);
	load_idt_entry(22, (i32)idt22_stub, 0x08, 0x8E);
	load_idt_entry(23, (i32)idt23_stub, 0x08, 0x8E);
	load_idt_entry(24, (i32)idt24_stub, 0x08, 0x8E);
	load_idt_entry(25, (i32)idt25_stub, 0x08, 0x8E);
	load_idt_entry(26, (i32)idt26_stub, 0x08, 0x8E);
	load_idt_entry(27, (i32)idt27_stub, 0x08, 0x8E);
	load_idt_entry(28, (i32)idt28_stub, 0x08, 0x8E);
	load_idt_entry(29, (i32)idt29_stub, 0x08, 0x8E);
	load_idt_entry(30, (i32)idt30_stub, 0x08, 0x8E);
	load_idt_entry(31, (i32)idt31_stub, 0x08, 0x8E);
	
	// IRQ
	load_idt_entry(32, (i32)idt32_stub, 0x08, 0x8E);
	load_idt_entry(33, (i32)idt33_stub, 0x08, 0x8E);

	// SYSCALL
	load_idt_entry(128, (i32)idt128_stub, 0x08, 0xEE);

	idt_load((i32)&idtr);
	initialize_pic();
	cpu_sti();
}