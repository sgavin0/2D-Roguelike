#pragma once
// #include <ncurses.h>
#include <ncursesw/ncurses.h>
#define A_NONE 0

void wset_color(WINDOW *win, int fg, int bg, int attrs);
