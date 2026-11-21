/*
WINDOWS:
gcc roguelike.c -o roguelike.exe -L. -l:pdcurses.a
MACOS or LINUX:
gcc roguelike.c -o roguelike -lncurses -lm
 */
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <string.h>
#include <time.h>

#include "const.h"
#include "util.h"
#include "input.h"
#include "world_construction.h"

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
	// new_player->y = ROOM_HEIGHT / 3;
	// new_player->x = ROOM_WIDTH / 3;
	new_player->y = 1;
	new_player->x = 1;
	new_player->moves = 1;
	new_player->current_room = world->rooms[WORLD_CENTER_Y][WORLD_CENTER_X];
	return new_player;
}

EntityType get_entity(int i, struct room_t *room, struct pos_t *out_pos) {
	for(int row = 0; row < ROOM_HEIGHT; row++) {
		for(int col = 0; col < ROOM_WIDTH; col++) {
			if(room->entities[row][col] != ENTITY_NONE) {
				i--;
				if(i < 0) {
					out_pos->y = row;
					out_pos->x = col;
					return room->entities[row][col];
				}
			}
		}
	}

	return ENTITY_NONE;
}

void check_player_collision(struct player_t *player) {
	switch (player->current_room->entities[player->y][player->x]) {
		case ENTITY_NONE:
			break;
		case CREATURE: case AGILE:
		case ARROW_LEFT: case ARROW_UP: case ARROW_RIGHT: case ARROW_DOWN:
			player->health -= 1;
			break;
		case BRUTE:
			player->health -= 2;
			break;
		default:
			break;
	}
	player->current_room->entities[player->y][player->x] = ENTITY_NONE;
}

void check_player_pickup(struct player_t *player) {
	int collectible = player->current_room->collectibles[player->y][player->x];
	if(COLLECTIBLE_PICKUPS[collectible] != ITEM_NONE) {
		player->items[COLLECTIBLE_PICKUPS[collectible]]++;
	}
	if(COLLECTIBLE_EFFECTS[collectible] != EFFECT_NONE) {
		player->effect_durations[COLLECTIBLE_EFFECTS[collectible]] += BASE_EFFECT_DURATIONS[COLLECTIBLE_EFFECTS[collectible]];
	}
	player->current_room->collectibles[player->y][player->x] = COLLECTIBLE_NONE;
}

void update_entity(struct player_t *player, EntityType entity_type, struct pos_t entity_pos) {
	if(entity_type == ARROW_LEFT || entity_type == ARROW_UP
				|| entity_type == ARROW_RIGHT || entity_type == ARROW_DOWN
	) {
		struct pos_t new_pos;
		switch (entity_type) {
			case ARROW_LEFT:
				new_pos = add_pos(entity_pos, VECTOR_LEFT);
				break;
			case ARROW_UP:
				new_pos = add_pos(entity_pos, VECTOR_UP);
				break;
			case ARROW_RIGHT:
				new_pos = add_pos(entity_pos, VECTOR_RIGHT);
				break;
			case ARROW_DOWN:
				new_pos = add_pos(entity_pos, VECTOR_DOWN);
				break;
			default:
				break;
		}
		player->current_room->entities[entity_pos.y][entity_pos.x] = ENTITY_NONE;
		if(!pos_in_room(new_pos.y, new_pos.x)) {
			return;
		}
		if(player->current_room->entities[new_pos.y][new_pos.x] != ENTITY_NONE)
			player->current_room->entities[new_pos.y][new_pos.x] = ENTITY_NONE;
		player->current_room->entities[new_pos.y][new_pos.x] = entity_type;
		return;
	}

	if(entity_type == TURRET) {
		struct pos_t arrow_pos;
		EntityType entity_type = ENTITY_NONE;
		if((player->moves + 3) % 4 == 0) {
			arrow_pos = add_pos(entity_pos, VECTOR_LEFT);
			entity_type = ARROW_LEFT;
		} else if((player->moves + 2) % 4 == 0) {
			arrow_pos = add_pos(entity_pos, VECTOR_UP);
			entity_type = ARROW_UP;
		} else if((player->moves + 1) % 4 == 0) {
			arrow_pos = add_pos(entity_pos, VECTOR_RIGHT);
			entity_type = ARROW_RIGHT;
		} else if((player->moves + 0) % 4 == 0) {
			arrow_pos = add_pos(entity_pos, VECTOR_DOWN);
			entity_type = ARROW_DOWN;
		}
		if(pos_in_room(arrow_pos.y, arrow_pos.x)) {
			player->current_room->entities[arrow_pos.y][arrow_pos.x] = entity_type;
		}
		return;
	}

	int num_possible_moves = entity_type == AGILE ? 8 : 4;
	struct pos_t possible_moves[num_possible_moves];
	if(num_possible_moves == 8) {
		possible_moves[0] = add_pos(entity_pos, VECTOR_LEFT);
		possible_moves[1] = add_pos(entity_pos, VECTOR_UP_LEFT);
		possible_moves[2] = add_pos(entity_pos, VECTOR_UP);
		possible_moves[3] = add_pos(entity_pos, VECTOR_UP_RIGHT);
		possible_moves[4] = add_pos(entity_pos, VECTOR_RIGHT);
		possible_moves[5] = add_pos(entity_pos, VECTOR_DOWN_RIGHT);
		possible_moves[6] = add_pos(entity_pos, VECTOR_DOWN);
		possible_moves[7] = add_pos(entity_pos, VECTOR_DOWN_LEFT);
	} else {
		possible_moves[0] = add_pos(entity_pos, VECTOR_LEFT);
		possible_moves[1] = add_pos(entity_pos, VECTOR_UP);
		possible_moves[2] = add_pos(entity_pos, VECTOR_RIGHT);
		possible_moves[3] = add_pos(entity_pos, VECTOR_DOWN);
	}

	double current_distance = distance(entity_pos.y, entity_pos.x, player->y, player->x);
	double min_distance = current_distance;
	struct pos_t best_move = {-1, -1};
	for(int i = 0; i < num_possible_moves; i++) {
		if(!pos_in_room(possible_moves[i].y, possible_moves[i].x)
					|| player->current_room->floor[possible_moves[i].y][possible_moves[i].x] != PATH
					|| player->current_room->entities[possible_moves[i].y][possible_moves[i].x] != ENTITY_NONE
		) {
			continue;
		}
		double new_distance = distance(possible_moves[i].y, possible_moves[i].x, player->y, player->x);
		if(new_distance < min_distance) {
			min_distance = new_distance;
			best_move = possible_moves[i];
		}
	}

	// The brute is designed to sometimes walk off the map since it's dumb and stupid
	// The idea came from a glitch in the OG version

	// Originally it would just go whichever way was closest to the player but it died too often
	// Instead we let the brute check all 4 directions and check if they are open and are closer to the player,
	// just like with the other mobs, and if the brute finds a valid direction we move the brute there
	// if no, we do one last check to make sure it isn't being blocked by another entity. If still no,
	// remove the brute.
	if(current_distance == min_distance && entity_type == BRUTE) {
		bool clear_brute = true;
		for(int i = 0; i < num_possible_moves; i++) {
			if(!pos_in_room(possible_moves[i].y, possible_moves[i].x)) {
				continue;
			}
			// if another entity is blocking the brute, make sure it isn't cleared
			if(player->current_room->entities[possible_moves[i].y][possible_moves[i].x] != ENTITY_NONE 
			&& distance(possible_moves[i].y, possible_moves[i].x, player->y, player->x) < min_distance
			) {
				clear_brute = false;
			}
		}
		if(clear_brute) {
			player->current_room->entities[entity_pos.y][entity_pos.x] = ENTITY_NONE;
			return;
		}
	}
	if(current_distance != min_distance) {
		player->current_room->entities[entity_pos.y][entity_pos.x] = ENTITY_NONE;
		player->current_room->entities[best_move.y][best_move.x] = entity_type;
	}

}

void environment_tick(struct player_t *player) {
	check_player_collision(player);

	struct room_t *room = player->current_room;
	struct room_t old_room;
	memcpy(&old_room, room, sizeof(struct room_t));
	struct pos_t entity_pos;
	for(int i = 0; get_entity(i, &old_room, &entity_pos) != ENTITY_NONE; i++) {
		// use the old room when calling update_entity(), that way we don't count mobs twice
		EntityType entity_type = get_entity(i, &old_room, &entity_pos);
		update_entity(player, entity_type, entity_pos);
	}

	check_player_collision(player);
	check_player_pickup(player);
	
}

void move_player(struct player_t *player, struct world_t *world, InputType input) {
	struct room_t *room = player->current_room;
	room->has_been_entered = TRUE;

	int movement_x = 0;
	int movement_y = 0;
	if(input == INPUT_LEFT) {
		movement_x = -1;
	}
	if(input == INPUT_UP) {
		movement_y = -1;
	}
	if(input == INPUT_RIGHT) {
		movement_x = 1;
	}
	if(input == INPUT_DOWN) {
		movement_y = 1;
	}
	if(pos_in_room(player->y + movement_y, player->x + movement_x)) {
		if(room->floor[player->y + movement_y][player->x + movement_x] != PATH && player->effect_durations[FLY] == 0) {
			return;
		}
		room->floor[player->y][player->x] = FLOOR_NONE;
		player->y += movement_y;
		player->x += movement_x;
	}
	else if(pos_in_world(room->y + movement_y, room->x + movement_x)) {
		struct room_t *new_room = world->rooms[room->y + movement_y][room->x + movement_x];
		int new_y = player->y;
		int new_x = player->x;
		if(movement_x == 0) {
			new_y = ROOM_Y_MAX - player->y;
		} else {
			new_x = ROOM_X_MAX - player->x;
		}
		if(new_room->floor[new_y][new_x] == PATH || player->effect_durations[FLY] > 0) {
			room->floor[player->y][player->x] = FLOOR_NONE;
			player->y = new_y;
			player->x = new_x;
			if(!new_room->has_been_entered) {
				place_room_entities(new_room, player);
				place_room_collectibles(new_room, player);
			}
			player->current_room = new_room;
			player->effect_durations[NATURAL_REGEN] = 0;
		} else {
			return;
		}
	}
	environment_tick(player);
	for(int i = 0; i < EFFECT_TYPE_COUNT; i++) {
		if(player->effect_durations[i] > 0) {
			player->effect_durations[i]--;
			player->elapsed_effect_durations[i]++;
		}
	}
	if(player->effect_durations[NATURAL_REGEN] && player->elapsed_effect_durations[NATURAL_REGEN] % 30 == 0 && player->health < MAX_HEALTH) {
		player->health++;
	}
	player->moves++;
}

void display_game(WINDOW *game_window, WINDOW *bottom_window, WINDOW *side_window,
		  struct world_t *world, struct player_t *player) {
	struct room_t *room = player->current_room;
	werase(game_window);
	werase(bottom_window);
	werase(side_window);
	wset_color(game_window, COLOR_WHITE, COLOR_BLACK);
	wset_color(bottom_window, COLOR_WHITE, COLOR_BLACK);
	wset_color(side_window, COLOR_WHITE, COLOR_BLACK);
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
				wset_color(game_window, COLLECTIBLE_COLORS[room->collectibles[row][col]], COLOR_BLACK);
				mvwaddch(game_window, row + 1, col + 1, COLLECTIBLE_TILES[room->collectibles[row][col]]);
			}
		}
	}

	wset_color(game_window, COLOR_RED, COLOR_BLACK);
	for(int row = 0; row < ROOM_HEIGHT; row++) {
		for(int col = 0; col < ROOM_WIDTH; col++) {
			if(room->entities[row][col] != ENTITY_NONE) {
				mvwaddch(game_window, row + 1, col + 1, ENTITY_TILES[room->entities[row][col]]);
			}
		}
	}

	wset_color(game_window, COLOR_YELLOW, COLOR_BLACK);
	mvwaddch(game_window, player->y + 1, player->x + 1, '@');
	// draw a red border on any border adjacent to an already entered room, to help the player out a little bit
	wset_color(game_window, COLOR_RED, COLOR_BLACK);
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

	wattron(bottom_window, A_BOLD);
	wset_color(bottom_window, COLOR_YELLOW, COLOR_BLACK);
	mvwprintw(bottom_window, 1, 1, "Room pos: (%d, %d)",
	   				(room->x - WORLD_WIDTH / 2) * 1, (room->y - WORLD_HEIGHT / 2) * -1);
	for(int i = 0; i < EFFECT_TYPE_COUNT; i++) {
		mvwprintw(bottom_window, 2 + i, 1, "%s duration: %d    ", EFFECT_NAMES[i], player->effect_durations[i]);
	}

	wattron(side_window, A_BOLD);
	wset_color(side_window, COLOR_YELLOW, COLOR_BLACK);
	mvwprintw(side_window, 1, 1, "Health: %d    ", player->health);
	mvwprintw(side_window, 3, 1, "Inventory: ");
	for(int i = 0; i < ITEM_TYPE_COUNT; i++) {
		mvwprintw(side_window, 4 + i, 1, "%s: %d    ", ITEM_NAMES[i], player->items[i]);
	}

	wrefresh(game_window);
	wrefresh(bottom_window);
	wrefresh(side_window);
}

void use_player_arrow(WINDOW *game_window, WINDOW *bottom_window, WINDOW *side_window, struct world_t *world, struct player_t *player) {
	display_game(game_window, bottom_window, side_window, world, player);

	wset_color(bottom_window, COLOR_WHITE, COLOR_BLACK);
	werase(bottom_window);
	box(bottom_window, 0, 0);
	wset_color(bottom_window, COLOR_YELLOW, COLOR_BLACK);
	wattron(bottom_window, A_BOLD);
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

void use_player_item(ItemType selected_item, WINDOW *game_window, WINDOW *bottom_window, WINDOW *side_window, struct world_t *world, struct player_t *player) {
	switch(selected_item) {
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
		werase(side_window);
		wset_color(game_window, COLOR_WHITE, COLOR_BLACK);
		wset_color(bottom_window, COLOR_WHITE, COLOR_BLACK);
		wset_color(side_window, COLOR_WHITE, COLOR_BLACK);
		box(game_window, 0 , 0);
		box(bottom_window, 0 , 0);
		box(side_window, 0 , 0);

		wset_color(bottom_window, COLOR_YELLOW, COLOR_BLACK);
		wattron(bottom_window, A_BOLD);
		mvwprintw(bottom_window, 1, 1, "Choose item");
		for(int i = 0; i < ITEM_TYPE_COUNT; i++) {
			if(i == selected_item) {
				wset_color(game_window, COLOR_BLUE, COLOR_BLACK);
				mvwprintw(game_window, i + 1, 2, ">");
				wset_color(game_window, COLOR_WHITE, COLOR_BLACK);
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
	display_game(game_window, bottom_window, side_window, world, player);

	while(true) {
		InputType input = get_input();
		switch (input) {
			case INPUT_LEFT: case INPUT_UP: case INPUT_RIGHT: case INPUT_DOWN:
				move_player(player, world, input);
				display_game(game_window, bottom_window, side_window, world, player);
				break;
			case INPUT_INVENTORY:
				open_player_inventory(game_window, bottom_window, side_window, world, player);
				display_game(game_window, bottom_window, side_window, world, player);
				break;
			case INPUT_ESCAPE:
				delwin(game_window);
				delwin(bottom_window);
				delwin(side_window);
				endwin();
				free_world(world);
				free(player);
				return 0;
				break;
			default:
				break;
		}
	}

	delwin(game_window);
	delwin(bottom_window);
	delwin(side_window);
	endwin();
	free_world(world);
	free(player);
	return 0;
}

