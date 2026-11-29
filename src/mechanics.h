#ifndef GAME_MECHANICS_H
#define GAME_MECHANICS_H

#include <stdbool.h>
#include "enemies.h"

struct Game;

typedef enum {
    ABILITY_POWER_STRIKE,
    ABILITY_FIREBALL,
    ABILITY_HEAL,
    ABILITY_DEFENCE,
    ABILITY_FOCUS,
    ABILITY_COUNT
} Ability;

bool battle_start(struct Game* game, Enemies type);

#endif
