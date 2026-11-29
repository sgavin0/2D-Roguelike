#pragma once
#include "const.h"
#include <ncursesw/ncurses.h>

struct color_set_t {
	int fg;
	int bg;
	int attrs;
};

void wset_color(WINDOW *window, int fg, int bg, int attrs);
void wset_color_set(WINDOW *window, struct color_set_t color_set);

extern const struct color_set_t COLOR_SET_BORDER;
extern const struct color_set_t COLOR_SET_MENU_TEXT;
extern const struct color_set_t COLOR_SET_VISITED_ROOM;

extern const struct color_set_t COLLECTIBLE_COLOR_SETS[COLLECTIBLE_TYPE_COUNT];
extern const int ROOM_TYPE_FG_COLORS[ROOM_TYPE_COUNT];
extern const int ENTITY_FG_COLORS[ENTITY_TYPE_COUNT];

#define COLOR_DARK_GREY 8
#define COLOR_BRIGHT_RED 9
#define COLOR_BRIGHT_GREEN 10
#define COLOR_BRIGHT_YELLOW 11
#define COLOR_BRIGHT_BLUE 12
#define COLOR_BRIGHT_MAGENTA 13
#define COLOR_BRIGHT_CYAN 14
#define COLOR_BRIGHT_WHITE 15
#define GET_6x6_COLOR(r, g, b) 16 + 36 * r + 6 * g + b

