#include "device/keyboard/layout.h"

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

		case KEY_SPACE: return ' ';

		default: return 0;
	}
}