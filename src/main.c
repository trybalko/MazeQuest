#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include "game.h"
#include "save.h"

//main module of the game
int main() {

    Game game;
    //choice of the key
    int choice;

    while (1) {
        //updating what is shown
        system("cls");

        printf("================================\n");
        printf("          DARK LABYRINTH\n");
        printf("================================\n\n");

        printf("1. New Game\n");
        printf("2. Load Game\n");
        printf("3. Exit\n\n");

        printf("Choose: ");
        choice = _getch();

        if (choice == '1') {

            if (!clear_save_file(GAME_SAVE_FILE)) {
                printf("\nCould not clear the previous save: %s\n",
                       GAME_SAVE_FILE);
                _getch();
                continue;
            }

            game_init(&game);
            game_run(&game);
            printf("\nPress any key to continue...");
            _getch();

        } else if (choice == '2') {

            if (!load_game(&game, GAME_SAVE_FILE)) {
                printf("\nCould not load a save from %s.\n",
                       GAME_SAVE_FILE);
                printf("Start a new game and save it with V first.\n");
                _getch();
                continue;
            }

            game_run(&game);

            printf("\nPress any key to continue...");
            _getch();

        } else if (choice == '3') {
            break;

        } else {
            printf("\nInvalid choice!");
            _getch();
        }
    }

    return 0;
}
