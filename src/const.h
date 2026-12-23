#pragma once
#include <ncurses.h>
#include "color.h"

struct pos_t {
	int y;
	int x;
};

// probably best if room width/height are nice clean even numbers
#define ROOM_HEIGHT 20
#define ROOM_WIDTH 40
#define ROOM_Y_MIN 0
#define ROOM_Y_MAX (ROOM_HEIGHT - 1)
#define ROOM_X_MIN 0
#define ROOM_X_MAX (ROOM_WIDTH - 1)

// world width and world height need to be odd numbers
// that way there is the starting room in the center, and then you can go the same amount of rooms away in any direction
// world width and world height also need to be equal to each other. The world is a square.
#define WORLD_HEIGHT 39
#define WORLD_WIDTH 39
#define WORLD_Y_MIN 0
#define WORLD_Y_MAX (WORLD_HEIGHT - 1)
#define WORLD_X_MIN 0
#define WORLD_X_MAX (WORLD_WIDTH - 1)
#define WORLD_CENTER_Y (WORLD_HEIGHT / 2)
#define WORLD_CENTER_X (WORLD_WIDTH / 2)
extern const struct pos_t WORLD_CENTER;
#define MAX_HEALTH 20

typedef enum {
	ROOM_HOME,
	ROOM_HOME_BORDER,
	ROOM_DEFAULT,
	ROOM_STORE,
	ROOM_HELL,
	ROOM_OASIS,
	ROOM_ALTAR,
	ROOM_TYPE_COUNT,
	ROOM_NONE
} RoomType;

typedef enum {
	FLOOR_NONE,
	PATH,
	FLOOR_TYPE_COUNT
} FloorType;

typedef enum {
	ENTITY_NONE,
	CREATURE,
	BRUTE, // does 2 damage, but will occasionally walk off into the void
	AGILE, // can walk diagonally
	DEMON, // does 4 damage
	TURRET, // shoots an arrow every move in one of the four cardinal directions, rotating clockwise
	MOVING_TURRET,
	ARROW_LEFT,
	ARROW_UP,
	ARROW_RIGHT,
	ARROW_DOWN,
	ENTITY_TYPE_COUNT
} EntityType;

typedef enum {
	COLLECTIBLE_NONE,
	ARROW_PICKUP,
	WINGS_PICKUP,
	FOOD_PICKUP,
	STALL_PICKUP,
	NATURAL_REGEN_PICKUP,
	COLLECTIBLE_TYPE_COUNT
} CollectibleType;

typedef enum {
	MAP,
	ARROW,
	WINGS,
	FOOD,
	STALL,
	ITEM_TYPE_COUNT,
	ITEM_NONE
} ItemType;

typedef enum {
	FLY,
	NATURAL_REGEN,
	EFFECT_TYPE_COUNT,
	EFFECT_NONE
} EffectType;

typedef enum {
	INPUT_NONE,
	INPUT_LEFT,
	INPUT_UP,
	INPUT_RIGHT,
	INPUT_DOWN,
	INPUT_ESCAPE,
	INPUT_INVENTORY,
	INPUT_SELECT,
	INPUT_TYPE_COUNT
} InputType;

struct room_t {
	int x;
	int y;
	int has_been_entered;
	int has_paths;
	int has_endpoints;
	char floor[ROOM_HEIGHT][ROOM_WIDTH];
	char entities[ROOM_HEIGHT][ROOM_WIDTH];
	char collectibles[ROOM_HEIGHT][ROOM_WIDTH];
	RoomType room_type;
};

struct world_t {
	struct room_t *rooms[WORLD_HEIGHT][WORLD_WIDTH];
};

struct player_t {
	int x;
	int y;
	int health;
	int moves;
	int items[ITEM_TYPE_COUNT];
	int effect_durations[EFFECT_TYPE_COUNT];
	int elapsed_effect_durations[EFFECT_TYPE_COUNT];
	struct room_t *current_room;
};

extern const int FLOOR_TILES[FLOOR_TYPE_COUNT];

extern const int COLLECTIBLE_TILES[COLLECTIBLE_TYPE_COUNT];
extern const char* COLLECTIBLE_NAMES[COLLECTIBLE_TYPE_COUNT];
extern const ItemType COLLECTIBLE_PICKUPS[COLLECTIBLE_TYPE_COUNT];
extern const int COLLECTIBLE_PICKUP_COUNTS[COLLECTIBLE_TYPE_COUNT];
extern const EffectType COLLECTIBLE_EFFECTS[COLLECTIBLE_TYPE_COUNT];
extern const char* COLLECTIBLE_PICKUP_MESSAGES[COLLECTIBLE_TYPE_COUNT];
extern const struct color_set_t COLLECTIBLE_COLOR_SETS[COLLECTIBLE_TYPE_COUNT];

extern const char* ITEM_NAMES[ITEM_TYPE_COUNT];
extern const char* ITEM_USE_MESSAGES[ITEM_TYPE_COUNT];

extern const char* EFFECT_NAMES[EFFECT_TYPE_COUNT];
extern const int BASE_EFFECT_DURATIONS[EFFECT_TYPE_COUNT];

extern const int ENTITY_TILES[ENTITY_TYPE_COUNT];
extern const int ENTITY_COLLISION_DAMAGE[ENTITY_TYPE_COUNT];
extern const int ENTITY_COLLISION_PICKUPS[ENTITY_TYPE_COUNT];
extern const int ENTITY_COLLISION_PICKUP_COUNTS[ENTITY_TYPE_COUNT];
extern const int ENTITY_FG_COLORS[ENTITY_TYPE_COUNT];
extern const char* ENTITY_COLLISION_MESSAGES[ENTITY_TYPE_COUNT];

extern const char* ROOM_TYPE_NAMES[ROOM_TYPE_COUNT];
extern const char* ROOM_ENTER_MESSAGES[ROOM_TYPE_COUNT];
extern const bool FALLING_FLOOR[ROOM_TYPE_COUNT];
extern const int ROOM_TYPE_FG_COLORS[ROOM_TYPE_COUNT];

extern const struct pos_t VECTOR_LEFT;
extern const struct pos_t VECTOR_UP_LEFT;
extern const struct pos_t VECTOR_UP;
extern const struct pos_t VECTOR_UP_RIGHT;
extern const struct pos_t VECTOR_RIGHT;
extern const struct pos_t VECTOR_DOWN_RIGHT;
extern const struct pos_t VECTOR_DOWN;
extern const struct pos_t VECTOR_DOWN_LEFT;
extern const struct pos_t VECTOR_ZERO;

extern const struct color_set_t COLOR_SET_BORDER;
extern const struct color_set_t COLOR_SET_MENU_TEXT;
extern const struct color_set_t COLOR_SET_VISITED_ROOM;

typedef enum {
	MENU,
	GAME_TICK,
	GAME_MENU,
	GAME_INVENTORY,
	GAME_END,
} GuiState;
