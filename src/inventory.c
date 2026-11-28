#include "const.h"
#include "util.h"
#include "color.h"
#include "input.h"
#include "gui.h"
#include "game_tick.h"
#include <ncurses.h>
#include <ncursesw/ncurses.h>

static void use_player_arrow(WINDOW *game_window, WINDOW *bottom_window, WINDOW *side_window, struct world_t *world, struct player_t *player) {
	display_game(game_window, bottom_window, side_window, world, player);

	wset_color_set(bottom_window, COLOR_SET_BORDER);
	werase(bottom_window);
	box(bottom_window, 0, 0);
	wset_color(bottom_window, COLOR_YELLOW, COLOR_BLACK, A_NORMAL);
	mvwprintw(bottom_window, 1, 1, "Select direction (left, up, right, down)");
	wrefresh(bottom_window);
	while(true) {
		InputType input = get_input();
		struct pos_t arrow_pos = {player->y, player->x};
		EntityType arrow_type = ENTITY_NONE;
		switch(input) {
			case INPUT_LEFT:
				arrow_pos = add_pos(arrow_pos, VECTOR_LEFT);
				arrow_type = ARROW_LEFT;
				break;
			case INPUT_UP:
				arrow_pos = add_pos(arrow_pos, VECTOR_UP);
				arrow_type = ARROW_UP;
				break;
			case INPUT_RIGHT:
				arrow_pos = add_pos(arrow_pos, VECTOR_RIGHT);
				arrow_type = ARROW_RIGHT;
				break;
			case INPUT_DOWN:
				arrow_pos = add_pos(arrow_pos, VECTOR_DOWN);
				arrow_type = ARROW_DOWN;
				break;
			case INPUT_ESCAPE:
				return;
			default:
				continue;
		}
		if(pos_in_room(arrow_pos.y, arrow_pos.x)) {
			player->moves++;
			environment_tick(player);
			player->current_room->entities[arrow_pos.y][arrow_pos.x] = arrow_type;
			player->items[ARROW]--;
			break;
		}
	}
}

// TODO:
//
// for now let's make the assumption that the room will be less than 40 rooms wide
// and thus horizontally will entirely fit into the window
static void use_player_map(WINDOW *game_window, WINDOW *bottom_window, WINDOW *side_window, struct world_t *world, struct player_t *player) {
	struct room_t *room = player->current_room;
	struct pos_t map_pos = {room->y, room->x};
	
	wset_color_set(game_window, COLOR_SET_BORDER);
	werase(game_window);
	box(game_window, 0, 0);

	wset_color_set(bottom_window, COLOR_SET_BORDER);
	werase(bottom_window);
	box(bottom_window, 0, 0);
	wset_color_set(bottom_window, COLOR_SET_MENU_TEXT);

	while(true) {
		mvwaddch(game_window, ROOM_HEIGHT / 2, ROOM_WIDTH / 2, '@');
		for(int row = 0; row < ROOM_HEIGHT && row < WORLD_HEIGHT; row++) {
			for(int col = 0; col < ROOM_WIDTH && col < WORLD_WIDTH; col++) {
				char c = '#';
				int fg = ROOM_TYPE_FG_COLORS[world->rooms[row][col]->room_type];
				int bg = COLOR_BLACK;
				if(world->rooms[row][col]->has_been_entered)
					bg = COLOR_RED;
				wset_color(game_window, fg, bg, A_NORMAL);
				// wset_color_set(game_window, ROOM_TYPE_COLOR_SETS[world->rooms[row][col]->room_type]);
				if(row == map_pos.y && col == map_pos.x) {
					c = ' ';
					wattron(game_window, A_UNDERLINE);
				}
				else if(row == room->y && col == room->x)
					c = '@';
				else if(row == WORLD_CENTER_Y && col == WORLD_CENTER_X)
					c = '0';
				else if(row - WORLD_HEIGHT / 2 == 0)
					c = '=';
				else if(col - WORLD_WIDTH / 2 == 0)
					c = '|';
				mvwaddch(game_window, row + 1, col + 1, c);

			}
		}
		wrefresh(game_window);

		mvwprintw(bottom_window, 1, 1, "Room pos: (%d, %d)    ", (room->x - WORLD_WIDTH / 2) * 1, (room->y - WORLD_HEIGHT / 2) * -1);
		mvwprintw(bottom_window, 2, 1, "Map pos: (%d, %d)    ", (map_pos.x - WORLD_WIDTH / 2) * 1, (map_pos.y - WORLD_HEIGHT / 2) * -1);
		mvwprintw(bottom_window, 3, 1, "Use up and down to scroll map");
		wrefresh(bottom_window);
		InputType input = get_input();
		switch(input) {
			case INPUT_LEFT:
				if(map_pos.x > WORLD_X_MIN)
					map_pos.x -= 1;
				break;
			case INPUT_UP:
				if(map_pos.y > WORLD_Y_MIN)
					map_pos.y -= 1;
				break;
			case INPUT_RIGHT:
				if(map_pos.x < WORLD_X_MAX)
					map_pos.x += 1;
				break;
			case INPUT_DOWN:
				if(map_pos.y < WORLD_Y_MAX)
					map_pos.y += 1;
				break;
			case INPUT_ESCAPE:
				return;
			default:
				continue;
		}
	}
}

static void use_player_item(ItemType selected_item, WINDOW *game_window, WINDOW *bottom_window, WINDOW *side_window, struct world_t *world, struct player_t *player) {
	switch(selected_item) {
		case MAP:
			use_player_map(game_window, bottom_window, side_window, world, player);
			break;
		case ARROW:
			use_player_arrow(game_window, bottom_window, side_window, world, player);
			break;
		case WINGS:
			player->effect_durations[FLY] += BASE_EFFECT_DURATIONS[FLY];
			player->items[WINGS]--;
			break;
		case FOOD:
			player->items[FOOD]--;
			player->health++;
			break;
		case STALL:
			environment_tick(player);
			player->items[STALL]--;
			player->moves++;
			break;
		default:
			break;
	}
}

void open_player_inventory(WINDOW *game_window, WINDOW *bottom_window, WINDOW *side_window, 
			   struct world_t *world, struct player_t *player) {
	ItemType selected_item = 0;
	while(true) {
		werase(game_window);
		werase(bottom_window);
		wset_color_set(game_window, COLOR_SET_BORDER);
		wset_color_set(bottom_window, COLOR_SET_BORDER);
		box(game_window, 0 , 0);
		box(bottom_window, 0 , 0);

		wset_color_set(bottom_window, COLOR_SET_MENU_TEXT);
		mvwprintw(bottom_window, 1, 1, "Choose item");
		for(int i = 0; i < ITEM_TYPE_COUNT; i++) {
			if(i == selected_item) {
				wset_color(game_window, COLOR_BLUE, COLOR_BLACK, A_NORMAL);
				mvwprintw(game_window, i + 1, 2, ">");
				wset_color(game_window, COLOR_WHITE, COLOR_BLACK, A_NORMAL);
			}
			mvwprintw(game_window, i + 1, 4, "%s: %d    ", ITEM_NAMES[i], player->items[i]);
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
				if(player->items[selected_item] != 0) {
					use_player_item(selected_item, game_window, bottom_window, side_window, world, player);
					return;
				}
				break;
			case INPUT_ESCAPE: case INPUT_INVENTORY:
				return;
				break;
			default:
				continue;
		}
	}
}
