#ifndef PLAYER_H
#define PLAYER_H
#define PLAYER_MAX_LEVEL 5

#include "items.h"

typedef struct {
    int x;
    int y;

    int hp;
    int max_hp;

    int mana;
    int max_mana;

    int attack;
    int defense;
    int base_attack;
    int base_defense;
    int strength_bonus;
    int defense_bonus;

    Items equipped_weapon;
    Items equipped_armor;

    int level;
    int exp;
    int gold;

    int xp_for_next_lvl;

} Player;


void player_init(Player* player);
void player_add_exp(Player* player, int amount);
void player_show_status(const Player* player);

#endif