cmake_minimum_required(VERSION 3.15)
project(roguelike)

add_executable(roguelike 
	src/main.c 
	src/const.c 
	src/util.c 
	src/input.c
	src/world_construction.c
	src/game_tick.c
	src/gui.c
	src/inventory.c
)

target_link_libraries(roguelike ncurses m)

