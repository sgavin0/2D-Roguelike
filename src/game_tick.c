#include "const.h"
#include "util.h"
#include "string.h"
#include "world_construction.h"
#include "message.h"

static EntityType get_entity(int i, struct room_t *room, struct pos_t *out_pos) {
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

static void check_player_collision(struct player_t *player) {
	EntityType entity = player->current_room->entities[player->y][player->x];
	player->health -= ENTITY_COLLISION_DAMAGE[entity];
	message_push(ENTITY_COLLISION_MESSAGES[entity]);
	if(ENTITY_COLLISION_PICKUPS[entity] != ITEM_NONE)
		player->items[ENTITY_COLLISION_PICKUPS[entity]] += ENTITY_COLLISION_PICKUP_COUNTS[entity];
	player->current_room->entities[player->y][player->x] = ENTITY_NONE;
}

static void check_player_pickup(struct player_t *player) {
	int collectible = player->current_room->collectibles[player->y][player->x];
	message_push(COLLECTIBLE_PICKUP_MESSAGES[collectible]);
	if(COLLECTIBLE_PICKUPS[collectible] != ITEM_NONE) {
		player->items[COLLECTIBLE_PICKUPS[collectible]] += COLLECTIBLE_PICKUP_COUNTS[collectible];
	}
	if(COLLECTIBLE_EFFECTS[collectible] != EFFECT_NONE) {
		player->effect_durations[COLLECTIBLE_EFFECTS[collectible]] += BASE_EFFECT_DURATIONS[COLLECTIBLE_EFFECTS[collectible]];
	}
	player->current_room->collectibles[player->y][player->x] = COLLECTIBLE_NONE;
}

static void update_arrows(struct player_t *player) {
	struct room_t *room = player->current_room;
	struct room_t old_room;
	memcpy(&old_room, room, sizeof(struct room_t));
	struct pos_t entity_pos;
	EntityType entity_type;
	for(int i = 0; get_entity(i, &old_room, &entity_pos) != ENTITY_NONE; i++) {
		entity_type = room->entities[entity_pos.y][entity_pos.x];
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
			room->entities[entity_pos.y][entity_pos.x] = ENTITY_NONE;
			if(!pos_in_room(new_pos.y, new_pos.x)) {
				continue;
			}
			if(room->entities[new_pos.y][new_pos.x] != ENTITY_NONE)
				room->entities[new_pos.y][new_pos.x] = ENTITY_NONE;
			room->entities[new_pos.y][new_pos.x] = entity_type;
			continue;
		}
	}
}

static void update_mobs(struct player_t *player) {
	struct room_t *room = player->current_room;
	struct room_t old_room;
	memcpy(&old_room, room, sizeof(struct room_t));
	struct pos_t entity_pos;
	EntityType entity_type;
	for(int i = 0; get_entity(i, &old_room, &entity_pos) != ENTITY_NONE; i++) {
		entity_type = room->entities[entity_pos.y][entity_pos.x];
		if(entity_type == ARROW_LEFT || entity_type == ARROW_UP
					|| entity_type == ARROW_RIGHT || entity_type == ARROW_DOWN)
			continue;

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
				room->entities[arrow_pos.y][arrow_pos.x] = entity_type;
			}
			continue;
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
						|| room->floor[possible_moves[i].y][possible_moves[i].x] != PATH
						|| room->entities[possible_moves[i].y][possible_moves[i].x] != ENTITY_NONE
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
				if(room->entities[possible_moves[i].y][possible_moves[i].x] != ENTITY_NONE 
				&& distance(possible_moves[i].y, possible_moves[i].x, player->y, player->x) < min_distance
				) {
					clear_brute = false;
				}
			}
			if(clear_brute) {
				room->entities[entity_pos.y][entity_pos.x] = ENTITY_NONE;
				continue;
			}
		}

		if(current_distance != min_distance) {
			room->entities[entity_pos.y][entity_pos.x] = ENTITY_NONE;
			room->entities[best_move.y][best_move.x] = entity_type;
			entity_pos.y = best_move.y;
			entity_pos.x = best_move.x;
		}

		if(entity_type == MOVING_TURRET) {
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
				room->entities[arrow_pos.y][arrow_pos.x] = entity_type;
			}
		}
	}
}

void environment_tick(struct player_t *player) {
	check_player_collision(player);

	// process arrows first
	// Before I did this arrows would really struggle to actually kill mobs,
	// they would often just fly right through which is definitely bad
	update_arrows(player);
	update_mobs(player);

	check_player_collision(player);
	check_player_pickup(player);
	
}

bool player_tick(struct world_t *world, struct player_t *player, InputType input) {
	struct room_t *room = player->current_room;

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
			return false;
		}
		if(FALLING_FLOOR[room->room_type])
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
			room->has_been_entered = TRUE;
			if(FALLING_FLOOR[room->room_type])
				room->floor[player->y][player->x] = FLOOR_NONE;
			player->y = new_y;
			player->x = new_x;
			if(!new_room->has_been_entered) {
				place_room_entities(new_room, player);
				place_room_collectibles(world, new_room, player);
			}
			player->current_room = new_room;
			player->effect_durations[NATURAL_REGEN] = 0;
		} else {
			return false;
		}
		message_push(ROOM_ENTER_MESSAGES[player->current_room->room_type]);
	} else {
		return false;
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
	return true;
}

