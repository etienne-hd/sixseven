#ifndef IDT_H
# define IDT_H
# include "types.h"

// [event id]  [error] [index]
// [xxxx xxxx] [x]     [xxx xxxx]
# define IDT_CALLBACK_EVENT_ID(event, index) (((event << 8 & 0xFF00) | (index & 0b01111111)) & 0xFFFF)
# define IDT_CALLBACK_TYPE(event_id) (event_id >> 8 & 0xFF)
# define IDT_CALLBACK_INDEX(event_id) (event_id & 0b01111111)
# define IDT_CALLBACK_VALID(event_id) ((event_id & 0b10000000) == 0)
# define IDT_CALLBACK_MAX 16
# define IDT_SIZE 128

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

enum idt_event
{
	IDT_DIVIDE_ERROR					= 0,
	IDT_DEBUG_EXCEPTION					= 1,
	IDT_NMI_INTERRUPT					= 2,
	IDT_BREAKPOINT						= 3,
	IDT_OVERFLOW						= 4,
	IDT_BOUND_RANGE_EXCEEDED			= 5,
	IDT_INVALID_OPCODE					= 6,
	IDT_DEVICE_NOT_AVAILABLE			= 7,
	IDT_DOUBLE_FAULT					= 8,
	IDT_COPROCESSOR						= 9,
	IDT_INVALID_TSS						= 10,
	IDT_SEGMENT_NOT_PRESENT				= 11,
	IDT_STACK_SEGMENT_FAULT				= 12,
	IDT_GENERAL_PROTECTION				= 13,
	IDT_PAGE_FAULT						= 14,
	// 15 : Intel reserved
	IDT_FLOATING_POINT_ERROR			= 16,
	IDT_ALIGNMENT_CHECK					= 17,
	IDT_MACHINE_CHECK					= 18,
	IDT_FLOATING_POINT_EXCEPTION		= 19,
	IDT_VIRTUALIZATION_EXCEPTION		= 20,
	IDT_CONTROL_PROTECTION_EXCEPTION	= 21,
	// 22 - 27 : Reserved for future use as CPU exception vectors
	IDT_HYPERVISOR_INJECTION_EXCEPTION	= 28,
	IDT_VMM_COMMUNICATION_EXCEPTION		= 29,
	IDT_SECURITY_EXCEPTION				= 30,
	// 31 : Reserved for future use as CPU exception vector
	IDT_IRQ_SYSTEM_TIMER				= 32,
	IDT_IRQ_KEYBOARD					= 33
};

void idt_init(void);
void idt_load(i32 ptr);

void idt_common_handler(u32 isr);

// callback
typedef void (*t_isr_callback)(enum idt_event);

void isr_clear(void);
void isr_call(enum idt_event event);
u16 isr_register_callback(enum idt_event event, t_isr_callback callback);
void isr_unregister_callback(u16 event_id);

#endif