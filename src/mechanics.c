#include "mechanics.h"

#include "game.h"

#include <conio.h>
#include <stdio.h>
#include <stdlib.h>

static const char* enemy_name(Enemies type) {
    switch (type) {
        case SLIME: return "Slime";
        case WOLF: return "Wolf";
        case SKELETON: return "Skeleton";
        case GOBLIN: return "Goblin";
        case DARK_KNIGHT: return "Dark Knight";
        default: return "Unknown enemy";
    }
}

static int ability_cost(Ability ability) {
    switch (ability) {
        case ABILITY_POWER_STRIKE: return 0;
        case ABILITY_FIREBALL: return 8;
        case ABILITY_HEAL: return 10;
        case ABILITY_GUARD: return 5;
        case ABILITY_FOCUS: return 0;
        default: return -1;
    }
}

static bool use_ability(Player* player, Enemy* enemy, Ability ability,
                        bool* guarding) {
    int cost = ability_cost(ability);
    if (cost < 0 || player->mana < cost) {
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
        case ABILITY_GUARD:
            player->mana -= cost;
            *guarding = true;
            printf("Guard will reduce the next hit.\n");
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

static void render_battle(const Game* game, const Enemy* enemy) {
    system("cls");
    printf("========== BATTLE ==========\n");
    printf("%s HP: %d\n\n", enemy_name(enemy->type),
           enemy->hp > 0 ? enemy->hp : 0);
    player_show_status(&game->player);
    printf("\nA - Attack | 1 - Power Strike (free)\n");
    printf("2 - Fireball (8 mana) | 3 - Heal (10 mana)\n");
    printf("4 - Guard (5 mana) | 5 - Focus (restore mana)\n");
    printf("F - Flee\n");
}

bool combat_start(struct Game* game, Enemies type) {
    Enemy enemy;
    enemy_init(&enemy, type);
    bool guarding = false;

    while (game->player.hp > 0 && enemy.hp > 0) {
        render_battle(game, &enemy);
        int key = _getch();
        bool action_used = false;

        if (key == 'f' || key == 'F') {
            printf("\nYou escaped.\n");
            _getch();
            return false;
        }

        if (key == 'a' || key == 'A') {
            int damage = game->player.attack - enemy.defense;
            if (damage < 1) damage = 1;
            enemy.hp -= damage;
            printf("\nYou attack for %d damage.\n", damage);
            action_used = true;
        } else if (key >= '1' && key <= '5') {
            action_used = use_ability(
                &game->player, &enemy, (Ability)(key - '1'), &guarding);
        } else {
            continue;
        }

        if (enemy.hp <= 0) {
            break;
        }

        if (action_used) {
            int damage = enemy.attack - game->player.defense;
            if (guarding) {
                damage -= 10;
                guarding = false;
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
