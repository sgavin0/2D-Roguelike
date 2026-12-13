#pragma once
#include <ncurses.h>

typedef enum {
	NO_CONFIRM,
	CONFIRM,
	CONFIRMATION_MENU_OPTION_COUNT
} ConfirmationMenuOptionType;

bool run_confirmation_menu(const char* message, WINDOW *game_window, WINDOW *bottom_window, WINDOW *side_window);
