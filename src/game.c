#include "game.h"
#include "world.h"

#include <stdio.h>
#include <stdlib.h>
#include <conio.h>

void game_init(Game* game) {

    world_init(game);

    game->player.hp = 100;
    game->player.max_hp = 100;
    game->player.gold = 0;

    game->running = true;
    game->won = false;
}

void game_render(Game* game) {

    system("cls");

    printf("================================\n");
    printf("          MAZE QUEST\n");
    printf("================================\n\n");

    printf("HP: %d/%d\n", game->player.hp,
        game->player.max_hp);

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

    printf("\nWASD - Move | Q - Quit\n");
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

            case 'q':
            case 'Q':
                game->running = false;
                break;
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