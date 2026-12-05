#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <time.h>

#include "const.h"
#include "input.h"
#include "world_construction.h"
#include "game_tick.h"
#include "menu.h"
#include "game_display.h"
#include "game_menu.h"
#include "game_inventory.h"


// from https://tldp.org/HOWTO/NCURSES-Programming-HOWTO/windows.html
WINDOW *create_new_win(int height, int width, int starty, int startx)
{
	WINDOW *local_win;

	local_win = newwin(height, width, starty, startx);
	box(local_win, 0 , 0);		/* 0, 0 gives default characters 
					 * for the vertical and horizontal
					 * lines			*/
	wrefresh(local_win);		/* Show that box 		*/
	
	return local_win;
}

struct player_t *create_new_player(struct world_t *world) {
	struct player_t *new_player = calloc(1, sizeof(struct player_t));
	new_player->health = MAX_HEALTH;
#ifdef DEBUG
	new_player->y = 1;
	new_player->x = 1;
#else
	new_player->y = ROOM_HEIGHT / 3;
	new_player->x = ROOM_WIDTH / 3;
#endif

	new_player->moves = 1;
	new_player->current_room = world->rooms[WORLD_CENTER_Y][WORLD_CENTER_X];
	new_player->items[MAP] = 1;
#ifdef DEBUG
	new_player->items[ARROW] = 1000;
	new_player->items[FOOD] = 1000;
	new_player->items[WINGS] = 1000;
	new_player->items[STALL] = 1000;
#endif
	return new_player;
}

static GuiState gui_state = MENU;
int main(void)
{
	srand(time(NULL));
	// setup curses
	initscr(); // turn on screen
	noecho(); // do not echo user input
	cbreak(); // do not buffer user input, retain ctrl-Z and ctrl-C
	keypad(stdscr, TRUE); // enables extended charater input (function keys, numpad)
	nodelay(stdscr, FALSE);
	curs_set(0); // cursor appearance (0: invisible, 1: normal, 2: strong)
	// default is 1000ms
	// can't be set to 0 because the esc key code is also used by NCURSES for certain
	// multi key inputs like arrows
	set_escdelay(25);
	if(has_colors() == false) {
		endwin();
		printf("Your terminal doesn't support colors");
		return 1;
	}
	start_color();
	refresh();
	WINDOW *game_window = create_new_win(ROOM_HEIGHT + 2, ROOM_WIDTH + 2, ROOM_Y_MIN, ROOM_X_MIN);
	WINDOW *bottom_window = create_new_win(ROOM_HEIGHT / 2.5 + 2, ROOM_WIDTH + ROOM_WIDTH / 2 + 5, 
						ROOM_Y_MAX + 3, ROOM_X_MIN);
	WINDOW *side_window = create_new_win(ROOM_HEIGHT + 2, ROOM_WIDTH / 2 + 2, ROOM_Y_MIN, ROOM_X_MAX + 4);
	struct world_t *world = create_new_world();
	struct player_t *player = create_new_player(world);
	while(true) {
		if(gui_state == MENU) {
			gui_state = run_player_menu(game_window, bottom_window, side_window);
		} 
		if(gui_state == IN_GAME) {
			display_game(game_window, bottom_window, side_window, world, player);
			InputType input = get_input();
			switch (input) {
				case INPUT_LEFT: case INPUT_UP: case INPUT_RIGHT: case INPUT_DOWN:
					player_tick(player, world, input);
					display_game(game_window, bottom_window, side_window, world, player);
					break;
				case INPUT_INVENTORY:
					open_player_inventory(game_window, bottom_window, side_window, world, player);
					display_game(game_window, bottom_window, side_window, world, player);
					break;
				case INPUT_ESCAPE:
					gui_state = run_in_game_menu(game_window, bottom_window, side_window);
					break;
				default:
					break;
			}
		} 
		if(gui_state == GAME_END) {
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

