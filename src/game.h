#ifndef GAME_H
#define GAME_H

#include <stdbool.h>
#include "inventory.h"
#include "player.h"

#define MAP_WIDTH 10
#define MAP_HEIGHT 10

typedef struct Game {
    Player player;
    Inventory inventory;

    char map[MAP_HEIGHT][MAP_WIDTH + 1];

    bool running;
    bool won;
} Game;

void game_init(Game* game);
void game_run(Game* game);
void game_render(Game* game);

#endif