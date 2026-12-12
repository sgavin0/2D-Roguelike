#pragma once
#include "ncurses.h"
#include "const.h"

GuiState run_game_menu(struct world_t *world, struct player_t *player, WINDOW *game_window, WINDOW *bottom_window, WINDOW *side_window);
