#include "exception.h"
#include "cpu.h"
#include "display/vga.h"
#include "libc.h"
#include "register.h"
#include "stack.h"
#include "types.h"

static void display_registers(registers_t *regs)
{
	vga_put_string("EDI: ", VGA_PACK(VGA_WHITE, VGA_BLACK), VGA_POS(0, 5));
	vga_put_string(itoh(regs->edi), VGA_PACK(VGA_WHITE, VGA_BLACK), VGA_POS(5, 5));
	vga_put_string("ESI: ", VGA_PACK(VGA_WHITE, VGA_BLACK), VGA_POS(0, 6));
	vga_put_string(itoh(regs->esi), VGA_PACK(VGA_WHITE, VGA_BLACK), VGA_POS(5, 6));
	vga_put_string("EBP: ", VGA_PACK(VGA_WHITE, VGA_BLACK), VGA_POS(0, 7));
	vga_put_string(itoh(regs->ebp), VGA_PACK(VGA_WHITE, VGA_BLACK), VGA_POS(5, 7));
	vga_put_string("ESP: ", VGA_PACK(VGA_WHITE, VGA_BLACK), VGA_POS(0, 8));
	vga_put_string(itoh(regs->esp), VGA_PACK(VGA_WHITE, VGA_BLACK), VGA_POS(5, 8));
	vga_put_string("EBX: ", VGA_PACK(VGA_WHITE, VGA_BLACK), VGA_POS(0, 9));
	vga_put_string(itoh(regs->ebx), VGA_PACK(VGA_WHITE, VGA_BLACK), VGA_POS(5, 9));
	vga_put_string("EDX: ", VGA_PACK(VGA_WHITE, VGA_BLACK), VGA_POS(0, 10));
	vga_put_string(itoh(regs->edx), VGA_PACK(VGA_WHITE, VGA_BLACK), VGA_POS(5, 10));
	vga_put_string("ECX: ", VGA_PACK(VGA_WHITE, VGA_BLACK), VGA_POS(0, 11));
	vga_put_string(itoh(regs->ecx), VGA_PACK(VGA_WHITE, VGA_BLACK), VGA_POS(5, 11));
	vga_put_string("EAX: ", VGA_PACK(VGA_WHITE, VGA_BLACK), VGA_POS(0, 12));
	vga_put_string(itoh(regs->eax), VGA_PACK(VGA_WHITE, VGA_BLACK), VGA_POS(5, 12));
}

static void display_stack(u32 esp)
{
	u32 stack_dump[20];

	stack_save(esp, stack_dump, 20);
	for (u32 i = 0; i < 20; i++)
	{
		vga_put_string(itoh(esp + (i * sizeof(u32))), VGA_PACK(VGA_WHITE, VGA_BLACK), VGA_POS(50, 3 + i));
		vga_put_string(itoh(stack_dump[i]), VGA_PACK(VGA_WHITE, VGA_BLACK), VGA_POS(60, 3 + i));
	}
}

void kernel_panic(idt_event_t exception, registers_t *regs)
{
	vga_clear();
	for (u32 i = 0; i < VGA_WIDTH; i++)
		vga_put_char(' ', VGA_PACK(VGA_RED, VGA_RED), i);
	vga_put_string("KERNEL PANIC!", VGA_PACK(VGA_WHITE, VGA_RED), VGA_WIDTH / 2 - (strlen("KERNEL PANIC!") / 2));

	vga_put_string("REASON: ", VGA_PACK(VGA_WHITE, VGA_BLACK), VGA_POS(0, 2));
	vga_put_string(idt_event_name[exception], VGA_PACK(VGA_WHITE, VGA_BLACK), VGA_POS(strlen("REASON: "), 2));
	
	display_registers(regs);
	display_stack(regs->esp);

	register_clean(regs);

	while (1) { cpu_hlt(); }
}