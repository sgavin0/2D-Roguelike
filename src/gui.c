#include "const.h"
#include "color.h"
#include "util.h"

void display_game(WINDOW *game_window, WINDOW *bottom_window, WINDOW *side_window,
		  struct world_t *world, struct player_t *player) {
	struct room_t *room = player->current_room;
	werase(game_window);
	werase(bottom_window);
	werase(side_window);
	wset_color(game_window, COLOR_WHITE, COLOR_BLACK, A_NORMAL);
	wset_color(bottom_window, COLOR_WHITE, COLOR_BLACK, A_NORMAL);
	wset_color(side_window, COLOR_WHITE, COLOR_BLACK, A_NORMAL);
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
				wset_color(game_window, COLLECTIBLE_COLORS[room->collectibles[row][col]], COLOR_BLACK, 0);
				mvwaddch(game_window, row + 1, col + 1, COLLECTIBLE_TILES[room->collectibles[row][col]]);
			}
		}
	}

	wset_color(game_window, COLOR_RED, COLOR_BLACK, A_NORMAL);
	for(int row = 0; row < ROOM_HEIGHT; row++) {
		for(int col = 0; col < ROOM_WIDTH; col++) {
			if(room->entities[row][col] != ENTITY_NONE) {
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

	wset_color(bottom_window, COLOR_YELLOW, COLOR_BLACK, A_NORMAL);
	mvwprintw(bottom_window, 1, 1, "Room pos: (%d, %d)",
	   				(room->x - WORLD_WIDTH / 2) * 1, (room->y - WORLD_HEIGHT / 2) * -1);
	for(int i = 0; i < EFFECT_TYPE_COUNT; i++) {
		mvwprintw(bottom_window, 2 + i, 1, "%s duration: %d    ", EFFECT_NAMES[i], player->effect_durations[i]);
	}

	wset_color(side_window, COLOR_YELLOW, COLOR_BLACK, A_NORMAL);
	mvwprintw(side_window, 1, 1, "Health: %d    ", player->health);
	mvwprintw(side_window, 3, 1, "Inventory: ");
	for(int i = 0; i < ITEM_TYPE_COUNT; i++) {
		mvwprintw(side_window, 4 + i, 1, "%s: %d    ", ITEM_NAMES[i], player->items[i]);
	}

	wrefresh(game_window);
	wrefresh(bottom_window);
	wrefresh(side_window);
}
