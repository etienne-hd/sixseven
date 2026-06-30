#include "device/keyboard/layout.h"

enum keyboard_keys layout_azerty(u8 keycode, u8 last_keycode, u8 *keymaps)
{
	// Modifier
	if (keycode == 96)
		return (KEY_MODIFIER);
	if (last_keycode == 96)
	{
		switch (keycode)
		{
			case 75: return (KEY_ARROW_LEFT); case 77: return (KEY_ARROW_RIGHT);
			case 72: return (KEY_ARROW_UP); case 80: return (KEY_ARROW_DOWN);

			case 82: return (KEY_INSERT); case 71: return (KEY_HOME);
			case 73: return (KEY_PAGE_UP); case 81: return (KEY_PAGE_DOWN);
			case 83: return (KEY_DELETE); case 79: return (KEY_END);

			case 32: return (KEY_VOLUME_MUTE);
			case 46: return (KEY_VOLUME_DOWN); case 48: return (KEY_VOLUME_UP);

			case 53: return (KEY_SLASH);
			case 28: return (KEY_ENTER); case 29: return (KEY_CTRL);
			case 93: return (KEY_MENU);
			case 56: return (KEY_ALT_GR);
			case 91: return (KEY_SUPER);
			default: return (KEY_NONE);
		}
	}

	// Shift
	else if (keymaps && keymaps[42])
	{
		switch (keycode)
		{
			case 16: return (KEY_A); case 17: return (KEY_Z);
			case 18: return (KEY_E); case 19: return (KEY_R);
			case 20: return (KEY_T); case 21: return (KEY_Y);
			case 22: return (KEY_U); case 23: return (KEY_I);
			case 24: return (KEY_O); case 25: return (KEY_P);
			case 30: return (KEY_Q); case 31: return (KEY_S);
			case 32: return (KEY_D); case 33: return (KEY_F);
			case 34: return (KEY_G); case 35: return (KEY_H);
			case 36: return (KEY_J); case 37: return (KEY_K);
			case 38: return (KEY_L); case 44: return (KEY_W); 
			case 45: return (KEY_X); case 46: return (KEY_C); 
			case 47: return (KEY_V); case 48: return (KEY_B); 
			case 49: return (KEY_N); case 50: return (KEY_M);

			case 2: return (KEY_EXCLAMATION_MARK); case 3: return (KEY_AT);
			case 4: return (KEY_NUMBER_SIGN); case 5: return (KEY_DOLLAR);
			case 6: return (KEY_PERCENT); case 7: return (KEY_CIRCUMFLEX);
			case 8: return (KEY_AMPERSAND); case 9: return (KEY_ASTERISK);

			case 10: return (KEY_OPEN_PARENTHESIS); case 11: return (KEY_CLOSE_PARENTHESIS);
			case 26: return (KEY_OPEN_BRACE); case 27: return (KEY_CLOSE_BRACE);

			case 12: return (KEY_UNDERSCORE); case 13: return (KEY_PLUS);
			case 51: return (KEY_LESS_THAN); case 52: return (KEY_GREATER_THAN);
			case 53: return (KEY_QUESTION_MARK);

			case 43: return (KEY_VERTICAL_BAR);

			case 39: return (KEY_COLON); case 40: return (KEY_DOUBLE_QUOTE);

			case 41: return (KEY_TILDE);
		}
	}

	switch (keycode)
	{
		case 16: return (KEY_a); case 17: return (KEY_z);
		case 18: return (KEY_e); case 19: return (KEY_r);
		case 20: return (KEY_t); case 21: return (KEY_y);
		case 22: return (KEY_u); case 23: return (KEY_i);
		case 24: return (KEY_o); case 25: return (KEY_p);
		case 30: return (KEY_q); case 31: return (KEY_s);
		case 32: return (KEY_d); case 33: return (KEY_f);
		case 34: return (KEY_g); case 35: return (KEY_h);
		case 36: return (KEY_j); case 37: return (KEY_k);
		case 38: return (KEY_l); case 44: return (KEY_w); 
		case 45: return (KEY_x); case 46: return (KEY_c); 
		case 47: return (KEY_v); case 48: return (KEY_b); 
		case 49: return (KEY_n); case 50: return (KEY_m);
	
		case 2: return (KEY_1); case 3: return (KEY_2);
		case 4: return (KEY_3); case 5: return (KEY_4);
		case 6: return (KEY_5); case 7: return (KEY_6);
		case 8: return (KEY_7); case 9: return (KEY_8);
		case 10: return (KEY_9); case 11: return (KEY_0);
	
		case 79: return (KEY_1); case 80: return (KEY_2);
		case 81: return (KEY_3); case 75: return (KEY_4);
		case 76: return (KEY_5); case 77: return (KEY_6);
		case 71: return (KEY_7); case 72: return (KEY_8);
		case 73: return (KEY_9); case 82: return (KEY_0);
	
		case 1: return (KEY_ESCAPE);
	
		case 57: return (KEY_SPACE); case 14: return (KEY_BACKSPACE);
		case 28: return (KEY_ENTER);
	
		case 12: return (KEY_MINUS); case 13: return (KEY_EQUAL);
		case 51: return (KEY_COMMA); case 52: return (KEY_DOT);
		case 53: return (KEY_SLASH);
	
		case 26: return (KEY_OPEN_BRACKET); case 27: return (KEY_CLOSE_BRACKET);
	
		case 39: return (KEY_SEMICOLON); case 40: return (KEY_SINGLE_QUOTE);
	
		case 43: return (KEY_BACKSLASH);
	
		case 41: return (KEY_GRAVE_ACCENT);
	
		case 74: return (KEY_MINUS); case 78: return (KEY_PLUS);
		case 55: return (KEY_ASTERISK); 
		case 83: return (KEY_DOT);
		case 42: return (KEY_SHIFT);
		case 54: return (KEY_SHIFT);
		case 58: return (KEY_CAPS_LOCK);
		case 15: return (KEY_TAB);
		case 29: return (KEY_CTRL);
		case 56: return (KEY_ALT);
		case 69: return (KEY_NUM_LOCK);
	
		case 59: return (KEY_F1); case 60: return (KEY_F2);
		case 61: return (KEY_F3); case 62: return (KEY_F4);
		case 63: return (KEY_F5); case 64: return (KEY_F6);
		case 65: return (KEY_F7); case 66: return (KEY_F8);
		case 67: return (KEY_F9); case 68: return (KEY_F10);
		case 87: return (KEY_F11); case 88: return (KEY_F12);
	
		default: return (KEY_NONE);
	}
}