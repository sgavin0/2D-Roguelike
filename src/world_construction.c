#include <stdlib.h>
#include "const.h"
#include "util.h"

static void copy_row(char layer_1[ROOM_HEIGHT][ROOM_WIDTH], int row_1, char layer_2[ROOM_HEIGHT][ROOM_WIDTH], int row_2) {
	for(int i = 0; i < ROOM_WIDTH; i++) {
		layer_2[row_2][i] = layer_1[row_1][i];
	}
}

static void copy_column(char layer_1[ROOM_HEIGHT][ROOM_WIDTH], int col_1, char layer_2[ROOM_HEIGHT][ROOM_WIDTH], int col_2) {
	for(int i = 0; i < ROOM_HEIGHT; i++) {
		layer_2[i][col_2] = layer_1[i][col_1];
	}
}

static void place_random_paths(char floor[ROOM_HEIGHT][ROOM_WIDTH], int low, int high) {
	if(high < low) {
		low = high;
	}
	for(int i = 0; i < random_int_range(low, high); i++) {
		// does not place on the edges because they are reserved for endpoints
		floor[random_int_range(ROOM_Y_MIN + 1, ROOM_Y_MAX - 1)][random_int_range(ROOM_X_MIN + 1, ROOM_X_MAX - 1)] = PATH;
	}
}

static void place_row(char floor[ROOM_HEIGHT][ROOM_WIDTH], int y, int x, int width) {
	for(int i = 0; i < width; i++) {
		floor[y][x + i] = PATH;
	}
}

static void place_column(char floor[ROOM_HEIGHT][ROOM_WIDTH], int y, int x, int height) {
	for(int i = 0; i < height; i++) {
		floor[y + i][x] = PATH;
	}
}

static void place_square(char floor[ROOM_HEIGHT][ROOM_WIDTH], int y, int x, int height, int width) {
	place_row(floor, y, x, width);
	place_row(floor, y + height - 1, x, width);
	place_column(floor, y, x, height);
	place_column(floor, y, x + width - 1, height);
}

static void place_filled_square(char floor[ROOM_HEIGHT][ROOM_WIDTH], int y, int x, int height, int width) {
	if(y < ROOM_Y_MIN)
		y = ROOM_Y_MIN;
	if(y > ROOM_Y_MAX)
		y = ROOM_Y_MAX;
	if(x < ROOM_X_MIN)
		x = ROOM_X_MIN;
	if(x > ROOM_X_MAX)
		x = ROOM_X_MAX;
	for(int row = y; row < height; row++) {
		for(int col = x; col < width; col++) {
			floor[row][col] = PATH;
		}
	}
}

static void place_room_endpoints(struct room_t *room, struct world_t *world) {
	struct pos_t border_vectors[4] = {VECTOR_LEFT, VECTOR_UP, VECTOR_RIGHT, VECTOR_DOWN};
	struct pos_t border_vector;

	for(int i = 0; i < 4; i++) {
		border_vector = border_vectors[i];

		if(!pos_in_world(room->y + border_vector.y, room->x + border_vector.x)) {
			continue;
		}
		if(world->rooms[room->y + border_vector.y][room->x + border_vector.x]->has_endpoints) {
			// copy the endpoints from that adjacent room, so that endpoints connect between rooms
			if(border_vector.y == 0) {
				if(border_vector.x == -1) {
					copy_column(world->rooms[room->y + border_vector.y][room->x + border_vector.x]->floor, ROOM_X_MAX, 
									room->floor, ROOM_X_MIN);
				} else if(border_vector.x == 1) {
					copy_column(world->rooms[room->y + border_vector.y][room->x + border_vector.x]->floor, ROOM_X_MIN, 
									room->floor, ROOM_X_MAX);
				}
			} else if(border_vector.x == 0) {
				if(border_vector.y == -1) {
					copy_row(world->rooms[room->y + border_vector.y][room->x + border_vector.x]->floor, ROOM_Y_MAX, 
									room->floor, ROOM_Y_MIN);
				} else if(border_vector.y == 1) {
					copy_row(world->rooms[room->y + border_vector.y][room->x + border_vector.x]->floor, ROOM_Y_MIN, 
									room->floor, ROOM_Y_MAX);
				}
			}
			continue;
		} else if(chance(0.05)) {
			continue; // For each side of the room, 5% chance to not place endpoints on it
		}

		int num_possible_endpoints = 0;
		if(border_vector.y == 0) {
			num_possible_endpoints = ROOM_HEIGHT - 2;
		} else if(border_vector.x == 0) {
			num_possible_endpoints = ROOM_WIDTH - 2;
		}

		int num_endpoints = 0;
		if(border_vector.y == 0) {
			num_endpoints = random_int_range(ROOM_HEIGHT / 20, ROOM_HEIGHT / 10) + 1;
		} else if(border_vector.x == 0) {
			num_endpoints = random_int_range(ROOM_WIDTH / 20, ROOM_WIDTH / 10);
		}

		int endpoints[num_endpoints];

		for(int i = 0; i < num_endpoints; i++) {
			while(true) {
				int new_endpoint = random_int_range(1, num_possible_endpoints - 2);
				bool valid_endpoint = true;
				for(int j = 0; j < num_endpoints; j++) {
					if(endpoints[j] != 0 && abs(endpoints[j] - new_endpoint) < 2) {
						valid_endpoint = false;
					}
				}
				if(valid_endpoint) {
					endpoints[i] = new_endpoint;
					break;
				}
			}
		}

		for(int i = 0; i < num_endpoints; i++) {
			if(border_vector.y == 0) {
				if(border_vector.x == -1) {
					room->floor[endpoints[i]][ROOM_X_MIN] = PATH;
				} else if (border_vector.x == 1) {
					room->floor[endpoints[i]][ROOM_X_MAX] = PATH;
				}
			} else if(border_vector.x == 0) {
				if(border_vector.y == -1) {
					room->floor[ROOM_Y_MIN][endpoints[i]] = PATH;
				} else if (border_vector.y == 1) {
					room->floor[ROOM_Y_MAX][endpoints[i]] = PATH;
				}
			}
		}
	}
}

static void place_room_default(struct room_t *room) {
	place_square(room->floor, 1, 1, ROOM_HEIGHT - 2, ROOM_WIDTH - 2);
	place_square(room->floor, 2, 2, ROOM_HEIGHT - 4, ROOM_WIDTH - 4);

	place_square(room->floor, 5, 5, ROOM_HEIGHT - 10, ROOM_WIDTH - 10);
	place_square(room->floor, 8, 8, ROOM_HEIGHT - 16, ROOM_WIDTH - 16);
	place_random_paths(room->floor, 125, 175);
}

static void place_room_paths(struct room_t *room) {
	const struct pos_t room_pos = {room->y, room->x};
	switch(room->room_type) {
		case ROOM_HOME:
			place_filled_square(room->floor, ROOM_Y_MIN, ROOM_X_MIN, ROOM_HEIGHT, ROOM_WIDTH);
			break;
		case ROOM_HOME_BORDER:
			if(pos_equal(room_pos, add_pos(VECTOR_LEFT, WORLD_CENTER))) {
				place_filled_square(room->floor, ROOM_Y_MIN, ROOM_X_MAX, ROOM_HEIGHT, ROOM_WIDTH);
			} else if(pos_equal(room_pos, add_pos(VECTOR_UP, WORLD_CENTER))) {
				place_filled_square(room->floor, ROOM_Y_MAX, ROOM_X_MIN, ROOM_HEIGHT, ROOM_WIDTH);
			} else if(pos_equal(room_pos, add_pos(VECTOR_RIGHT, WORLD_CENTER))) {
				place_filled_square(room->floor, ROOM_Y_MIN, ROOM_X_MIN, ROOM_HEIGHT, ROOM_X_MIN + 1);
			} else if(pos_equal(room_pos, add_pos(VECTOR_DOWN, WORLD_CENTER))) {
				place_filled_square(room->floor, ROOM_Y_MIN, ROOM_X_MIN, ROOM_Y_MIN + 1, ROOM_WIDTH);
			}
			place_room_default(room);
			break;
		case ROOM_DEFAULT: default:
			place_room_default(room);
			break;
	}
}

static void place_random_entities(int entity_count, const double entity_weights[ENTITY_TYPE_COUNT], struct room_t *room, struct player_t *player) {
	const int MIN_PLAYER_DISTANCE = 4;
	for(int i = 0; i < entity_count; i++) {
		struct pos_t candidate_mob_pos = {random_int_range(ROOM_Y_MIN, ROOM_Y_MAX), random_int_range(ROOM_X_MIN, ROOM_X_MAX)};
		while(room->floor[candidate_mob_pos.y][candidate_mob_pos.x] == FLOOR_NONE
						|| room->entities[candidate_mob_pos.y][candidate_mob_pos.x] != ENTITY_NONE
						|| distance(candidate_mob_pos.y, candidate_mob_pos.x, player->y, player->x) < MIN_PLAYER_DISTANCE)
		{
			candidate_mob_pos.y = random_int_range(ROOM_Y_MIN, ROOM_Y_MAX);
			candidate_mob_pos.x = random_int_range(ROOM_X_MIN, ROOM_X_MAX);
		}
		room->entities[candidate_mob_pos.y][candidate_mob_pos.x] = run_probability_distribution(entity_weights, ENTITY_TYPE_COUNT);
	}
}

static void place_random_collectibles(int collectible_count, const double collectible_weights[COLLECTIBLE_TYPE_COUNT], struct room_t *room, struct player_t *player) {
	const int MIN_PLAYER_DISTANCE = 5;
	for(int i = 0; i < collectible_count; i++) {
		struct pos_t candidate_collectible_pos = {random_int_range(ROOM_Y_MIN, ROOM_Y_MAX), random_int_range(ROOM_X_MIN, ROOM_X_MAX)};
		while(room->floor[candidate_collectible_pos.y][candidate_collectible_pos.x] == FLOOR_NONE
						|| room->collectibles[candidate_collectible_pos.y][candidate_collectible_pos.x] != COLLECTIBLE_NONE
						|| distance(candidate_collectible_pos.y, candidate_collectible_pos.x, player->y, player->x) < MIN_PLAYER_DISTANCE)
		{
			candidate_collectible_pos.y = random_int_range(ROOM_Y_MIN, ROOM_Y_MAX);
			candidate_collectible_pos.x = random_int_range(ROOM_X_MIN, ROOM_X_MAX);
		}
		room->collectibles[candidate_collectible_pos.y][candidate_collectible_pos.x] = run_probability_distribution(collectible_weights, COLLECTIBLE_TYPE_COUNT);
	}
}

// why do we need to pass the player?
// because we don't want to place entities to close to the player
// We don't want the player to enter the room and get immediately swarmed 
void place_room_entities(struct room_t *room, struct player_t *player) {
	int entity_count = 10;
	double entity_weights[ENTITY_TYPE_COUNT] = {
		[CREATURE] = 1,
		[AGILE] = 1,
		[BRUTE] = 1,
		[DEMON] = 0.1,
		[TURRET] = 0.1,
		[MOVING_TURRET] = 0.1,
	};
	switch(room->room_type) {
		case ROOM_HOME: case ROOM_OASIS: case ROOM_HOME_BORDER:
			break;
		case ROOM_HELL:
			entity_count *= 2.5;
			entity_weights[DEMON] = 0.8;
			place_random_entities(entity_count, entity_weights, room, player);
			break;
		default:
			place_random_entities(entity_count, entity_weights, room, player);
			break;
	}
}

void place_room_collectibles(struct world_t *world, struct room_t *room, struct player_t *player) {
	int collectible_count = 3;
	double collectible_weights[COLLECTIBLE_TYPE_COUNT] = {
		[ARROW_PICKUP] = 1,
		[WINGS_PICKUP] = 1,
		[FOOD_PICKUP] = 1,
		[NATURAL_REGEN_PICKUP] = 1,
		[STALL_PICKUP] = 1,
	};
	switch(room->room_type) {
		case ROOM_HOME:
			break;
		case ROOM_HOME_BORDER:
			// only place collectibles for the first ROOM_HOME_BORDER the player enters
			if(!world->rooms[WORLD_CENTER_Y][WORLD_CENTER_X - 1]->has_been_entered
			&& !world->rooms[WORLD_CENTER_Y - 1][WORLD_CENTER_X]->has_been_entered
			&& !world->rooms[WORLD_CENTER_Y][WORLD_CENTER_X + 1]->has_been_entered
			&& !world->rooms[WORLD_CENTER_Y + 1][WORLD_CENTER_X]->has_been_entered) {
				collectible_weights[NATURAL_REGEN_PICKUP] = 0;
				place_random_collectibles(collectible_count, collectible_weights, room, player);
			}
			break;
		case ROOM_OASIS: case ROOM_ALTAR:
			collectible_weights[NATURAL_REGEN_PICKUP] = 0;
			place_random_collectibles(collectible_count, collectible_weights, room, player);
			break;
		default:
			place_random_collectibles(collectible_count, collectible_weights, room, player);
	}
}

struct room_t *create_new_room(int y, int x)
{
	struct room_t *new_room = calloc(1, sizeof(struct room_t));
	for(int row = 0; row < ROOM_HEIGHT; row++) {
		for(int col = 0; col < ROOM_WIDTH; col++) {
			new_room->floor[row][col] = FLOOR_NONE;
			new_room->entities[row][col] = ENTITY_NONE;
			new_room->collectibles[row][col] = COLLECTIBLE_NONE;
		}
	}
	new_room->y = y;
	new_room->x = x;
	new_room->has_been_entered = false;
	new_room->has_paths = false;
	new_room->room_type = ROOM_NONE;

	return new_room;
}

void reset_world(struct world_t *world)
{
	for(int y = 0; y < WORLD_HEIGHT; y++) {
		for(int x = 0; x < WORLD_WIDTH; x++) {
    			struct room_t *new_room = create_new_room(y, x);
			world->rooms[y][x] = new_room;
		}
	}
	world->rooms[WORLD_CENTER_Y][WORLD_CENTER_X]->room_type = ROOM_HOME;
	world->rooms[WORLD_CENTER_Y][WORLD_CENTER_X - 1]->room_type = ROOM_HOME_BORDER;
	world->rooms[WORLD_CENTER_Y - 1][WORLD_CENTER_X]->room_type = ROOM_HOME_BORDER;
	world->rooms[WORLD_CENTER_Y][WORLD_CENTER_X + 1]->room_type = ROOM_HOME_BORDER;
	world->rooms[WORLD_CENTER_Y + 1][WORLD_CENTER_X]->room_type = ROOM_HOME_BORDER;
	world->rooms[WORLD_Y_MIN + 1][WORLD_X_MIN + 1]->room_type = ROOM_ALTAR;
	world->rooms[WORLD_Y_MIN + 1][WORLD_X_MAX - 1]->room_type = ROOM_ALTAR;
	world->rooms[WORLD_Y_MAX - 1][WORLD_X_MAX - 1]->room_type = ROOM_ALTAR;
	world->rooms[WORLD_Y_MAX - 1][WORLD_X_MIN + 1]->room_type = ROOM_ALTAR;
	for(int y = 0; y < WORLD_HEIGHT; y++) {
		for(int x = 0; x < WORLD_WIDTH; x++) {
			if(world->rooms[y][x]->room_type != ROOM_NONE) {
				continue;
			} else if(chance(0.8)) {
				world->rooms[y][x]->room_type = ROOM_DEFAULT;
			} else if(chance(0.33)) {
				world->rooms[y][x]->room_type = ROOM_STORE;
			} else if(chance(0.5)) {
				world->rooms[y][x]->room_type = ROOM_HELL;
			} else {
				world->rooms[y][x]->room_type = ROOM_OASIS;
			}
		}
	}
	for(int y = 0; y < WORLD_HEIGHT; y++) {
		for(int x = 0; x < WORLD_WIDTH; x++) {
			// Place all the endpoints first
			// That way if place_room_paths() puts paths on the edge, they
			// won't be treated as endpoints in the next iteration
			place_room_endpoints(world->rooms[y][x], world);
			world->rooms[y][x]->has_endpoints = true;
		}
	}
	for(int y = 0; y < WORLD_HEIGHT; y++) {
		for(int x = 0; x < WORLD_WIDTH; x++) {
			;
			place_room_paths(world->rooms[y][x]);
			world->rooms[y][x]->has_paths = true;
		}
	}
}

void reset_player(struct player_t *player, struct world_t *world) {
	player->health = MAX_HEALTH;
#ifdef DEBUG
	player->y = 1;
	player->x = 1;
#else
	player->y = ROOM_HEIGHT / 3;
	player->x = ROOM_WIDTH / 3;
#endif

	player->moves = 1;
	player->current_room = world->rooms[WORLD_CENTER_Y][WORLD_CENTER_X];

	for(int i = 0; i < ITEM_TYPE_COUNT; i++) {
		player->items[i] = 0;
	} 
	player->items[MAP] = 1;
#ifdef DEBUG
	player->items[ARROW] = 1000;
	player->items[FOOD] = 1000;
	player->items[WINGS] = 1000;
	player->items[STALL] = 1000;
#endif
}

void free_world(struct world_t *world) {
	if(world == NULL) {
		return;
	}
	for(int row = WORLD_Y_MIN; row < WORLD_HEIGHT; row++) {
		for(int col = WORLD_X_MIN; col < WORLD_WIDTH; col++) {
			free(world->rooms[row][col]);
		}
	}
	free(world);
}

