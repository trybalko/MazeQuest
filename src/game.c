#include "game.h"
#include "world.h"
#include "shop.h"
#include "save.h"

#include <stdio.h>
#include <stdlib.h>
#include <conio.h>

void game_init(Game* game) {

    player_init(&game->player);
    world_init(game);
    inventory_init(&game->inventory);

    inventory_add(&game->inventory, SMALL_POTION, 2);
    inventory_add(&game->inventory, BIG_POTION, 1);
    inventory_add(&game->inventory, MANA_POTION, 1);
    inventory_add(&game->inventory, WOODEN_SWORD, 1);
    inventory_add(&game->inventory, LEATHER_ARMOR, 1);

    game->running = true;
    game->won = false;
}

void game_show_inventory(Game* game) {
    while (1) {
        system("cls");
        inventory_show(&game->inventory);

        if (game->player.equipped_weapon >= 0) {
            const Item* weapon = item_get(game->player.equipped_weapon);
            if (weapon != NULL) {
                printf("Equipped weapon: %s\n", weapon->name);
            }
        }
        if (game->player.equipped_armor >= 0) {
            const Item* armor = item_get(game->player.equipped_armor);
            if (armor != NULL) {
                printf("Equipped armor: %s\n", armor->name);
            }
        }

        printf("\nChoose item number 1-9, A for slot 10, or 0 to close.\n");
        int key = _getch();
        if (key == '0') {
            return;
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
        inventory_use(&game->inventory, &game->player, id);
        printf("\nPress any key to continue...");
        _getch();
    }
}

void game_render(Game* game) {

    system("cls");

    printf("================================\n");
    printf("          MAZE QUEST\n");
    printf("================================\n\n");

    printf("HP: %d/%d | Mana: %d/%d\n", game->player.hp,
        game->player.max_hp, game->player.mana, game->player.max_mana);

    printf("Level: %d | EXP: %d/%d | Attack: %d | Defense: %d\n",
           game->player.level, game->player.exp, game->player.xp_for_next_lvl,
           game->player.attack, game->player.defense);
    printf("GOLD: %d\n\n", game->player.gold);

    for (int y = 0; y < MAP_HEIGHT; y++) {

        for (int x = 0; x < MAP_WIDTH; x++) {

            if (x == game->player.x &&
                y == game->player.y) {

                printf("P ");

            } else {

                printf("%c ", game->map[y][x]);
            }
        }

        printf("\n");
    }

    printf("\n");
    printf("P - Player\n");
    printf("# - Wall\n");
    printf("$ - Gold\n");
    printf("E - Exit\n");
    printf("s/w/k/g/D - Enemies\n");

    printf("\nWASD - Move | I - Inventory | T - Shop | V/F5 - Save | L/F9 - Load | Q - Quit\n");
}

void game_run(Game* game) {

    while (game->running && !game->won) {

        game_render(game);

        int key = _getch();

        switch (key) {

            case 'w':
            case 'W':
                world_move(game, 0, -1);
                break;

            case 's':
            case 'S':
                world_move(game, 0, 1);
                break;

            case 'a':
            case 'A':
                world_move(game, -1, 0);
                break;

            case 'd':
            case 'D':
                world_move(game, 1, 0);
                break;

            case 'i':
            case 'I':
                game_show_inventory(game);
                break;

            case 'q':
            case 'Q':
                game->running = false;
                break;

            case 't':
            case 'T':
                shop_start(game);
                break;

            case 'v':
            case 'V':
                if (save_game(game, GAME_SAVE_FILE)) {
                    printf("\nGame saved to %s.", GAME_SAVE_FILE);
                } else {
                    printf("\nCould not save the game to %s.", GAME_SAVE_FILE);
                }
                _getch();
                break;

            case 'l':
            case 'L':
                if (load_game(game, GAME_SAVE_FILE)) {
                    printf("\nGame loaded from %s.", GAME_SAVE_FILE);
                } else {
                    printf("\nCould not load the save file: %s.", GAME_SAVE_FILE);
                }
                _getch();
                break;

            case 0:
            case 224: {
                int function_key = _getch();

                if (function_key == 63) {
                    if (save_game(game, GAME_SAVE_FILE)) {
                        printf("\nGame saved.");
                    } else {
                        printf("\nCould not save the game.");
                    }
                    _getch();
                } else if (function_key == 67) {
                    if (load_game(game, GAME_SAVE_FILE)) {
                        printf("\nGame loaded.");
                    } else {
                        printf("\nCould not load the save file.");
                    }
                    _getch();
                }
                break;
            }
        }
    }

    system("cls");

    if (game->won) {
        printf("Congratulations!\n");
        printf("You completed the level!\n");
        printf("Collected gold: %d\n", game->player.gold);
    } else {
        printf("Game over. See you next time!\n");
    }
}

