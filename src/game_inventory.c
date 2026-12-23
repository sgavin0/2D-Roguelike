#include <ncurses.h>
#include <assert.h>

#include "const.h"
#include "util.h"
#include "color.h"
#include "input.h"
#include "game_display.h"
#include "game_tick.h"
#include "message.h"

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

static void use_player_map(WINDOW *game_window, WINDOW *bottom_window, WINDOW *side_window, struct world_t *world, struct player_t *player) {
	static const int MAP_BORDER_MARGIN_Y = 3;
	static const int MAP_BORDER_MARGIN_X = 6;
	struct room_t *room = player->current_room;
	struct pos_t map_pos = {room->y, room->x};

	while(true) {
		wset_color_set(game_window, COLOR_SET_BORDER);
		werase(game_window);
		box(game_window, 0, 0);

		int map_y_min = 0;
		int map_x_min = 0;
		int map_y_max = ROOM_HEIGHT - 1;
		int map_x_max = ROOM_WIDTH - 1;
		if(WORLD_HEIGHT > ROOM_HEIGHT) {
			if(map_pos.y > map_y_max - MAP_BORDER_MARGIN_Y) {
				int diff = map_pos.y - map_y_max + MAP_BORDER_MARGIN_Y;
				map_y_min += diff;
				map_y_max += diff;
			}
		}
		if(WORLD_WIDTH > ROOM_WIDTH) {
			if(map_pos.x > map_x_max - MAP_BORDER_MARGIN_X) {
				int diff = map_pos.x - map_x_max + MAP_BORDER_MARGIN_X;
				map_x_min += diff;
				map_x_max += diff;
			}
		}
		if(map_y_max > WORLD_Y_MAX)
			map_y_max = WORLD_Y_MAX;
		if(map_x_max > WORLD_X_MAX)
			map_x_max = WORLD_X_MAX;
		for(int y = map_y_min; y <= map_y_max; y++) {
			for(int x = map_x_min; x <= map_x_max; x++) {
				char c = '#';
				int fg = ROOM_TYPE_FG_COLORS[world->rooms[y][x]->room_type];
				int bg = COLOR_BLACK;
				if(world->rooms[y][x]->has_been_entered)
					bg = COLOR_RED;
				wset_color(game_window, fg, bg, A_NORMAL);
				if(y == map_pos.y && x == map_pos.x) {
					c = ' ';
					wattron(game_window, A_UNDERLINE);
				}
				else if(y == room->y && x == room->x)
					c = '@';
				else if(y == WORLD_CENTER_Y && x == WORLD_CENTER_X)
					c = '0';
				else if(y - WORLD_HEIGHT / 2 == 0)
					c = '=';
				else if(x - WORLD_WIDTH / 2 == 0)
					c = '|';
				mvwaddch(game_window, y + 1 - map_y_min, x + 1 - map_x_min, c);

			}
		}

		wset_color_set(bottom_window, COLOR_SET_BORDER);
		werase(bottom_window);
		box(bottom_window, 0, 0);
		wset_color_set(bottom_window, COLOR_SET_MENU_TEXT);

		mvwprintw(bottom_window, 1, 1, "Room pos: (%d, %d)", (room->x - WORLD_WIDTH / 2) * 1, (room->y - WORLD_HEIGHT / 2) * -1);
		mvwprintw(bottom_window, 2, 1, "Map pos: (%d, %d)", (map_pos.x - WORLD_WIDTH / 2) * 1, (map_pos.y - WORLD_HEIGHT / 2) * -1);
		mvwprintw(bottom_window, 3, 1, "Room type: %s", ROOM_TYPE_NAMES[world->rooms[map_pos.y][map_pos.x]->room_type]);
		wnoutrefresh(game_window);
		wnoutrefresh(bottom_window);
		doupdate();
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

static void use_player_item(ItemType item, WINDOW *game_window, WINDOW *bottom_window, WINDOW *side_window, struct world_t *world, struct player_t *player) {
	switch(item) {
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
			player->health += 2;
			break;
		case STALL:
			environment_tick(player);
			player->items[STALL]--;
			player->moves++;
			break;
		default:
			break;
	}
	message_push(ITEM_USE_MESSAGES[item]);
}

GuiState run_inventory(WINDOW *game_window, WINDOW *bottom_window, WINDOW *side_window, 
			   struct world_t *world, struct player_t *player) {
	int selected_item_y = 0;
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
		int item_types_owned = 0;
		for(int i = 0, y = 0; i < ITEM_TYPE_COUNT; i++) {
			if(player->items[i] == 0) {
				continue;
			}
			if(y == selected_item_y) {
				wset_color(game_window, COLOR_BLUE, COLOR_BLACK, A_NORMAL);
				mvwprintw(game_window, y + 1, 2, ">");
				wset_color(game_window, COLOR_WHITE, COLOR_BLACK, A_NORMAL);
			}
			mvwprintw(game_window, y + 1, 4, "%s: %d    ", ITEM_NAMES[i], player->items[i]);
			y++;
			item_types_owned++;
		}
		wrefresh(game_window);
		wrefresh(bottom_window);
		wrefresh(side_window);
		InputType input = get_input();

		switch(input) {
			case INPUT_UP:
				if(selected_item_y != 0) {
					selected_item_y--;
				}
				break;
			case INPUT_DOWN:
				if(selected_item_y + 1 < item_types_owned) {
					selected_item_y++;
				}
				break;
			case INPUT_SELECT:
				if(item_types_owned == 0)
					return GAME_TICK;
				for(int i = 0; i < selected_item_y; i++) {
					if(i + 1 < item_types_owned)
						selected_item++;
					while(player->items[selected_item] == 0) {
						selected_item++;
					}
				}
				assert(player->items[selected_item] != 0);
				use_player_item(selected_item, game_window, bottom_window, side_window, world, player);
				return GAME_TICK;
				break;
			case INPUT_ESCAPE: case INPUT_INVENTORY:
				return GAME_TICK;
				break;
			default:
				continue;
		}
	}
}
