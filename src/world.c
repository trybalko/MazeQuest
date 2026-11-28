#include "world.h"
#include "mechanics.h"
#include "shop.h"
#include <string.h>

void world_init(Game* game) {

    const char* initial_map[MAP_HEIGHT] = {
        "##########",
        "#P.$#...E#",
        "#s#.#.#..#",
        "#.#w..#..#",
        "#.g.#....#",
        "###.#.##.#",
        "#..k#....#",
        "#.###.##.#",
        "#.....D..#",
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

    Enemies enemy_type;
    bool is_enemy = true;
    switch (destination) {
        case 's': enemy_type = SLIME; break;
        case 'w': enemy_type = WOLF; break;
        case 'k': enemy_type = SKELETON; break;
        case 'g': enemy_type = GOBLIN; break;
        case 'D': enemy_type = DARK_KNIGHT; break;
        default: is_enemy = false; break;
    }

    if (is_enemy) {
        if (!combat_start(game, enemy_type)) {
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