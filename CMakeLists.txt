cmake_minimum_required(VERSION 3.15)
project(roguelike)

add_executable(roguelike
	src/main.c
	src/const.c
	src/util.c
	src/color.c
	src/input.c
	src/world_construction.c
	src/game_tick.c
	src/menu.c
	src/game_display.c
	src/message.c
	src/game_menu.c
	src/game_inventory.c
	src/confirmation_menu.c
)

target_link_libraries(roguelike PRIVATE
-lncursesw
-lm
)

target_compile_definitions(roguelike PRIVATE
# used in the code, various changes that make debugging easier
# DEBUG

# for assert.h: uncomment to disable all asserts
NDEBUG
)
