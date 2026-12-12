#include "ncurses.h"
#include "const.h"
#include "input.h"

// stub
GuiState run_menu(WINDOW *game_window, WINDOW *bottom_window, WINDOW *side_window) {
	werase(game_window);
	werase(bottom_window);
	werase(side_window);
	wset_color_set(game_window, COLOR_SET_BORDER);
	wset_color_set(bottom_window, COLOR_SET_BORDER);
	wset_color_set(side_window, COLOR_SET_BORDER);
	box(game_window, 0 , 0);
	box(bottom_window, 0 , 0);
	box(side_window, 0 , 0);
	wnoutrefresh(game_window);
	wnoutrefresh(bottom_window);
	wnoutrefresh(side_window);
	doupdate();

	while(true) {
		InputType input = get_input();	
		switch(input) {
			case INPUT_ESCAPE:
				return GAME_END;
			default:
				return GAME_TICK;

		}
	}
}
