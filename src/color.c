#include "const.h"
#include <ncurses.h>
#define _XOPEN_SOURCE_EXTENDED
#include <ncursesw/ncurses.h>
#include <stddef.h>
#include "color.h"
#define MAX_COLOR_PAIRS 1000

struct color_pair {
	int fg;
	int bg;
};

static struct color_pair color_pairs[MAX_COLOR_PAIRS];
static int color_pair_count = 0;

/*
UPDATE ON EXTENDED COLORS
I seem to not have understood how they work

There are standard color codes from 0 - 256 and past that, if you want extra colors, you
must do init_extended_color(custom_color, r, g, b), custom_color being an int, and then you can
use that int just like any other color defined in NCURSES

0-7: COLOR_BLACK, COLOR_RED, COLOR_GREEN, COLOR_YELLOW, COLOR_BLUE, COLOR_MAGENTA, COLOR_CYAN, COLOR_WHITE
8-15: High intensity versions of 0-7
16-231: 6x6x6 RGB Color Cube    16 + 36r + 6g + b
232-255: Grayscale ramp (232 is near black, 255 is near white)
 * */

void wset_color(WINDOW *window, int fg, int bg, int attrs) {
	// reset previous attributes as well, do attrset and not attron
	wattrset(window, attrs);

	for (int i = 0; i < color_pair_count; i++) {
		if (fg == color_pairs[i].fg && bg == color_pairs[i].bg) {
			wcolor_set(window, i + 1, NULL);
			return;
		}
	}

	int new_pair = color_pair_count + 1;
	if (new_pair >= COLOR_PAIRS || color_pair_count >= MAX_COLOR_PAIRS) {
		return;
	}

	if (init_extended_pair(new_pair, fg, bg) == OK) {
		color_pairs[color_pair_count].fg = fg;
		color_pairs[color_pair_count].bg = bg;
		color_pair_count++;
		wcolor_set(window, new_pair, NULL);
	}
}

void wset_color_set(WINDOW *window, struct color_set_t color_set) {
	wset_color(window, color_set.fg, color_set.bg, color_set.attrs);
}

static const struct color_set_t COLOR_SET_WHITE_BLACK_NORMAL = {COLOR_WHITE, COLOR_BLACK, A_NORMAL};
static const struct color_set_t COLOR_SET_GREEN_BLACK_NORMAL = {COLOR_GREEN, COLOR_BLACK, A_NORMAL};
static const struct color_set_t COLOR_SET_BLUE_BLACK_NORMAL = {COLOR_BLUE, COLOR_BLACK, A_NORMAL};
static const struct color_set_t COLOR_SET_MAGENTA_BLACK_NORMAL = {COLOR_MAGENTA, COLOR_BLACK, A_NORMAL};
static const struct color_set_t COLOR_SET_CYAN_BLACK_NORMAL = {COLOR_CYAN, COLOR_BLACK, A_NORMAL};
static const struct color_set_t COLOR_SET_RED_BLACK_NORMAL = {COLOR_RED, COLOR_BLACK, A_NORMAL};
static const struct color_set_t COLOR_SET_YELLOW_BLACK_NORMAL = {COLOR_YELLOW, COLOR_BLACK, A_NORMAL};

static const struct color_set_t COLOR_SET_WHITE_BLACK_BOLD = {COLOR_WHITE, COLOR_BLACK, A_BOLD};
static const struct color_set_t COLOR_SET_GREEN_BLACK_BOLD = {COLOR_GREEN, COLOR_BLACK, A_BOLD};
static const struct color_set_t COLOR_SET_BLUE_BLACK_BOLD = {COLOR_BLUE, COLOR_BLACK, A_BOLD};
static const struct color_set_t COLOR_SET_MAGENTA_BLACK_BOLD = {COLOR_MAGENTA, COLOR_BLACK, A_BOLD};
static const struct color_set_t COLOR_SET_CYAN_BLACK_BOLD = {COLOR_CYAN, COLOR_BLACK, A_BOLD};
static const struct color_set_t COLOR_SET_RED_BLACK_BOLD = {COLOR_RED, COLOR_BLACK, A_BOLD};
static const struct color_set_t COLOR_SET_YELLOW_BLACK_BOLD = {COLOR_YELLOW, COLOR_BLACK, A_BOLD};

const struct color_set_t COLOR_SET_BORDER = COLOR_SET_WHITE_BLACK_NORMAL;
const struct color_set_t COLOR_SET_MENU_TEXT = COLOR_SET_YELLOW_BLACK_BOLD;
const struct color_set_t COLOR_SET_VISITIED_ROOM = COLOR_SET_RED_BLACK_NORMAL;
const struct color_set_t COLOR_SET_PLAYER = COLOR_SET_YELLOW_BLACK_NORMAL;

const int ENTITY_FG_COLORS[ENTITY_TYPE_COUNT] = {-1, COLOR_RED, COLOR_RED, COLOR_RED, get_6x6_color(1, 0, 1), COLOR_RED, COLOR_BRIGHT_RED, COLOR_RED, COLOR_RED, COLOR_RED, COLOR_RED};

static const struct color_set_t COLOR_SET_ARROW = COLOR_SET_BLUE_BLACK_NORMAL;
static const struct color_set_t COLOR_SET_FOOD = COLOR_SET_GREEN_BLACK_NORMAL;
static const struct color_set_t COLOR_SET_WINGS = COLOR_SET_MAGENTA_BLACK_NORMAL;
static const struct color_set_t COLOR_SET_NATURAL_REGEN = COLOR_SET_CYAN_BLACK_NORMAL;
static const struct color_set_t COLOR_SET_STALL = COLOR_SET_GREEN_BLACK_NORMAL;
const struct color_set_t COLLECTIBLE_COLOR_SETS[COLLECTIBLE_TYPE_COUNT] = {COLOR_SET_BORDER, COLOR_SET_ARROW, COLOR_SET_WINGS, COLOR_SET_FOOD, COLOR_SET_STALL, COLOR_SET_NATURAL_REGEN};

const int ROOM_TYPE_FG_COLORS[ROOM_TYPE_COUNT] = {COLOR_BLUE, COLOR_WHITE, COLOR_GREEN, COLOR_RED, COLOR_YELLOW};
