cmake_minimum_required(VERSION 3.15)
project(roguelike)

add_executable(roguelike 
	src/main.c 
	src/const.c 
	src/util.c 
	src/color.c 
	src/input.c
	src/world_construction.c
	src/menu.c
	src/game_tick.c
	src/game_display.c
	src/game_menu.c
	src/game_inventory.c
	src/confirmation_menu.c
)


# find_package(PkgConfig REQUIRED)
# pkg_check_modules(NCURSESW REQUIRED IMPORTED_TARGET ncursesw)
#
# target_link_libraries(roguelike PRIVATE PkgConfig::NCURSESW m)
target_link_libraries(roguelike 
PRIVATE
-lncursesw
-lm
)
