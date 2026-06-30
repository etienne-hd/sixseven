#include "cpu.h"
#include "idt.h"
#include "libc.h"

static irq_callback_t callbacks[16][IDT_CALLBACK_MAX];

void irq_clear(void)
{
	for (u32 i = 0; i < 16; i++)
		memset(callbacks[i], 0, sizeof(irq_callback_t));
}

void irq_call(irq_event_t event)
{
	u32 value;

	switch (event)
	{
		case (IRQ_KEYBOARD): value = inb(0x60); break;
		default: value = 0;
	}

	for (u32 i = 0; i < IDT_CALLBACK_MAX; i++)
	{
		if (callbacks[event][i])
			callbacks[event][i](value);
	}
}

u16 irq_register_callback(irq_event_t event, irq_callback_t callback)
{
	for (u32 i = 0; i < IDT_CALLBACK_MAX; i++)
	{
		if (callbacks[event][i] == 0)
		{
			callbacks[event][i] = callback;
			return (IDT_CALLBACK_EVENT_ID(event, i));
		}
	}
	return (0b10000000);
}

void irq_unregister_callback(u16 event_id)
{
	u8 event = IDT_CALLBACK_TYPE(event_id);
	u8 index = IDT_CALLBACK_INDEX(event_id);

	callbacks[event][index] = 0;
}