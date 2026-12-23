#include <stdlib.h>
#include <ncurses.h>
#include <time.h>
#include <assert.h>

#include "const.h"
#include "input.h"
#include "world_construction.h"
#include "game_tick.h"
#include "menu.h"
#include "game_display.h"
#include "game_menu.h"
#include "game_inventory.h"

int main(void)
{
	GuiState gui_state = MENU;

	srand(time(NULL));
	initscr();
	noecho();
	cbreak(); // do not buffer user input, retain ctrl-Z and ctrl-C
	keypad(stdscr, TRUE); // enables extended charater input (function keys, numpad)
	nodelay(stdscr, FALSE);
	curs_set(0); // cursor appearance (0: invisible, 1: normal, 2: strong)
	// default escdelay is 1000ms
	// can't be set to 0 because the esc key code is also used by NCURSES for certain
	// multi key inputs like arrows
	set_escdelay(25);
	if(has_colors() == false) {
		endwin();
		printf("Your terminal doesn't support colors");
		return 1;
	}
	start_color();
	WINDOW *game_window;
	WINDOW *bottom_window;
	WINDOW *side_window;
	struct world_t *world = calloc(1, sizeof(struct world_t));
	struct player_t *player = calloc(1, sizeof(struct player_t));
	game_window = newwin(ROOM_HEIGHT + 2, ROOM_WIDTH + 2, ROOM_Y_MIN, ROOM_X_MIN);
	bottom_window = newwin(ROOM_HEIGHT / 2.5 + 2, ROOM_WIDTH + ROOM_WIDTH / 2 + 5, ROOM_Y_MAX + 3, ROOM_X_MIN);
	side_window = newwin(ROOM_HEIGHT + 2, ROOM_WIDTH / 2 + 2, ROOM_Y_MIN, ROOM_X_MAX + 4);
	reset_world(world);
	reset_player(player, world);
	while(true) {
		switch(gui_state) {
			case MENU:
				gui_state = run_menu(game_window, bottom_window, side_window);
				display_game(game_window, bottom_window, side_window, world, player);
				break;
			case GAME_TICK:
				;
				InputType input = get_input();
				switch (input) {
					case INPUT_LEFT: case INPUT_UP: case INPUT_RIGHT: case INPUT_DOWN:
						bool game_has_ticked = player_tick(world, player, input);
						if(game_has_ticked)
							display_game(game_window, bottom_window, side_window, world, player);
						break;
					case INPUT_INVENTORY:
						gui_state = GAME_INVENTORY;
						break;
					case INPUT_ESCAPE:
						gui_state = GAME_MENU;
						break;
					default:
						break;
				}
				break;
			case GAME_MENU:
				gui_state = run_game_menu(world, player, game_window, bottom_window, side_window);
				display_game(game_window, bottom_window, side_window, world, player);
				break;
			case GAME_INVENTORY:
				gui_state = run_inventory(game_window, bottom_window, side_window, world, player);
				display_game(game_window, bottom_window, side_window, world, player);
				break;
			case GAME_END:
				delwin(game_window);
				delwin(bottom_window);
				delwin(side_window);
				endwin();
				free_world(world);
				free(player);
				return 0;
			}
		}
	}

