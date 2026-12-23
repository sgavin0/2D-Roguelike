#include <ncurses.h>
#include "confirmation_menu.h"
#include "color.h"
#include "input.h"

typedef enum {
	NO_CONFIRM,
	CONFIRM,
	CONFIRMATION_MENU_OPTION_COUNT
} ConfirmationMenuOptionType;

static const char* CONFIRMATION_MENU_OPTION_NAMES[CONFIRMATION_MENU_OPTION_COUNT] = {
	[NO_CONFIRM] = "No",
	[CONFIRM] = "Yes"
};

bool run_confirmation_menu(const char* message, WINDOW *game_window, WINDOW *bottom_window, WINDOW *side_window) {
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
			case INPUT_ESCAPE:
				return false;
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
