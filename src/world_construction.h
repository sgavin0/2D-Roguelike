#pragma once
#include "const.h"

struct room_t *create_new_room(int y, int x);
void place_room_collectibles(struct room_t *room, struct player_t *player);
void place_room_entities(struct room_t *room, struct player_t *player);
struct room_t *create_new_room(int y, int x);
struct world_t *create_new_world(void);
void free_world(struct world_t *world);
