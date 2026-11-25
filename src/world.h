#ifndef WORLD_H
#define WORLD_H

#include "game.h"

void world_init(Game* game);
void world_move(Game* game, int dx, int dy);

#endif