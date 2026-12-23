#include <ncurses.h>
#include <string.h>
#include "const.h"
#include "color.h"
#include "util.h"
#include "message.h"

void display_game(WINDOW *game_window, WINDOW *bottom_window, WINDOW *side_window,
		  struct world_t *world, struct player_t *player) {
	struct room_t *room = player->current_room;
	werase(game_window);
	werase(bottom_window);
	werase(side_window);
	wset_color_set(game_window, COLOR_SET_BORDER);
	wset_color_set(bottom_window, COLOR_SET_BORDER);
	wset_color_set(side_window, COLOR_SET_BORDER);
	box(game_window, 0 , 0);
	box(bottom_window, 0 , 0);
	box(side_window, 0 , 0);

	for(int row = 0; row < ROOM_HEIGHT; row++) {
		for(int col = 0; col < ROOM_WIDTH; col++) {
			mvwaddch(game_window, row + 1, col + 1, FLOOR_TILES[room->floor[row][col]]);
		}
	}

	for(int row = 0; row < ROOM_HEIGHT; row++) {
		for(int col = 0; col < ROOM_WIDTH; col++) {
			if(room->collectibles[row][col] != COLLECTIBLE_NONE) {
				wset_color_set(game_window, COLLECTIBLE_COLOR_SETS[room->collectibles[row][col]]);
				mvwaddch(game_window, row + 1, col + 1, COLLECTIBLE_TILES[room->collectibles[row][col]]);
			}
		}
	}

	for(int row = 0; row < ROOM_HEIGHT; row++) {
		for(int col = 0; col < ROOM_WIDTH; col++) {
			if(room->entities[row][col] != ENTITY_NONE) {
				wset_color(game_window, ENTITY_FG_COLORS[room->entities[row][col]], COLOR_BLACK, A_NORMAL);
				mvwaddch(game_window, row + 1, col + 1, ENTITY_TILES[room->entities[row][col]]);
			}
		}
	}

	wset_color(game_window, COLOR_YELLOW, COLOR_BLACK, A_NORMAL);
	mvwaddch(game_window, player->y + 1, player->x + 1, '@');

	// draw a red border on any border adjacent to an already entered room, to help the player out a little bit
	wset_color(game_window, COLOR_RED, COLOR_BLACK, A_NORMAL);
	if(pos_in_world(room->y, room->x - 1) && world->rooms[room->y][room->x - 1]->has_been_entered) {
		mvwvline(game_window, 4, 0, 0, ROOM_HEIGHT - 6);
	}
	if(pos_in_world(room->y - 1, room->x) && world->rooms[room->y - 1][room->x]->has_been_entered) {
		mvwhline(game_window, 0, 8, 0, ROOM_WIDTH - 16);
	}
	if(pos_in_world(room->y, room->x + 1) && world->rooms[room->y][room->x + 1]->has_been_entered) {
		mvwvline(game_window, 4, ROOM_WIDTH + 1, 0, ROOM_HEIGHT - 6);
	}
	if(pos_in_world(room->y + 1, room->x) && world->rooms[room->y + 1][room->x]->has_been_entered) {
		mvwhline(game_window, ROOM_HEIGHT + 1, 8, 0, ROOM_WIDTH - 16);
	}

	wset_color_set(bottom_window, COLOR_SET_MENU_TEXT);
	mvwprintw(bottom_window, 1, 1, "Room pos: (%d, %d)",
		   				(room->x - WORLD_WIDTH / 2) * 1, (room->y - WORLD_HEIGHT / 2) * -1);
	int y = 0;
	for(int i = 0; i < EFFECT_TYPE_COUNT; i++) {
		if(player->effect_durations[i] == 0) {
			continue;
		}
		mvwprintw(bottom_window, 2 + y, 1, "%s duration: %d", EFFECT_NAMES[i], player->effect_durations[i]);
		y++;
	}
	const char* message = message_pop();
	for(int i = 0; i < 3 && message != NULL; i++) {
		mvwprintw(bottom_window, 2 + y, 1, "%s", message);
		y++;
		message = message_pop();
	}
#ifdef DEBUG
	mvwprintw(bottom_window, 2 + y, 1, "DEBUG MODE");
	y++;
#endif

	wset_color_set(side_window, COLOR_SET_MENU_TEXT);
	mvwprintw(side_window, 1, 1, "Health: %d", player->health);
	mvwprintw(side_window, 3, 1, "Inventory: ");
	for(int i = 0, y = 0; i < ITEM_TYPE_COUNT; i++) {
		if(player->items[i] == 0) {
			continue;
		}
		mvwprintw(side_window, 4 + y, 1, "%s: %d", ITEM_NAMES[i], player->items[i]);
		y++;
	}

	wnoutrefresh(game_window);
	wnoutrefresh(bottom_window);
	wnoutrefresh(side_window);
	doupdate();
}
