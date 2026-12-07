#include "ncurses.h"
#include "const.h"
#include "input.h"

typedef enum {
	GAME_MENU_RESUME,
	GAME_MENU_QUIT,
	GAME_MENU_OPTION_COUNT
} GameMenuOptionType;

const char* GAME_MENU_OPTION_NAMES[GAME_MENU_OPTION_COUNT] = {
	[GAME_MENU_RESUME] = "Resume",
	[GAME_MENU_QUIT] = "Quit"
};

GuiState run_game_menu(WINDOW *game_window, WINDOW *bottom_window, WINDOW *side_window) {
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
		wrefresh(game_window);
		wrefresh(bottom_window);
		wrefresh(side_window);
		InputType input = get_input();
		switch(input) {
			case INPUT_UP:
				if(selected_item != 0) {
					selected_item--;
				}
				break;
			case INPUT_DOWN:
				if(selected_item + 1 < ITEM_TYPE_COUNT) {
					selected_item++;
				}
				break;
			case INPUT_SELECT:
				switch(selected_item) {
					case GAME_MENU_QUIT:
						return GAME_END;
						break;
					case GAME_MENU_RESUME:
						return GAME_TICK;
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
