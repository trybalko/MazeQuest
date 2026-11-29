#include "mechanics.h"
#include "game.h"
#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
//constants of enemies names to simplify the code
static const char* enemy_name(Enemies type) {
    switch (type) {
        case GIANT_SPIDER: return "Giant Spider";
        case BANDIT: return "Bandit";
        case SKELETON: return "Skeleton";
        case GHOST: return "Ghost";
        case DARK_KNIGHT: return "Dark Knight";
        default: return "Unknown enemy";
    }
}
//constants of abilities names to simplify the code
static int ability_cost(Ability ability) {
    switch (ability) {
        case ABILITY_POWER_STRIKE: return 0;
        case ABILITY_FIREBALL: return 8;
        case ABILITY_HEAL: return 10;
        case ABILITY_DEFENCE: return 5;
        case ABILITY_FOCUS: return 0;
        default: return -1;
    }
}
//level to unlock ability
static int ability_required_level(Ability ability) {
    switch (ability) {
        case ABILITY_POWER_STRIKE: return 1;
        case ABILITY_FIREBALL: return 2;
        case ABILITY_HEAL: return 3;
        case ABILITY_DEFENCE: return 4;
        case ABILITY_FOCUS: return 5;
        default: return PLAYER_MAX_LEVEL + 1;
    }
}

static bool ability_is_unlocked(const Player* player, Ability ability) {
    return player != NULL &&
           player->level >= ability_required_level(ability);
}

static bool use_ability(Player* player, Enemy* enemy, Ability ability,bool* guarding) {
    if (!ability_is_unlocked(player, ability)) {
        printf("Ability locked. Required level: %d.\n",
               ability_required_level(ability));
        return false;
    }

    int cost = ability_cost(ability);
    if (cost < 0 || player-> mana < cost) {
        printf("Not enough mana or invalid ability.\n");
        return false;
    }

    switch (ability) {
        case ABILITY_POWER_STRIKE: {
            int damage = player->attack * 2 - enemy->defense;
            if (damage < 1) damage = 1;
            enemy->hp -= damage;
            printf("Power Strike deals %d damage.\n", damage);
            break;
        }
        case ABILITY_FIREBALL: {
            int damage = player->attack + 12;
            enemy->hp -= damage;
            player->mana -= cost;
            printf("Fireball deals %d damage.\n", damage);
            break;
        }
        case ABILITY_HEAL: {
            if (player->hp == player->max_hp) {
                printf("Your HP is already full.\n");
                return false;
            }
            int restored = 30;
            if (player->hp + restored > player->max_hp) {
                restored = player->max_hp - player->hp;
            }
            player->hp += restored;
            player->mana -= cost;
            printf("Heal restores %d HP.\n", restored);
            break;
        }
        case ABILITY_DEFENCE:
            player->mana -= cost;
            *guarding = true;
            printf("Defence will reduce the next hit.\n");
            break;
        case ABILITY_FOCUS: {
            int restored = 12;
            if (player->mana + restored > player->max_mana) {
                restored = player->max_mana - player->mana;
            }
            if (restored == 0) {
                printf("Your mana is already full.\n");
                return false;
            }
            player->mana += restored;
            printf("Focus restores %d mana.\n", restored);
            break;
        }
        default:
            return false;
    }
    return true;
}

static void battle(const Game* game, const Enemy* enemy) {
    system("cls");
    printf("========== BATTLE ==========\n");
    printf("%s HP: %d\n\n", enemy_name(enemy->type),
           enemy->hp > 0 ? enemy->hp : 0);
    player_show_status(&game->player);
    printf("\nA - Attack\n");

    if (ability_is_unlocked(&game->player, ABILITY_POWER_STRIKE)) {
        printf("1 - Power Strike (free)\n");
    } else {
        printf("1 - Power Strike [level %d]\n",
               ability_required_level(ABILITY_POWER_STRIKE));
    }
    if (ability_is_unlocked(&game->player, ABILITY_FIREBALL)) {
        printf("2 - Fireball (8 mana)\n");
    } else {
        printf("2 - Fireball [level %d]\n",
               ability_required_level(ABILITY_FIREBALL));
    }
    if (ability_is_unlocked(&game->player, ABILITY_HEAL)) {
        printf("3 - Heal (10 mana)\n");
    } else {
        printf("3 - Heal [level %d]\n",
               ability_required_level(ABILITY_HEAL));
    }
    if (ability_is_unlocked(&game->player, ABILITY_DEFENCE)) {
        printf("4 - Defence (5 mana)\n");
    } else {
        printf("4 - Defence [level %d]\n",
               ability_required_level(ABILITY_DEFENCE));
    }
    if (ability_is_unlocked(&game->player, ABILITY_FOCUS)) {
        printf("5 - Focus (restore mana)\n");
    } else {
        printf("5 - Focus [level %d]\n",
               ability_required_level(ABILITY_FOCUS));
    }
    printf("I - Inventory | F - Escape\n");
}

static bool use_battle_inventory(Game* game) {
    while (1) {
        system("cls");
        printf("========== BATTLE INVENTORY ==========\n");
        inventory_show(&game->inventory);
        printf("\nChoose item number 1-9, A for slot 10, or 0 to return.\n");
        int key = _getch();

        if (key == '0') {
            return false;
        }

        int index;
        if (key >= '1' && key <= '9') {
            index = key - '1';
        } else if (key == 'a' || key == 'A') {
            index = 9;
        } else {
            continue;
        }

        if (index < 0 || index >= game->inventory.count) {
            continue;
        }

        Items id = game->inventory.slots[index].id;
        bool used = inventory_use(&game->inventory, &game->player, id) != 0;
        printf("\nPress any key to continue...");
        _getch();
        return used;
    }
}

bool battle_start(struct Game* game, Enemies type) {
    Enemy enemy;
    enemy_init(&enemy, type);
    bool is_defending = false;

    while (game->player.hp > 0 && enemy.hp > 0) {
        battle(game, &enemy);
        int key = _getch();
        bool action_used = false;

        if (key == 'f' || key == 'F') {
            printf("\nYou escaped.\n");
            _getch();
            return false;
        }

        if (key == 'i' || key == 'I') {
            action_used = use_battle_inventory(game);
        } else if (key == 'a' || key == 'A') {
            int damage = (game->player.attack - enemy.defense) / 2;
            if (damage < 1) damage = 1;
            enemy.hp -= damage;
            printf("\nYou attack for %d damage.\n", damage);
            action_used = true;
        } else if (key >= '1' && key <= '5') {
            action_used = use_ability(
                &game->player, &enemy, (Ability)(key - '1'), &is_defending);
        } else {
            continue;
        }

        if (enemy.hp <= 0) {
            break;
        }

        if (action_used) {
            int damage = enemy.attack - game->player.defense + 3;
            if (is_defending) {
                damage -= 10;
                is_defending = false;
            }
            if (damage < 1) damage = 1;
            game->player.hp -= damage;
            printf("%s hits you for %d damage.\n",
                   enemy_name(enemy.type), damage);
        }

        if (game->player.hp <= 0) {
            printf("\nYou were defeated.\n");
            _getch();
            return false;
        }

        printf("\nPress any key for the next turn...");
        _getch();
    }

    int old_level = game->player.level;
    game->player.gold += enemy.gold_reward;
    player_add_exp(&game->player, enemy.exp_reward);
    system("cls");
    printf("You defeated the %s!\n", enemy_name(enemy.type));
    printf("Gained %d EXP and %d gold.\n",
           enemy.exp_reward, enemy.gold_reward);
    if (game->player.level > old_level) {
        printf("Level up! You are now level %d.\n", game->player.level);
    }
    printf("\nPress any key to continue...");
    _getch();
    return true;
}
