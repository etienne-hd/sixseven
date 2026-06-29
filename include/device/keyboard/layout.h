#ifndef LAYOUT_H
# define LAYOUT_H
# include "types.h"

enum keyboard_keys {
	KEY_NONE,

	KEY_A, KEY_B, KEY_C, KEY_D,
	KEY_E, KEY_F, KEY_G, KEY_H,
	KEY_I, KEY_J, KEY_K, KEY_L,
	KEY_M, KEY_N, KEY_O, KEY_P,
	KEY_Q, KEY_R, KEY_S, KEY_T,
	KEY_U, KEY_V, KEY_W, KEY_X,
	KEY_Y, KEY_Z,

	KEY_a, KEY_b, KEY_c, KEY_d,
	KEY_e, KEY_f, KEY_g, KEY_h,
	KEY_i, KEY_j, KEY_k, KEY_l,
	KEY_m, KEY_n, KEY_o, KEY_p,
	KEY_q, KEY_r, KEY_s, KEY_t,
	KEY_u, KEY_v, KEY_w, KEY_x,
	KEY_y, KEY_z,

	KEY_0, KEY_1, KEY_2, KEY_3,
	KEY_4, KEY_5, KEY_6, KEY_7,
	KEY_8, KEY_9,

	KEY_EXCLAMATION_MARK, KEY_AT, KEY_NUMBER_SIGN, KEY_DOLLAR,
	KEY_PERCENT, KEY_CIRCUMFLEX, KEY_AMPERSAND, KEY_ASTERISK,
	KEY_OPEN_PARENTHESIS, KEY_CLOSE_PARENTHESIS, KEY_MINUS, KEY_PLUS,
	KEY_UNDERSCORE, KEY_EQUAL, KEY_COMMA, KEY_DOT,
	KEY_LESS_THAN, KEY_GREATER_THAN, KEY_QUESTION_MARK, KEY_SLASH,

	KEY_SPACE, KEY_BACKSPACE, KEY_ENTER,
};

u8 layout_translate(enum keyboard_keys key);

// layout
enum keyboard_keys layout_qwerty(u8 keycode, u8 *keymaps);

#endif