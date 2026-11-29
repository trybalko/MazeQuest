#include "enemies.h"

void enemy_init(Enemy* enemy, Enemies type) {
    if (enemy == 0) {
        return;
    }

    enemy->type = type;

    switch (type) {
        case GIANT_SPIDER:
            enemy->hp = 24;
            enemy->attack = 6;
            enemy->defense = 1;
            enemy->exp_reward = 80;
            enemy->gold_reward = 8;
            break;
        case BANDIT:
            enemy->hp = 32;
            enemy->attack = 8;
            enemy->defense = 2;
            enemy->exp_reward = 100;
            enemy->gold_reward = 12;
            break;
        case SKELETON:
            enemy->hp = 42;
            enemy->attack = 9;
            enemy->defense = 3;
            enemy->exp_reward = 120;
            enemy->gold_reward = 16;
            break;
        case GHOST:
            enemy->hp = 38;
            enemy->attack = 8;
            enemy->defense = 2;
            enemy->exp_reward = 140;
            enemy->gold_reward = 20;
            break;
        case DARK_KNIGHT:
            enemy->hp = 72;
            enemy->attack = 12;
            enemy->defense = 5;
            enemy->exp_reward = 300;
            enemy->gold_reward = 50;
            break;
        default:
            enemy->type = GIANT_SPIDER;
            enemy->hp = 24;
            enemy->attack = 6;
            enemy->defense = 1;
            enemy->exp_reward = 80;
            enemy->gold_reward = 8;
            break;
    }
}