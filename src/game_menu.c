#include "ncurses.h"
#include "const.h"
#include "input.h"
#include "world_construction.h"

typedef enum {
	RESUME,
	QUIT,
	RESET,
	GAME_MENU_OPTION_COUNT
} GameMenuOptionType;

typedef enum {
	NO_CONFIRM,
	CONFIRM,
	CONFIRMATION_MENU_OPTION_COUNT
} ConfirmationMenuOptionType;

const char* GAME_MENU_OPTION_NAMES[GAME_MENU_OPTION_COUNT] = {
	[RESUME] = "Resume",
	[QUIT] = "Quit",
	[RESET] = "Restart game"
};

const char* CONFIRMATION_MENU_OPTION_NAMES[CONFIRMATION_MENU_OPTION_COUNT] = {
	[NO_CONFIRM] = "No",
	[CONFIRM] = "Yes"
};

static bool run_confirmation_menu(const char* message, WINDOW *game_window, WINDOW *bottom_window, WINDOW *side_window) {
	ConfirmationMenuOptionType selected_item = NO_CONFIRM;
	while(true) {
		werase(game_window);
		werase(bottom_window);
		wset_color_set(game_window, COLOR_SET_BORDER);
		wset_color_set(bottom_window, COLOR_SET_BORDER);
		box(game_window, 0 , 0);
		box(bottom_window, 0 , 0);

		wset_color_set(bottom_window, COLOR_SET_MENU_TEXT);
		mvwprintw(bottom_window, 1, 1, "%s", message);

		for(int i = 0; i < CONFIRMATION_MENU_OPTION_COUNT; i++) {
			if(i == selected_item) {
				wset_color(game_window, COLOR_BLUE, COLOR_BLACK, A_NORMAL);
				mvwprintw(game_window, i + 1, 2, ">");
				wset_color(game_window, COLOR_WHITE, COLOR_BLACK, A_NORMAL);
			}
			mvwprintw(game_window, i + 1, 4, "%s", CONFIRMATION_MENU_OPTION_NAMES[i]);
		}

		wnoutrefresh(game_window);
		wnoutrefresh(bottom_window);
		doupdate();
		
		InputType input = get_input();
		switch(input) {
			case INPUT_UP:
				if(selected_item > 0)
					selected_item--;
				break;
			case INPUT_DOWN:
				if(selected_item + 1 < CONFIRMATION_MENU_OPTION_COUNT)
					selected_item++;
				break;
			case INPUT_SELECT:
				if(selected_item == CONFIRM)
					return true;
				return false;
			default:
				break;
		}
	}
}

GuiState run_game_menu(struct world_t *world, struct player_t *player, WINDOW *game_window, WINDOW *bottom_window, WINDOW *side_window) {
	GameMenuOptionType selected_item = 0;
	while(true) {
		werase(game_window);
		werase(bottom_window);
		wset_color_set(game_window, COLOR_SET_BORDER);
		wset_color_set(bottom_window, COLOR_SET_BORDER);
		box(game_window, 0 , 0);
		box(bottom_window, 0 , 0);

		wset_color_set(bottom_window, COLOR_SET_MENU_TEXT);
		mvwprintw(bottom_window, 1, 1, "Choose item");
		for(int i = 0; i < GAME_MENU_OPTION_COUNT; i++) {
			if(i == selected_item) {
				wset_color(game_window, COLOR_BLUE, COLOR_BLACK, A_NORMAL);
				mvwprintw(game_window, i + 1, 2, ">");
				wset_color(game_window, COLOR_WHITE, COLOR_BLACK, A_NORMAL);
			}
			mvwprintw(game_window, i + 1, 4, "%s", GAME_MENU_OPTION_NAMES[i]);
		}
		wnoutrefresh(game_window);
		wnoutrefresh(bottom_window);
		doupdate();
		InputType input = get_input();
		switch(input) {
			case INPUT_UP:
				if(selected_item != 0) {
					selected_item--;
				}
				break;
			case INPUT_DOWN:
				if(selected_item + 1 < GAME_MENU_OPTION_COUNT) {
					selected_item++;
				}
				break;
			case INPUT_SELECT:
				switch(selected_item) {
					case QUIT:
						if(run_confirmation_menu("Are you sure you want to quit?", game_window, bottom_window, side_window)) {
							return GAME_END;
						}
						break;
					case RESUME:
						return GAME_TICK;
						break;
					case RESET:
						if(run_confirmation_menu("Are you sure you want to restart?", game_window, bottom_window, side_window)) {
							reset_world(world);
							reset_player(player, world);
						}
						break;
					default:
						break;
				}
			case INPUT_ESCAPE: case INPUT_INVENTORY:
				return GAME_TICK;
				break;
			default:
				continue;
		}
	}
}
