#include <ncurses.h>
#include "color.h"
#include "const.h"

const struct pos_t VECTOR_LEFT = {0, -1};
const struct pos_t VECTOR_UP_LEFT = {-1, -1};
const struct pos_t VECTOR_UP = {-1, 0};
const struct pos_t VECTOR_UP_RIGHT = {-1, 1};
const struct pos_t VECTOR_RIGHT = {0, 1};
const struct pos_t VECTOR_DOWN_RIGHT = {1, 1};
const struct pos_t VECTOR_DOWN = {1, 0};
const struct pos_t VECTOR_DOWN_LEFT = {1, -1};
const struct pos_t VECTOR_ZERO = {0, 0};

const struct pos_t WORLD_CENTER = {WORLD_CENTER_Y, WORLD_CENTER_X};

static const struct color_set_t COLOR_SET_WHITE_BLACK_NORMAL = {COLOR_WHITE, COLOR_BLACK, A_NORMAL};
static const struct color_set_t COLOR_SET_GREEN_BLACK_NORMAL = {COLOR_GREEN, COLOR_BLACK, A_NORMAL};
static const struct color_set_t COLOR_SET_BLUE_BLACK_NORMAL = {COLOR_BLUE, COLOR_BLACK, A_NORMAL};
static const struct color_set_t COLOR_SET_MAGENTA_BLACK_NORMAL = {COLOR_MAGENTA, COLOR_BLACK, A_NORMAL};
static const struct color_set_t COLOR_SET_CYAN_BLACK_NORMAL = {COLOR_CYAN, COLOR_BLACK, A_NORMAL};
static const struct color_set_t COLOR_SET_RED_BLACK_NORMAL = {COLOR_RED, COLOR_BLACK, A_NORMAL};
static const struct color_set_t COLOR_SET_YELLOW_BLACK_NORMAL = {COLOR_YELLOW, COLOR_BLACK, A_NORMAL};

static const struct color_set_t COLOR_SET_WHITE_BLACK_BOLD = {COLOR_WHITE, COLOR_BLACK, A_BOLD};
static const struct color_set_t COLOR_SET_GREEN_BLACK_BOLD = {COLOR_GREEN, COLOR_BLACK, A_BOLD};
static const struct color_set_t COLOR_SET_BLUE_BLACK_BOLD = {COLOR_BLUE, COLOR_BLACK, A_BOLD};
static const struct color_set_t COLOR_SET_MAGENTA_BLACK_BOLD = {COLOR_MAGENTA, COLOR_BLACK, A_BOLD};
static const struct color_set_t COLOR_SET_CYAN_BLACK_BOLD = {COLOR_CYAN, COLOR_BLACK, A_BOLD};
static const struct color_set_t COLOR_SET_RED_BLACK_BOLD = {COLOR_RED, COLOR_BLACK, A_BOLD};
static const struct color_set_t COLOR_SET_YELLOW_BLACK_BOLD = {COLOR_YELLOW, COLOR_BLACK, A_BOLD};

const struct color_set_t COLOR_SET_BORDER = COLOR_SET_WHITE_BLACK_NORMAL;
const struct color_set_t COLOR_SET_MENU_TEXT = COLOR_SET_YELLOW_BLACK_BOLD;
const struct color_set_t COLOR_SET_VISITIED_ROOM = COLOR_SET_RED_BLACK_NORMAL;
const struct color_set_t COLOR_SET_PLAYER = COLOR_SET_YELLOW_BLACK_NORMAL;

const int FLOOR_TILES[FLOOR_TYPE_COUNT] = {' ', '#'};

const int ENTITY_TILES[ENTITY_TYPE_COUNT] = {' ', 'C', 'B', 'A', 'D', '*', '*', '<', '^', '>', 'v'};
const int ENTITY_FG_COLORS[ENTITY_TYPE_COUNT] = {-1, COLOR_RED, COLOR_RED, COLOR_RED, GET_6x6_COLOR(1, 0, 1), COLOR_RED, COLOR_BRIGHT_RED, COLOR_RED, COLOR_RED, COLOR_RED, COLOR_RED};
const int ENTITY_COLLISION_DAMAGE[ENTITY_TYPE_COUNT] = {0, 1, 2, 1, 4, 0, 0, 1, 1, 1, 1};
const int ENTITY_COLLISION_PICKUPS[ENTITY_TYPE_COUNT] = {ITEM_NONE, ITEM_NONE, ITEM_NONE, ITEM_NONE, ITEM_NONE, ARROW, ARROW, ITEM_NONE, ITEM_NONE, ITEM_NONE, ITEM_NONE};
const int ENTITY_COLLISION_PICKUP_COUNTS[ENTITY_TYPE_COUNT] = {-1, -1, -1, -1, -1, 2, 1, -1, -1, -1, -1};

static const struct color_set_t COLOR_SET_ARROW = COLOR_SET_BLUE_BLACK_NORMAL;
static const struct color_set_t COLOR_SET_FOOD = COLOR_SET_GREEN_BLACK_NORMAL;
static const struct color_set_t COLOR_SET_WINGS = COLOR_SET_MAGENTA_BLACK_NORMAL;
static const struct color_set_t COLOR_SET_NATURAL_REGEN = COLOR_SET_CYAN_BLACK_NORMAL;
static const struct color_set_t COLOR_SET_STALL = COLOR_SET_GREEN_BLACK_NORMAL;
const int COLLECTIBLE_TILES[COLLECTIBLE_TYPE_COUNT] = {' ', '*', 'W', 'R', 'S', 'Y'};
const char* COLLECTIBLE_NAMES[COLLECTIBLE_TYPE_COUNT] = {"Nothing", "Arrow", "Wings", "Food", "Stall", "Regeneration Pickup"};
const ItemType COLLECTIBLE_PICKUPS[COLLECTIBLE_TYPE_COUNT] = {ITEM_NONE, ARROW, WINGS, FOOD, STALL, ITEM_NONE};
const int COLLECTIBLE_PICKUP_COUNTS[COLLECTIBLE_TYPE_COUNT] = {-1, 1, 1, 1, 5, -1};
const EffectType COLLECTIBLE_EFFECTS[COLLECTIBLE_TYPE_COUNT] = {EFFECT_NONE, EFFECT_NONE, EFFECT_NONE, EFFECT_NONE, EFFECT_NONE, NATURAL_REGEN};
const struct color_set_t COLLECTIBLE_COLOR_SETS[COLLECTIBLE_TYPE_COUNT] = {COLOR_SET_BORDER, COLOR_SET_ARROW, COLOR_SET_WINGS, COLOR_SET_FOOD, COLOR_SET_STALL, COLOR_SET_NATURAL_REGEN};

const char* ITEM_NAMES[ITEM_TYPE_COUNT] = {"Map", "Arrow", "Wings", "Food", "Stall"};

const char* EFFECT_NAMES[EFFECT_TYPE_COUNT] = {"Fly", "Natural Regen (Every 30 moves)"};
#ifdef DEBUG
	const int BASE_EFFECT_DURATIONS[EFFECT_TYPE_COUNT] = {15000, 10000};
#else
	const int BASE_EFFECT_DURATIONS[EFFECT_TYPE_COUNT] = {15, 10000};
#endif

const char* ROOM_TYPE_NAMES[ROOM_TYPE_COUNT] = {"Home", "Countryside", "Countryside", "Store", "Hell", "Oasis", "Altar"};
const bool FALLING_FLOOR[ROOM_TYPE_COUNT] = {false, false, true, true, true, false, false};
const int ROOM_TYPE_FG_COLORS[ROOM_TYPE_COUNT] = {COLOR_BLUE, COLOR_WHITE, COLOR_WHITE, COLOR_GREEN, GET_6x6_COLOR(2, 0, 0), COLOR_YELLOW, COLOR_BLUE};
