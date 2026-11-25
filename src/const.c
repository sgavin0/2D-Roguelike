#include <ncurses.h>
#include "const.h"

const int FLOOR_TILES[FLOOR_TYPE_COUNT] = {' ', '#'};
const int ENTITY_TILES[ENTITY_TYPE_COUNT] = {' ', 'C', 'B', 'A', '*', '<', '^', '>', 'v'};
const int COLLECTIBLE_TILES[COLLECTIBLE_TYPE_COUNT] = {' ', '*', 'W', 'R', 'S', 'Y'};
const int COLLECTIBLE_COLORS[COLLECTIBLE_TYPE_COUNT] = {COLOR_WHITE, COLOR_BLUE, COLOR_MAGENTA, COLOR_GREEN, COLOR_GREEN, COLOR_CYAN};
const char* COLLECTIBLE_NAMES[COLLECTIBLE_TYPE_COUNT] = {"Nothing", "Arrow", "Wings", "Food", "Stall", "Regeneration Pickup"};
const ItemType COLLECTIBLE_PICKUPS[COLLECTIBLE_TYPE_COUNT] = {ITEM_NONE, ARROW, WINGS, FOOD, STALL, ITEM_NONE};
const EffectType COLLECTIBLE_EFFECTS[COLLECTIBLE_TYPE_COUNT] = {EFFECT_NONE, EFFECT_NONE, EFFECT_NONE, EFFECT_NONE, NATURAL_REGEN};
const char* ITEM_NAMES[ITEM_TYPE_COUNT] = {"Map", "Arrow", "Wings", "Food", "Stall"};
const char* EFFECT_NAMES[EFFECT_TYPE_COUNT] = {"Fly", "Natural Regen (Every 30 moves)"};
const int BASE_EFFECT_DURATIONS[EFFECT_TYPE_COUNT] = {15, 10000};

const struct pos_t VECTOR_LEFT = {0, -1};
const struct pos_t VECTOR_UP_LEFT = {-1, -1};
const struct pos_t VECTOR_UP = {-1, 0};
const struct pos_t VECTOR_UP_RIGHT = {-1, 1};
const struct pos_t VECTOR_RIGHT = {0, 1};
const struct pos_t VECTOR_DOWN_RIGHT = {1, 1};
const struct pos_t VECTOR_DOWN = {1, 0};
const struct pos_t VECTOR_DOWN_LEFT = {1, -1};
const struct pos_t VECTOR_ZERO = {0, 0};

