#pragma once
#include <ncurses.h>
#include "const.h"

void open_player_inventory(WINDOW *game_window, WINDOW *bottom_window, WINDOW *side_window, 
			   struct world_t *world, struct player_t *player);
