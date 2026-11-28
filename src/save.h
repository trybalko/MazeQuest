#ifndef GAME_SAVE_H
#define GAME_SAVE_H

#include "game.h"

#ifndef GAME_SAVE_FILE
#define GAME_SAVE_FILE "src/savegamefiles.txt"
#endif

int clear_save_file(const char* path);
int save_game(const Game* game, const char* path);
int load_game(Game* game, const char* path);

#endif
