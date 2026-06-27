#include "gdt.h"

static struct gdt_entry *gdt = (void *)0x800;
static i32 gdt_size = 0;
struct gdt_ptr gp;

void gdt_set_gate(i32 num, u32 base, u32 limit, u8 access, u8 gran)
{
	if (num + 1 > gdt_size)
		gdt_size = num + 1;

    // Setup the descriptor base address
    gdt[num].base_low = (base & 0xFFFF);
    gdt[num].base_middle = (base >> 16) & 0xFF;
    gdt[num].base_high = (base >> 24) & 0xFF;

    // Setup the descriptor limits
    gdt[num].limit_low = (limit & 0xFFFF);
    gdt[num].granularity = ((limit >> 16) & 0x0F);

    // Finally, set up the granularity and access flags
    gdt[num].granularity |= (gran & 0xF0);
    gdt[num].access = access;
}

void gdt_init(void)
{
	gp.base = (u32)gdt;
	gdt_set_gate(0, 0, 0, 0, 0);

	// Kernel
	gdt_set_gate(1, 0, 0xFFFFFFFF, 0x9A, 0xCF); // Kernel code
	gdt_set_gate(2, 0, 0xFFFFFFFF, 0x92, 0xCF); // Kernel data

	// User
	gdt_set_gate(3, 0, 0xFFFFFFFF, 0xFA, 0xCF); // User code
	gdt_set_gate(4, 0, 0xFFFFFFFF, 0xF2, 0xCF); // User data
	
    gp.limit = (sizeof(struct gdt_entry) * gdt_size) - 1;

	gdt_flush();
}