#ifndef CONSOLE_H
# define CONSOLE_H
# include "types.h"

# define INPUT_SIZE 255

void console(void);

// Display
extern u32 console_pos[2];
void console_putchar(char c, u8 color);
void console_putstr(const char *s, u8 color);
void console_clear(void);
void console_prompt(void);
const char *console_get_input(void);

// Commands
void console_cmd_help(void);
void console_cmd_clear(void);
void console_cmd_shutdown(void);
void console_cmd_time(void);
void console_cmd_stack(void);
void console_cmd_ascii(void);
void console_cmd_sixseven(void);

#endif