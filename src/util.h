#pragma once
#include <ncursesw/ncurses.h>
#include "const.h"

float random_float_range(float min, float max);
int random_int_range(int min, int max);
bool chance(float chance);
struct pos_t add_pos(struct pos_t pos1, struct pos_t pos2);
double distance(int y1, int x1, int y2, int x2);
int pos_in_room(int y, int x);
int pos_in_world(int y, int x);
int pos_is_room_corner(int y, int x);
int pos_is_world_corner(int y, int x);
bool pos_equal(struct pos_t pos1, struct pos_t pos2);
bool approx_equal(double d1, double d2);
int run_probability_distribution(const double* weights, int length);

