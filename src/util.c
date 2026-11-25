#include <math.h>
#include <ncurses.h>
#include "const.h"
#include <stdlib.h>

// #define MAX_COLORS 8
// static short color_pairs[MAX_COLORS][MAX_COLORS];
// static short next_pair = 1;
// void wset_color(WINDOW *win, short fg, short bg)
// {
// 	if (color_pairs[fg][bg] == 0) {
// 		if (next_pair >= COLOR_PAIRS) {
// 		    return;
// 		}
// 		color_pairs[fg][bg] = next_pair;
// 		init_pair(next_pair, fg, bg);
// 		next_pair++;
// 	}
//
// 	wattron(win, COLOR_PAIR(color_pairs[fg][bg]));
// }

float random_float_range(float min, float max) {
	float scale = (float)rand() / (float)RAND_MAX;
	return min + scale * (max - min);
}

int random_int_range(int min, int max) {
	return (rand() % (max - min + 1)) + min;
}

bool chance(float chance) {
	return chance > random_float_range(0.0, 1.0);
}

struct pos_t add_pos(struct pos_t pos1, struct pos_t pos2) {
	struct pos_t new_pos = {pos1.y + pos2.y, pos1.x + pos2.x};
	return new_pos;
}

double distance(int y1, int x1, int y2, int x2) {
	return sqrt(pow(y2 - y1, 2.0) + pow(x2 - x1, 2.0));
}

int pos_in_room(int y, int x) {
	return y >= ROOM_Y_MIN && y <= ROOM_Y_MAX && x >= ROOM_X_MIN && x <= ROOM_X_MAX;
}

int pos_in_world(int y, int x) {
	return y >= WORLD_Y_MIN && y <= WORLD_Y_MAX && x >= WORLD_X_MIN && x <= WORLD_X_MAX;
}

int pos_is_room_corner(int y, int x) {
	return (y == ROOM_Y_MIN && x == ROOM_X_MIN)
		|| (y == ROOM_Y_MIN && x == ROOM_X_MAX)
		|| (y == ROOM_Y_MAX && x == ROOM_X_MAX)
		|| (y == ROOM_Y_MAX && x == ROOM_X_MIN);
}

int pos_is_world_corner(int y, int x) {
	return (y == WORLD_Y_MIN && x == WORLD_X_MIN)
		|| (y == WORLD_Y_MIN && x == WORLD_X_MAX)
		|| (y == WORLD_Y_MAX && x == WORLD_X_MAX)
		|| (y == WORLD_Y_MAX && x == WORLD_X_MIN);
}

