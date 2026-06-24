extern idt_keyboard_handler

global keyboard_handler_stub
keyboard_handler_stub:
	pusha
	call idt_keyboard_handler
	popa
	iretd