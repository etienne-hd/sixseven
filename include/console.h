#ifndef CONSOLE_H
# define CONSOLE_H
# include "types.h"
#include "utils/queue.h"


void console(void);

// display
extern u32 console_pos[2];
void console_putchar(char c, u8 color);
void console_putstr(const char *s, u8 color);
void console_clear(void);
void console_prompt(void);
void console_show_header(void);

// input
# define INPUT_SIZE 255
extern t_queue console_keyboard;
extern enum keyboard_keys (*console_layout)(u8, u8, u8 *);
const char *console_get_input(void);
u8 console_keyboard_get(void);
i8 console_keyboard_register(void);
void console_keyboard_unregister(void);

// Commands
void console_cmd_help(void);
void console_cmd_clear(void);
void console_cmd_shutdown(void);
void console_cmd_time(void);
void console_cmd_stack(void);
void console_cmd_ascii(void);
void console_cmd_listen_key(void);
void console_cmd_layout_qwerty(void);
void console_cmd_layout_azerty(void);
void console_cmd_scheduler(void);
void console_cmd_divide_zero(void);
void console_cmd_syscall(void);

#endif