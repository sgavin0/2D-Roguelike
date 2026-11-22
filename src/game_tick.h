#pragma once
#include "const.h"


void player_tick(struct player_t *player, struct world_t *world, InputType input);
void environment_tick(struct player_t *player);
