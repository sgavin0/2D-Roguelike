#include "const.h"
#include <ctype.h>

#define KEY_ESCAPE 27
InputType get_input() {
	int c;
	c = getch();
	switch(tolower(c)) { // tolower() so caps lock isn't a problem
		case KEY_LEFT: case 'a': case 'h':
			return INPUT_LEFT;
			break;
		case KEY_UP: case 'w': case 'k':
			return INPUT_UP;
			break;
		case KEY_RIGHT: case 'd': case 'l':
			return INPUT_RIGHT;
			break;
		case KEY_DOWN: case 's': case 'j':
			return INPUT_DOWN;
			break;
		case 'q': case KEY_ESCAPE:
			return INPUT_ESCAPE;
			break;
		case 'e': case 'i':
			return INPUT_INVENTORY;
			break;
		case KEY_ENTER: case '\r': case '\n': case ' ':
			return INPUT_SELECT;
			break;
		default:
			return INPUT_NONE;
			break;
	}
}
