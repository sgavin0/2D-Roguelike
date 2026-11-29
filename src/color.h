#pragma once
#include <ncursesw/ncurses.h>

struct color_set_t {
	int fg;
	int bg;
	int attrs;
};

struct color_pair {
	int fg;
	int bg;
};

void wset_color(WINDOW *window, int fg, int bg, int attrs);
void wset_color_set(WINDOW *window, struct color_set_t color_set);

#define COLOR_DARK_GREY 8
#define COLOR_BRIGHT_RED 9
#define COLOR_BRIGHT_GREEN 10
#define COLOR_BRIGHT_YELLOW 11
#define COLOR_BRIGHT_BLUE 12
#define COLOR_BRIGHT_MAGENTA 13
#define COLOR_BRIGHT_CYAN 14
#define COLOR_BRIGHT_WHITE 15
#define GET_6x6_COLOR(r, g, b) 16 + 36 * r + 6 * g + b

