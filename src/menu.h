#pragma once
#include "ncurses.h"
#include "const.h"

// void display_menu(WINDOW *game_window, WINDOW *bottom_window, WINDOW *side_window);
GuiState run_player_menu(WINDOW *game_window, WINDOW *bottom_window, WINDOW *side_window);
