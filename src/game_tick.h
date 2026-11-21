#pragma once
#include "const.h"


void move_player(struct player_t *player, struct world_t *world, InputType input);
void environment_tick(struct player_t *player);
