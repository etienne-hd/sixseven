#include "cpu.h"
#include "idt.h"
#include "devices/keyboard/keyboard.h"
#include "devices/keyboard/layout/qwerty.h"
#include "display/vga.h"
#include "types.h"

void kmain(void)
{
	idt_init();
	vga_disable_cursor();
	vga_clear();
	uint32 pos = 0;
	uint8 key;
	uint8 translated_key;
	while (1)
	{
		key = keyboard_get();
		if (key)
		{
			if (!(key & 0b10000000) && (translated_key = layout_qwerty(key)))
				vga_put_char(translated_key, vga_pack(VGA_BLACK, VGA_WHITE), pos++);
		}
		else
			asm_hlt();
	}
}