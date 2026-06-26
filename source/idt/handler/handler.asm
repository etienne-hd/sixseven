extern idt_keyboard_handler
extern idt_timer_handler

global timer_handler_stub
timer_handler_stub:
	pusha
	call idt_timer_handler
	popa
	iretd

global keyboard_handler_stub
keyboard_handler_stub:
	pusha
	call idt_keyboard_handler
	popa
	iretd