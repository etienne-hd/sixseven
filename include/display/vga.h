#ifndef VGA_H
# define VGA_H
# include "types.h"
# define VGA_WIDTH 80
# define VGA_HEIGHT 25
# define VGA_POS(x, y) ((y) * VGA_WIDTH + (x))
# define VGA_PACK(fg, bg) (((bg & 0x0F) << 4) | (fg & 0x0F))

// Color
# define VGA_BLACK 0
# define VGA_BLUE 1
# define VGA_GREEN 2
# define VGA_CYAN 3
# define VGA_RED 4
# define VGA_MAGENTA 5
# define VGA_BROWN 6
# define VGA_LIGHT_GRAY 7
# define VGA_DARK_GRAY 8
# define VGA_LIGHT_BLUE 9
# define VGA_LIGHT_GREEN 10
# define VGA_LIGHT_CYAN 11
# define VGA_LIGHT_RED 12
# define VGA_PINK 13
# define VGA_YELLOW 14
# define VGA_WHITE 15

extern u16 *VGA_BUFFER;

// Screen
void vga_put_char(char c, u8 color, i32 position);
void vga_put_string(const char *string, u8 color, i32 position);
void vga_clear(void);
void	vga_fill(char c, u8 color);

// Cursor
void vga_set_cursor(i32 position);
u16 vga_get_cursor(void);
void vga_enable_cursor(u8 cursor_start, u8 cursor_end);
void vga_disable_cursor(void);

#endif