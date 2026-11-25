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

// TODO: make this work for extended colors
// (that aren't 0000 0001, 0000 0002 up to 0000 0008, currently those work fine)
// it seems to be because of NCURSES_EXT_COLORS not being defined
/*
#ifdef NCURSES_EXT_COLORS
    printf("NCURSES_EXT_COLORS is defined (version %d)\n", NCURSES_EXT_COLORS);
#else
    printf("NCURSES_EXT_COLORS is NOT defined!\n");
#endif
*/
void wset_color(WINDOW *window, int fg, int bg, int attrs) {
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
const struct color_set_t COLOR_SET_ENTITIES = COLOR_SET_RED_BLACK_NORMAL;
const struct color_set_t COLOR_SET_VISITIED_ROOM = COLOR_SET_RED_BLACK_NORMAL;
const struct color_set_t COLOR_SET_PLAYER = COLOR_SET_YELLOW_BLACK_NORMAL;

static const struct color_set_t COLOR_SET_ARROW = COLOR_SET_BLUE_BLACK_NORMAL;
static const struct color_set_t COLOR_SET_FOOD = COLOR_SET_GREEN_BLACK_NORMAL;
static const struct color_set_t COLOR_SET_WINGS = COLOR_SET_MAGENTA_BLACK_NORMAL;
static const struct color_set_t COLOR_SET_NATURAL_REGEN = COLOR_SET_CYAN_BLACK_NORMAL;
static const struct color_set_t COLOR_SET_STALL = COLOR_SET_GREEN_BLACK_NORMAL;
const struct color_set_t COLLECTIBLE_COLOR_SETS[COLLECTIBLE_TYPE_COUNT] = {COLOR_SET_BORDER, COLOR_SET_ARROW, COLOR_SET_WINGS, COLOR_SET_FOOD, COLOR_SET_STALL, COLOR_SET_NATURAL_REGEN};

static const struct color_set_t COLOR_SET_ROOM_HOME = COLOR_SET_BLUE_BLACK_NORMAL;
static const struct color_set_t COLOR_SET_ROOM_DEFAULT = COLOR_SET_WHITE_BLACK_NORMAL;
static const struct color_set_t COLOR_SET_ROOM_STORE = COLOR_SET_GREEN_BLACK_NORMAL;
static const struct color_set_t COLOR_SET_ROOM_HELL = COLOR_SET_RED_BLACK_NORMAL;
static const struct color_set_t COLOR_SET_ROOM_OASIS = COLOR_SET_YELLOW_BLACK_NORMAL;
const struct color_set_t ROOM_TYPE_COLOR_SETS[ROOM_TYPE_COUNT] = {COLOR_SET_ROOM_HOME, COLOR_SET_ROOM_DEFAULT, COLOR_SET_ROOM_STORE, COLOR_SET_ROOM_HELL, COLOR_SET_ROOM_OASIS};
