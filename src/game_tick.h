#pragma once
#include "const.h"


bool player_tick(struct world_t *world, struct player_t *player, InputType input);
void environment_tick(struct player_t *player);
