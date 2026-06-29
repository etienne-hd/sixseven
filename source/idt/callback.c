#include "idt.h"
#include "libc.h"

static t_isr_callback callbacks[IDT_SIZE][IDT_CALLBACK_MAX];

void isr_clear(void)
{
	for (u32 i = 0; i < IDT_SIZE; i++)
		memset(callbacks[i], 0, sizeof(t_isr_callback));
}

void isr_call(enum idt_event event)
{
	for (u32 i = 0; i < IDT_CALLBACK_MAX; i++)
	{
		if (callbacks[event][i])
			callbacks[event][i](event);
	}
}

u32 isr_register_callback(enum idt_event event, t_isr_callback callback)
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

void isr_unregister_callback(u32 event_id)
{
	u8 event = IDT_CALLBACK_TYPE(event_id);
	u8 index = IDT_CALLBACK_INDEX(event_id);

	callbacks[event][index] = 0;
}