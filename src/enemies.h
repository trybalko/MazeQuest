#ifndef ENEMIES_H
#define ENEMIES_H


typedef enum {
    GIANT_SPIDER,
    BANDIT,
    SKELETON,
    GHOST,
    DARK_KNIGHT
} Enemies;

typedef struct {
    Enemies type;

    int hp;
    int attack;
    int defense;
    int exp_reward;
    int gold_reward;

} Enemy;

void enemy_init(Enemy* enemy, Enemies type);

#endif