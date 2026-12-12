#pragma once
#include "const.h"

void place_room_collectibles(struct world_t *world, struct room_t *room, struct player_t *player);
void place_room_entities(struct room_t *room, struct player_t *player);
struct room_t *create_new_room(int y, int x);
void reset_world(struct world_t *world);
void free_world(struct world_t *world);
struct player_t *reset_player(struct player_t *player, struct world_t *world);
