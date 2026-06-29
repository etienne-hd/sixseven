#include "device/keyboard/layout.h"
#include "display/vga.h"

// tmp
#include "libc.h"

enum keyboard_keys layout_qwerty(u8 keycode, u8 *keymaps)
{
	vga_put_string(itoa(keycode), VGA_PACK(VGA_RED, VGA_WHITE), 0);
	if (keymaps[42])
	{
		switch (keycode)
		{
			case 16: return (KEY_Q); case 17: return (KEY_W);
			case 18: return (KEY_E); case 19: return (KEY_R);
			case 20: return (KEY_T); case 21: return (KEY_Y);
			case 22: return (KEY_U); case 23: return (KEY_I);
			case 24: return (KEY_O); case 25: return (KEY_P);
			case 30: return (KEY_A); case 31: return (KEY_S);
			case 32: return (KEY_D); case 33: return (KEY_F);
			case 34: return (KEY_G); case 35: return (KEY_H);
			case 36: return (KEY_J); case 37: return (KEY_K);
			case 38: return (KEY_L); case 44: return (KEY_Z);
			case 45: return (KEY_X); case 46: return (KEY_C);
			case 47: return (KEY_V); case 48: return (KEY_B);
			case 49: return (KEY_N); case 50: return (KEY_M);

			case 2: return (KEY_EXCLAMATION_MARK); case 3: return (KEY_AT);
			case 4: return (KEY_NUMBER_SIGN); case 5: return (KEY_DOLLAR);
			case 6: return (KEY_PERCENT); case 7: return (KEY_CIRCUMFLEX);
			case 8: return (KEY_AMPERSAND); case 9: return (KEY_ASTERISK);
			case 10: return (KEY_OPEN_PARENTHESIS); case 11: return (KEY_CLOSE_PARENTHESIS);
			
			case 12: return (KEY_UNDERSCORE); case 13: return (KEY_PLUS);
			case 51: return (KEY_LESS_THAN); case 52: return (KEY_GREATER_THAN);
			case 53: return (KEY_QUESTION_MARK);
		}
	}

	switch (keycode)
	{
		case 16: return (KEY_q); case 17: return (KEY_w);
		case 18: return (KEY_e); case 19: return (KEY_r);
		case 20: return (KEY_t); case 21: return (KEY_y);
		case 22: return (KEY_u); case 23: return (KEY_i);
		case 24: return (KEY_o); case 25: return (KEY_p);
		case 30: return (KEY_a); case 31: return (KEY_s);
		case 32: return (KEY_d); case 33: return (KEY_f);
		case 34: return (KEY_g); case 35: return (KEY_h);
		case 36: return (KEY_j); case 37: return (KEY_k);
		case 38: return (KEY_l); case 44: return (KEY_z);
		case 45: return (KEY_x); case 46: return (KEY_c);
		case 47: return (KEY_v); case 48: return (KEY_b);
		case 49: return (KEY_n); case 50: return (KEY_m);

		case 2: return (KEY_1); case 3: return (KEY_2);
		case 4: return (KEY_3); case 5: return (KEY_4);
		case 6: return (KEY_5); case 7: return (KEY_6);
		case 8: return (KEY_7); case 9: return (KEY_8);
		case 10: return (KEY_9); case 11: return (KEY_0);

		case 1: return (KEY_ESCAPE);

		case 57: return (KEY_SPACE); case 14: return (KEY_BACKSPACE);
		case 28: return (KEY_ENTER);

		case 12: return (KEY_MINUS); case 13: return (KEY_EQUAL);
		case 51: return (KEY_COMMA); case 52: return (KEY_DOT);
		case 53: return (KEY_SLASH);

		default: return (KEY_NONE);
	}
}