cmake_minimum_required(VERSION 3.15)
project(roguelike)


add_executable(roguelike src/main.c src/const.c src/util.c)

target_link_libraries(roguelike ncurses m)

