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
extern const struct color_set_t COLOR_SET_ENTITIES;
extern const struct color_set_t COLOR_SET_VISITED_ROOM;

extern const struct color_set_t COLLECTIBLE_COLOR_SETS[COLLECTIBLE_TYPE_COUNT];
extern const int ROOM_TYPE_FG_COLORS[ROOM_TYPE_COUNT];
