#include "world.h"
#include "mechanics.h"
#include <string.h>

void world_init(Game* game) {
//main map
    const char* initial_map[MAP_HEIGHT] = {
        "##########",
        "#P.$#...E#",
        "#&#.#.#..#",
        "#.#&..#..#",
        "#.&.#....#",
        "###.#.##.#",
        "#..&#....#",
        "#.###.##.#",
        "#.....&..#",
        "##########"
    };

    for (int i = 0; i < MAP_HEIGHT; i++) {
        strcpy(game->map[i], initial_map[i]);
    }

    game->player.x = 1;
    game->player.y = 1;

    game->map[1][1] = '.';
}

void world_move(Game* game, int dx, int dy) {

    //player movements (updating x,y)
    int new_x = game->player.x + dx;
    int new_y = game->player.y + dy;
    
    if (new_x < 0 || new_x >= MAP_WIDTH ||
        new_y < 0 || new_y >= MAP_HEIGHT) {
        return;
        }

    char destination = game->map[new_y][new_x];

    if (destination == '#') {
        return;
    }

    if (destination == '$') {
        game->player.gold += 10;
        game->map[new_y][new_x] = '.';
    }

    if (destination == 'E') {
        game->won = true;
        return;
    }

    if (destination == '&') {
        Enemies enemy_type;
        if (new_x == 1 && new_y == 2) {
            enemy_type = GIANT_SPIDER;
        } else if (new_x == 3 && new_y == 3) {
            enemy_type = BANDIT;
        } else if (new_x == 2 && new_y == 4) {
            enemy_type = GHOST;
        } else if (new_x == 3 && new_y == 6) {
            enemy_type = SKELETON;
        } else {
            enemy_type = DARK_KNIGHT;
        }

        if (!battle_start(game, enemy_type)) {
            if (game->player.hp <= 0) {
                game->running = false;
            }
            return;
        }
        game->map[new_y][new_x] = '.';
    }

    game->player.x = new_x;
    game->player.y = new_y;
}