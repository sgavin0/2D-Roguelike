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
	src/in_game_gui.c
	src/in_game_menu.c
	src/inventory.c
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
