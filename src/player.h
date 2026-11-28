#ifndef PLAYER_H
#define PLAYER_H

typedef enum {
    WARRIOR,
    MAGE,
    ARCHER
} Characters;

typedef struct {
    int x;
    int y;

    int hp;
    int max_hp;

    int mana;
    int max_mana;

    int attack;
    int defense;

    int level;
    int exp;
    int gold;

    int xp_for_next_lvl;

    Characters character_class;

} Player;


void player_init(Player* player);
void player_add_exp(Player* player, int amount);
void player_show_status(const Player* player);

#endif