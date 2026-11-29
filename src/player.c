#include "player.h"
#include <stdio.h>

//initialization of the main hero(player) with the parameters
void player_init(Player* player) {
    if (player == 0) {
        return;
    }

    *player = (Player) {
        .x = 0,
        .y = 0,
        .hp = 100,
        .max_hp = 100,
        .mana = 30,
        .max_mana = 30,
        .attack = 10,
        .defense = 5,
        .base_attack = 10,
        .base_defense = 5,
        .strength_bonus = 0,
        .defense_bonus = 0,
        .equipped_weapon = -1,
        .equipped_armor = -1,
        .level = 1,
        .exp = 0,
        .gold = 0,
        .xp_for_next_lvl = 100
    };
}

void player_add_exp(Player* player, int amount) {
    if (player == 0 || amount <= 0) {
        return;
    }

    player->exp += amount;

    while (player->level < PLAYER_MAX_LEVEL &&
        player->exp >= player->xp_for_next_lvl) {
        player->exp -= player->xp_for_next_lvl;
        player->level++;
        player->xp_for_next_lvl = 100 + (player->level - 1) * 50;
        player->max_mana += 5;
        player->attack += 2;
        player->defense += 1;
        player->base_attack += 2;
        player->base_defense += 1;
        player->mana = player->max_mana;
        }

    if (player->level == PLAYER_MAX_LEVEL) {
        player->exp = 0;
        player->xp_for_next_lvl = 0;
    }
}

void player_show_status(const Player* player) {
    if (player == 0) {
        return;
    }

    if (player->level >= PLAYER_MAX_LEVEL) {
        printf("Level: %d | EXP: MAX LEVEL\n", player->level);
    } else {
        printf("Level: %d | EXP: %d/%d\n",
               player->level, player->exp, player->xp_for_next_lvl);
    }
    printf("HP: %d/%d | Mana: %d/%d\n",
           player->hp, player->max_hp, player->mana, player->max_mana);
    printf("Attack: %d | Defense: %d\n", player->attack, player->defense);
}