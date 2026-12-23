#pragma once
#include <ncurses.h>
#include "const.h"

void set_message(char* new_message);

void display_game(WINDOW *game_window, WINDOW *bottom_window, WINDOW *side_window, struct world_t *world, struct player_t *player);
