#include "exception.h"
#include "cpu.h"
#include "display/vga.h"
#include "libc.h"
#include "register.h"
#include "stack.h"
#include "types.h"

static void display_sixseven(void)
{
	vga_put_string("  _________________ ", VGA_PACK(VGA_WHITE, VGA_BLUE), VGA_POS(VGA_WIDTH / 2 - 11, 10));
	vga_put_string(" /  _____/\\______  \\", VGA_PACK(VGA_WHITE, VGA_BLUE), VGA_POS(VGA_WIDTH / 2 - 11, 11));
	vga_put_string("/   __  \\     /    /", VGA_PACK(VGA_WHITE, VGA_BLUE), VGA_POS(VGA_WIDTH / 2 - 11, 12));
	vga_put_string("\\  |__\\  \\   /    / ", VGA_PACK(VGA_WHITE, VGA_BLUE), VGA_POS(VGA_WIDTH / 2 - 11, 13));
	vga_put_string(" \\_____  /  /____/  ", VGA_PACK(VGA_WHITE, VGA_BLUE), VGA_POS(VGA_WIDTH / 2 - 11, 14));
	vga_put_string("       \\/           ", VGA_PACK(VGA_WHITE, VGA_BLUE), VGA_POS(VGA_WIDTH / 2 - 11, 15));
}

static void display_registers(registers_t *regs)
{
	vga_put_string("EDI", VGA_PACK(VGA_WHITE, VGA_BLUE), VGA_POS(4, 8));
	vga_put_string(itoh(regs->edi), VGA_PACK(VGA_WHITE, VGA_BLUE), VGA_POS(8, 8));
	vga_put_string("ESI", VGA_PACK(VGA_WHITE, VGA_BLUE), VGA_POS(4, 9));
	vga_put_string(itoh(regs->esi), VGA_PACK(VGA_WHITE, VGA_BLUE), VGA_POS(8, 9));
	vga_put_string("EBP", VGA_PACK(VGA_WHITE, VGA_BLUE), VGA_POS(4, 10));
	vga_put_string(itoh(regs->ebp), VGA_PACK(VGA_WHITE, VGA_BLUE), VGA_POS(8, 10));
	vga_put_string("ESP", VGA_PACK(VGA_WHITE, VGA_BLUE), VGA_POS(4, 11));
	vga_put_string(itoh(regs->esp), VGA_PACK(VGA_WHITE, VGA_BLUE), VGA_POS(8, 11));
	vga_put_string("EBX", VGA_PACK(VGA_WHITE, VGA_BLUE), VGA_POS(4, 12));
	vga_put_string(itoh(regs->ebx), VGA_PACK(VGA_WHITE, VGA_BLUE), VGA_POS(8, 12));
	vga_put_string("EDX", VGA_PACK(VGA_WHITE, VGA_BLUE), VGA_POS(4, 13));
	vga_put_string(itoh(regs->edx), VGA_PACK(VGA_WHITE, VGA_BLUE), VGA_POS(8, 13));
	vga_put_string("ECX", VGA_PACK(VGA_WHITE, VGA_BLUE), VGA_POS(4, 14));
	vga_put_string(itoh(regs->ecx), VGA_PACK(VGA_WHITE, VGA_BLUE), VGA_POS(8, 14));
	vga_put_string("EAX", VGA_PACK(VGA_WHITE, VGA_BLUE), VGA_POS(4, 15));
	vga_put_string(itoh(regs->eax), VGA_PACK(VGA_WHITE, VGA_BLUE), VGA_POS(8, 15));
}

static void display_stack(u32 esp)
{
	u32 stack_dump[20];

	stack_save(esp, stack_dump, 20);
	for (u32 i = 0; i < 20; i++)
	{
		vga_put_string(itoh(esp + (i * sizeof(u32))), VGA_PACK(VGA_WHITE, VGA_BLUE), VGA_POS(60, 3 + i));
		vga_put_string(itoh(stack_dump[i]), VGA_PACK(VGA_WHITE, VGA_BLUE), VGA_POS(70, 3 + i));
	}
}

void kernel_panic(idt_event_t exception, registers_t *regs, u32 error_code)
{
	vga_fill(' ', VGA_PACK(VGA_WHITE, VGA_BLUE));

	vga_put_string("KERNEL PANIC!", VGA_PACK(VGA_WHITE, VGA_BLUE), VGA_POS((VGA_WIDTH - strlen("KERNEL PANIC!")) / 2, 1));

	#define REASON_STR "REASON: " 

	u32	prefix_len = strlen(REASON_STR);
	u32	name_len = strlen(idt_event_name[exception]) + 1 + strlen(itoa(error_code));
	u32	total_len = prefix_len + name_len;

	u32	x = (VGA_WIDTH - total_len) / 2;

	vga_put_string(REASON_STR, VGA_PACK(VGA_WHITE, VGA_BLUE), VGA_POS(x, 3));
	vga_put_string(idt_event_name[exception], VGA_PACK(VGA_WHITE, VGA_BLUE), VGA_POS(x + prefix_len, 3));
	vga_put_char(' ', VGA_PACK(VGA_WHITE, VGA_BLUE), VGA_POS(x + prefix_len + strlen(idt_event_name[exception]), 3));
	vga_put_string(itoa(error_code), VGA_PACK(VGA_WHITE, VGA_BLUE), VGA_POS(x + prefix_len + strlen(idt_event_name[exception]) + 1, 3));

	display_registers(regs);
	display_stack(regs->esp);

	display_sixseven();

	#define REBOOT_STR "Please reboot your computer."
	vga_put_string(REBOOT_STR, VGA_PACK(VGA_WHITE, VGA_BLUE), VGA_POS((VGA_WIDTH - strlen(REBOOT_STR)) / 2, VGA_HEIGHT - 2));

	register_clean(regs);

	while (1) { cpu_hlt(); }
}