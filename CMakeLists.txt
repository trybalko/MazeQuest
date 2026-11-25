cmake_minimum_required(VERSION 4.3)
project(Game C)

set(CMAKE_C_STANDARD 11)

add_executable(Game src/main.c
        src/main.c
        src/world.c
        src/game.c
        src/player.c
        src/enemies.c
        src/items.c
        src/inventory.c
        src/mechanics.c
        src/save.c
)
