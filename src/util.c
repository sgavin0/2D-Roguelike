#include <math.h>
#include <ncurses.h>
#include "const.h"
#include <stdlib.h>
#include "assert.h"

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

bool pos_equal(struct pos_t pos1, struct pos_t pos2) {
	return pos1.y == pos2.y && pos1.x == pos2.x;
}

static const double TOLERANCE = 0.1;
bool approx_equal(double d1, double d2) {
	return fabs(d1 - d2) <= TOLERANCE;
}

int run_probability_distribution(const double* weights, int length) {
	double normalized_weights[length];
	double sum = 0;
	for(int i = 0; i < length; i++) {
		sum += weights[i];
	}
	for(int i = 0; i < length; i++) {
		normalized_weights[i] = weights[i] / sum;
	}
	#ifdef DEBUG
	double new_sum = 0;
	for(int i = 0; i < length; i++) {
		new_sum += normalized_weights[i];
	}
	assert(approx_equal(new_sum, 1.0));
	#endif

	double weight_left = 1;
	for(int i = 0; i < length; i++) {
		if(chance(normalized_weights[i] / weight_left)) {
			return i;
		}
		weight_left -= normalized_weights[i];
		assert(weight_left > 0);
	}
	return -1;
}
