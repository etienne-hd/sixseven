#include "device/keyboard/layout.h"

const char *keyboard_key_name[] = {
	[KEY_NONE]		= "NONE",
	[KEY_MODIFIER]	= "MODIFIER",

	[KEY_A]	= "A",
	[KEY_B]	= "B",
	[KEY_C]	= "C",
	[KEY_D]	= "D",
	[KEY_E]	= "E",
	[KEY_F]	= "F",
	[KEY_G]	= "G",
	[KEY_H]	= "H",
	[KEY_I]	= "I",
	[KEY_J]	= "J",
	[KEY_K]	= "K",
	[KEY_L]	= "L",
	[KEY_M]	= "M",
	[KEY_N]	= "N",
	[KEY_O]	= "O",
	[KEY_P]	= "P",
	[KEY_Q]	= "Q",
	[KEY_R]	= "R",
	[KEY_S]	= "S",
	[KEY_T]	= "T",
	[KEY_U]	= "U",
	[KEY_V]	= "V",
	[KEY_W]	= "W",
	[KEY_X]	= "X",
	[KEY_Y]	= "Y",
	[KEY_Z]	= "Z",

	[KEY_a]	= "a",
	[KEY_b]	= "b",
	[KEY_c]	= "c",
	[KEY_d]	= "d",
	[KEY_e]	= "e",
	[KEY_f]	= "f",
	[KEY_g]	= "g",
	[KEY_h]	= "h",
	[KEY_i]	= "i",
	[KEY_j]	= "j",
	[KEY_k]	= "k",
	[KEY_l]	= "l",
	[KEY_m]	= "m",
	[KEY_n]	= "n",
	[KEY_o]	= "o",
	[KEY_p]	= "p",
	[KEY_q]	= "q",
	[KEY_r]	= "r",
	[KEY_s]	= "s",
	[KEY_t]	= "t",
	[KEY_u]	= "u",
	[KEY_v]	= "v",
	[KEY_w]	= "w",
	[KEY_x]	= "x",
	[KEY_y]	= "y",
	[KEY_z]	= "z",	
	[KEY_0]	= "0",
	[KEY_1]	= "1",
	[KEY_2]	= "2",
	[KEY_3]	= "3",
	[KEY_4]	= "4",
	[KEY_5]	= "5",
	[KEY_6]	= "6",
	[KEY_7]	= "7",
	[KEY_8]	= "8",
	[KEY_9]	= "9",

	[KEY_EXCLAMATION_MARK] = "!",
	[KEY_AT]               = "@",
	[KEY_NUMBER_SIGN]      = "#",
	[KEY_DOLLAR]           = "$",
	[KEY_PERCENT]          = "%",
	[KEY_CIRCUMFLEX]       = "^",
	[KEY_AMPERSAND]        = "&",
	[KEY_ASTERISK]         = "*",
	[KEY_MINUS]            = "-",
	[KEY_PLUS]             = "+",
	[KEY_UNDERSCORE]       = "_",
	[KEY_EQUAL]            = "=",
	[KEY_COMMA]            = ",",
	[KEY_DOT]              = ".",
	[KEY_LESS_THAN]        = "<",
	[KEY_GREATER_THAN]     = ">",
	[KEY_QUESTION_MARK]    = "?",
	[KEY_SLASH]            = "/",

	[KEY_OPEN_PARENTHESIS]  = "(",
	[KEY_CLOSE_PARENTHESIS] = ")",
	[KEY_OPEN_BRACKET]      = "[",
	[KEY_CLOSE_BRACKET]     = "]",
	[KEY_OPEN_BRACE]        = "{",
	[KEY_CLOSE_BRACE]       = "}",

	[KEY_COLON]         = ":",
	[KEY_SEMICOLON]     = ";",
	[KEY_SINGLE_QUOTE]  = "'",
	[KEY_DOUBLE_QUOTE]  = "\"",

	[KEY_BACKSLASH]   = "\\",
	[KEY_VERTICAL_BAR] = "|",

	[KEY_GRAVE_ACCENT] = "`",
	[KEY_TILDE]        = "~",

	[KEY_SPACE]      = "SPACE",
	[KEY_BACKSPACE]  = "BACKSPACE",
	[KEY_ENTER]      = "ENTER",
	[KEY_ESCAPE]     = "ESCAPE",
	[KEY_SHIFT]      = "SHIFT",
	[KEY_CAPS_LOCK]  = "CAPS_LOCK",
	[KEY_TAB]        = "TAB",
	[KEY_CTRL]       = "CTRL",
	[KEY_ALT]        = "ALT",
	[KEY_ALT_GR]	 = "ALT_GR",

	[KEY_F1]  = "F1",
	[KEY_F2]  = "F2",
	[KEY_F3]  = "F3",
	[KEY_F4]  = "F4",
	[KEY_F5]  = "F5",
	[KEY_F6]  = "F6",
	[KEY_F7]  = "F7",
	[KEY_F8]  = "F8",
	[KEY_F9]  = "F9",
	[KEY_F10] = "F10",
	[KEY_F11] = "F11",
	[KEY_F12] = "F12",

	[KEY_ARROW_LEFT]  = "LEFT",
	[KEY_ARROW_RIGHT] = "RIGHT",
	[KEY_ARROW_UP]    = "UP",
	[KEY_ARROW_DOWN]  = "DOWN",

	[KEY_INSERT]   = "INSERT",
	[KEY_HOME]     = "HOME",
	[KEY_PAGE_UP]  = "PAGE_UP",
	[KEY_PAGE_DOWN]= "PAGE_DOWN",
	[KEY_DELETE]   = "DELETE",
	[KEY_END]      = "END",
	[KEY_NUM_LOCK] = "NUM_LOCK",

	[KEY_VOLUME_MUTE] = "VOLUME_MUTE",
	[KEY_VOLUME_DOWN] = "VOLUME_DOWN",
	[KEY_VOLUME_UP]   = "VOLUME_UP",

	[KEY_SUPER]	= "SUPER",
	[KEY_MENU]	= "MENU",
};

u8 layout_translate(enum keyboard_keys key)
{
	switch (key)
	{
		case KEY_NONE: return 0;

		case KEY_A: return 'A'; case KEY_B: return 'B';
		case KEY_C: return 'C'; case KEY_D: return 'D';
		case KEY_E: return 'E'; case KEY_F: return 'F';
		case KEY_G: return 'G'; case KEY_H: return 'H';
		case KEY_I: return 'I'; case KEY_J: return 'J';
		case KEY_K: return 'K'; case KEY_L: return 'L';
		case KEY_M: return 'M'; case KEY_N: return 'N';
		case KEY_O: return 'O'; case KEY_P: return 'P';
		case KEY_Q: return 'Q'; case KEY_R: return 'R';
		case KEY_S: return 'S'; case KEY_T: return 'T';
		case KEY_U: return 'U'; case KEY_V: return 'V';
		case KEY_W: return 'W'; case KEY_X: return 'X';
		case KEY_Y: return 'Y'; case KEY_Z: return 'Z';

		case KEY_a: return 'a'; case KEY_b: return 'b';
		case KEY_c: return 'c'; case KEY_d: return 'd';
		case KEY_e: return 'e'; case KEY_f: return 'f';
		case KEY_g: return 'g'; case KEY_h: return 'h';
		case KEY_i: return 'i'; case KEY_j: return 'j';
		case KEY_k: return 'k'; case KEY_l: return 'l';
		case KEY_m: return 'm'; case KEY_n: return 'n';
		case KEY_o: return 'o'; case KEY_p: return 'p';
		case KEY_q: return 'q'; case KEY_r: return 'r';
		case KEY_s: return 's'; case KEY_t: return 't';
		case KEY_u: return 'u'; case KEY_v: return 'v';
		case KEY_w: return 'w'; case KEY_x: return 'x';
		case KEY_y: return 'y'; case KEY_z: return 'z';

		case KEY_0: return '0'; case KEY_1: return '1';
		case KEY_2: return '2'; case KEY_3: return '3';
		case KEY_4: return '4'; case KEY_5: return '5';
		case KEY_6: return '6'; case KEY_7: return '7';
		case KEY_8: return '8'; case KEY_9: return '9';

		case KEY_EXCLAMATION_MARK: return '!';
		case KEY_AT: return '@';
		case KEY_NUMBER_SIGN: return '#';
		case KEY_DOLLAR: return '$';
		case KEY_PERCENT: return '%';
		case KEY_CIRCUMFLEX: return '^';
		case KEY_AMPERSAND: return '&';
		case KEY_ASTERISK: return '*';
		case KEY_OPEN_PARENTHESIS: return '(';
		case KEY_CLOSE_PARENTHESIS: return ')';
		case KEY_OPEN_BRACKET: return '[';
		case KEY_CLOSE_BRACKET: return ']';
		case KEY_OPEN_BRACE: return '{';
		case KEY_CLOSE_BRACE: return '}';
		case KEY_MINUS: return '-';
		case KEY_PLUS: return '+';
		case KEY_UNDERSCORE: return '_';
		case KEY_EQUAL: return '=';
		case KEY_COMMA: return ',';
		case KEY_DOT: return '.';
		case KEY_SLASH: return '/';
		case KEY_LESS_THAN: return '<';
		case KEY_GREATER_THAN: return '>';
		case KEY_QUESTION_MARK: return '?';
		case KEY_COLON: return ':';
		case KEY_SEMICOLON: return ';';
		case KEY_DOUBLE_QUOTE: return '"';
		case KEY_SINGLE_QUOTE: return '\'';
		case KEY_BACKSLASH: return '\\';
		case KEY_VERTICAL_BAR: return '|';
		case KEY_GRAVE_ACCENT: return '`';
		case KEY_TILDE: return '~';

		case KEY_SPACE: return ' ';

		default: return 0;
	}
}