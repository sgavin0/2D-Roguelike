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

const int FLOOR_TILES[FLOOR_TYPE_COUNT] = {
	[FLOOR_NONE] = ' ',
	[PATH] = '#'
};

const int ENTITY_TILES[ENTITY_TYPE_COUNT] = {
	[ENTITY_NONE] = ' ',
	[CREATURE] = 'C',
	[BRUTE] = 'B',
	[AGILE] = 'A',
	[DEMON] = 'D',
	[TURRET] = '*',
	[MOVING_TURRET] = '*',
	[ARROW_LEFT] = '<',
	[ARROW_UP] = '^',
	[ARROW_RIGHT] = '>',
	[ARROW_DOWN] = 'v'
};
const int ENTITY_COLLISION_DAMAGE[ENTITY_TYPE_COUNT] = {
	[ENTITY_NONE] = 0,
	[CREATURE] = 1,
	[BRUTE] = 2,
	[AGILE] = 1,
	[DEMON] = 4,
	[TURRET] = 0,
	[MOVING_TURRET] = 0,
	[ARROW_LEFT] = 1,
	[ARROW_UP] = 1,
	[ARROW_RIGHT] = 1,
	[ARROW_DOWN] = 1
};
const int ENTITY_COLLISION_PICKUPS[ENTITY_TYPE_COUNT] = {
	[ENTITY_NONE] = ITEM_NONE,
	[CREATURE] = ITEM_NONE,
	[BRUTE] = ITEM_NONE,
	[AGILE] = ITEM_NONE,
	[DEMON] = ITEM_NONE,
	[TURRET] = ARROW,
	[MOVING_TURRET] = ARROW,
	[ARROW_LEFT] = ITEM_NONE,
	[ARROW_UP] = ITEM_NONE,
	[ARROW_RIGHT] = ITEM_NONE,
	[ARROW_DOWN] = ITEM_NONE
};
const int ENTITY_COLLISION_PICKUP_COUNTS[ENTITY_TYPE_COUNT] = {
	[ENTITY_NONE] = -1,
	[CREATURE] = -1,
	[BRUTE] = -1,
	[AGILE] = -1,
	[DEMON] = -1,
	[TURRET] = 2,
	[MOVING_TURRET] = 1,
	[ARROW_LEFT] = -1,
	[ARROW_UP] = -1,
	[ARROW_RIGHT] = -1,
	[ARROW_DOWN] = -1
};
const char* ENTITY_COLLISION_MESSAGES[ENTITY_TYPE_COUNT] = {
	[ENTITY_NONE] = NULL,
	[CREATURE] = "A creature hit you! You take one damage",
	[BRUTE] = "A brute hit you! You take two damage",
	[AGILE] = "An agile hit you! You take one damage",
	[DEMON] = "A demon hit you! You take four damage",
	[TURRET] = "You cleared a turret. You pick up two arrows",
	[MOVING_TURRET] = "You cleared a moving turret. You pick up one arrow",
	[ARROW_LEFT] = "An arrow hit you! You take one damage",
	[ARROW_UP] = "An arrow hit you! You take one damage",
	[ARROW_RIGHT] = "An arrow hit you! You take one damage",
	[ARROW_DOWN] = "An arrow hit you! You take one damage",
};
const int ENTITY_FG_COLORS[ENTITY_TYPE_COUNT] = {
	[ENTITY_NONE] = -1,
	[CREATURE] = COLOR_RED,
	[BRUTE] = COLOR_RED,
	[AGILE] = COLOR_RED,
	[DEMON] = GET_6x6_COLOR(1, 0, 1),
	[TURRET] = COLOR_RED,
	[MOVING_TURRET] = COLOR_BRIGHT_RED,
	[ARROW_LEFT] = COLOR_RED,
	[ARROW_UP] = COLOR_RED,
	[ARROW_RIGHT] = COLOR_RED,
	[ARROW_DOWN] = COLOR_RED
};

static const struct color_set_t COLOR_SET_ARROW = COLOR_SET_BLUE_BLACK_NORMAL;
static const struct color_set_t COLOR_SET_FOOD = COLOR_SET_GREEN_BLACK_NORMAL;
static const struct color_set_t COLOR_SET_WINGS = COLOR_SET_MAGENTA_BLACK_NORMAL;
static const struct color_set_t COLOR_SET_NATURAL_REGEN = COLOR_SET_CYAN_BLACK_NORMAL;
static const struct color_set_t COLOR_SET_STALL = COLOR_SET_GREEN_BLACK_NORMAL;
const int COLLECTIBLE_TILES[COLLECTIBLE_TYPE_COUNT] = {
	[COLLECTIBLE_NONE] = ' ',
	[ARROW_PICKUP] = '*',
	[WINGS_PICKUP] = 'W',
	[FOOD_PICKUP] = 'R',
	[STALL_PICKUP] = 'S',
	[NATURAL_REGEN_PICKUP] = 'Y'
};
const char* COLLECTIBLE_NAMES[COLLECTIBLE_TYPE_COUNT] = {
	[COLLECTIBLE_NONE] = "Nothing",
	[ARROW_PICKUP] = "Arrow",
	[WINGS_PICKUP] = "Wings",
	[FOOD_PICKUP] = "Food",
	[STALL_PICKUP] = "Stall",
	[NATURAL_REGEN_PICKUP] = "Regeneration Pickup"
};
const ItemType COLLECTIBLE_PICKUPS[COLLECTIBLE_TYPE_COUNT] = {
	[COLLECTIBLE_NONE] = ITEM_NONE,
	[ARROW_PICKUP] = ARROW,
	[WINGS_PICKUP] = WINGS,
	[FOOD_PICKUP] = FOOD,
	[STALL_PICKUP] = STALL,
	[NATURAL_REGEN_PICKUP] = ITEM_NONE,
};
const int COLLECTIBLE_PICKUP_COUNTS[COLLECTIBLE_TYPE_COUNT] = {
	[COLLECTIBLE_NONE] = -1,
	[ARROW_PICKUP] = 1,
	[WINGS_PICKUP] = 1,
	[FOOD_PICKUP] = 1,
	[STALL_PICKUP] = 3,
	[NATURAL_REGEN_PICKUP] = -1,
};
const EffectType COLLECTIBLE_EFFECTS[COLLECTIBLE_TYPE_COUNT] = {
	[COLLECTIBLE_NONE] = EFFECT_NONE,
	[ARROW_PICKUP] = EFFECT_NONE,
	[WINGS_PICKUP] = EFFECT_NONE,
	[FOOD_PICKUP] = EFFECT_NONE,
	[STALL_PICKUP] = EFFECT_NONE,
	[NATURAL_REGEN_PICKUP] = NATURAL_REGEN
};
const char* COLLECTIBLE_PICKUP_MESSAGES[COLLECTIBLE_TYPE_COUNT] = {
	[COLLECTIBLE_NONE] = NULL,
	[ARROW_PICKUP] = "You pick up an arrow",
	[WINGS_PICKUP] = "You pick up wings",
	[FOOD_PICKUP] = "You pick a ration of food",
	[STALL_PICKUP] = "You pick up three stalls",
	[NATURAL_REGEN_PICKUP] = "You gain natural regen for the rest of the room",
};

const struct color_set_t COLLECTIBLE_COLOR_SETS[COLLECTIBLE_TYPE_COUNT] = {
	[COLLECTIBLE_NONE] = COLOR_SET_BORDER,
	[ARROW_PICKUP] = COLOR_SET_ARROW,
	[WINGS_PICKUP] = COLOR_SET_WINGS,
	[FOOD_PICKUP] = COLOR_SET_FOOD,
	[STALL_PICKUP] = COLOR_SET_STALL,
	[NATURAL_REGEN_PICKUP] = COLOR_SET_NATURAL_REGEN
};

const char* ITEM_NAMES[ITEM_TYPE_COUNT] = {
	[MAP] = "Map",
	[ARROW] = "Arrow",
	[WINGS] = "Wings",
	[FOOD] = "Food",
	[STALL] = "Stall",
};
const char* ITEM_USE_MESSAGES[ITEM_TYPE_COUNT] = {
	[MAP] = "You read the map",
	[ARROW] = "You fire an arrow",
	[WINGS] = "You use wings",
	[FOOD] = "You gain one health",
	[STALL] = "You use one stall",
};

const char* EFFECT_NAMES[EFFECT_TYPE_COUNT] = {
	[FLY] = "Fly",
	[NATURAL_REGEN] = "Natural Regen (Every 30 moves)"
};
const int BASE_EFFECT_DURATIONS[EFFECT_TYPE_COUNT] = {
#ifdef DEBUG
	[FLY] = 15000,
#else
	[FLY] = 15,
#endif
	[NATURAL_REGEN] = 10000
};

const char* ROOM_TYPE_NAMES[ROOM_TYPE_COUNT] = {
	[ROOM_HOME] = "Home",
	[ROOM_HOME_BORDER] = "Countryside",
	[ROOM_DEFAULT] = "Countryside",
	[ROOM_STORE] = "Store",
	[ROOM_HELL] = "Hell",
	[ROOM_OASIS] = "Oasis",
	[ROOM_ALTAR] = "Altar",
};

const char* ROOM_ENTER_MESSAGES[ROOM_TYPE_COUNT] = {
	[ROOM_HOME] = "You come back home",
	[ROOM_HOME_BORDER] = "You enter a room",
	[ROOM_DEFAULT] = "You enter a room",
	[ROOM_STORE] = "You enter a room with a store",
	[ROOM_HELL] = "You enter hell",
	[ROOM_OASIS] = "You enter an oasis",
	[ROOM_ALTAR] = "You enter a room with an altar ",
};

const bool FALLING_FLOOR[ROOM_TYPE_COUNT] = {
	[ROOM_HOME] = false,
	[ROOM_HOME_BORDER] = false,
	[ROOM_DEFAULT] = true,
	[ROOM_STORE] = true,
	[ROOM_HELL] = true,
	[ROOM_OASIS] = false,
	[ROOM_ALTAR] = false,
};
const int ROOM_TYPE_FG_COLORS[ROOM_TYPE_COUNT] = {
	[ROOM_HOME] = COLOR_BLUE,
	[ROOM_HOME_BORDER] = COLOR_WHITE,
	[ROOM_DEFAULT] = COLOR_WHITE,
	[ROOM_STORE] = COLOR_GREEN,
	[ROOM_HELL] = GET_6x6_COLOR(2, 0, 0),
	[ROOM_OASIS] = COLOR_YELLOW,
	[ROOM_ALTAR] = COLOR_BLUE
};

