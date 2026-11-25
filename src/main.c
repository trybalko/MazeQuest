
#include <conio.h>
#include <stdio.h>
#include <stdlib.h>

#include "game.h"

int main() {

    Game game;

    int choice;

    while (1) {

        system("cls");

        printf("================================\n");
        printf("          MAZE QUEST\n");
        printf("================================\n\n");

        printf("1. New Game\n");
        printf("2. Exit\n\n");

        printf("Choose: ");

        // Зчитуємо клавішу без Enter
        choice = _getch();

        if (choice == '1') {

            game_init(&game);
            game_run(&game);

            printf("\nPress any key to continue...");
            _getch();

        } else if (choice == '2') {

            break;

        } else {

            printf("\nInvalid choice!");
            _getch();
        }
    }

    return 0;
}
