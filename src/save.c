#include "save.h"

#include <stdio.h>
#include <string.h>

#define SAVE_VERSION 1

int clear_save_file(const char* path) {
    if (path == NULL) {
        return 0;
    }

    FILE* file = fopen(path, "w");
    if (file == NULL) {
        return 0;
    }

    return fclose(file) == 0;
}

static int valid_map_tile(char tile) {
    return tile == '#' || tile == '.' || tile == '$' || tile == 'E' ||
           tile == 's' || tile == 'w' || tile == 'k' || tile == 'g' ||
           tile == 'D' || tile == 'T';
}

static int valid_game(const Game* game) {
    if (game == NULL ||
        game->player.x < 0 || game->player.x >= MAP_WIDTH ||
        game->player.y < 0 || game->player.y >= MAP_HEIGHT ||
        game->player.max_hp <= 0 ||
        game->player.hp < 0 || game->player.hp > game->player.max_hp ||
        game->player.max_mana < 0 ||
        game->player.mana < 0 || game->player.mana > game->player.max_mana ||
        game->player.level < 1 || game->player.level > PLAYER_MAX_LEVEL ||
        game->player.exp < 0 || game->player.gold < 0 ||
        game->inventory.count < 0 ||
        game->inventory.count > INVENTORY_CAPACITY) {
        return 0;
    }

    if (game->player.level == PLAYER_MAX_LEVEL) {
        if (game->player.exp != 0 || game->player.xp_for_next_lvl != 0) {
            return 0;
        }
    } else if (game->player.xp_for_next_lvl <= 0 ||
               game->player.exp >= game->player.xp_for_next_lvl) {
        return 0;
    }

    for (int y = 0; y < MAP_HEIGHT; y++) {
        if (game->map[y][MAP_WIDTH] != '\0') {
            return 0;
        }
        for (int x = 0; x < MAP_WIDTH; x++) {
            if (!valid_map_tile(game->map[y][x])) {
                return 0;
            }
        }
    }
    if (game->map[game->player.y][game->player.x] == '#') {
        return 0;
    }

    for (int i = 0; i < game->inventory.count; i++) {
        const Item* item = item_get(game->inventory.slots[i].id);
        if (item == NULL || game->inventory.slots[i].quantity <= 0) {
            return 0;
        }
        for (int j = 0; j < i; j++) {
            if (game->inventory.slots[i].id == game->inventory.slots[j].id) {
                return 0;
            }
        }
    }

    if (game->player.equipped_weapon != (Items)-1) {
        const Item* weapon = item_get(game->player.equipped_weapon);
        if (weapon == NULL || weapon->type != WEAPON) {
            return 0;
        }
    }
    if (game->player.equipped_armor != (Items)-1) {
        const Item* armor = item_get(game->player.equipped_armor);
        if (armor == NULL || armor->type != ARMOR) {
            return 0;
        }
    }

    return 1;
}

int save_game(const Game* game, const char* path) {
    if (path == NULL || !valid_game(game)) {
        return 0;
    }

    FILE* file = fopen(path, "w");
    if (file == NULL) {
        return 0;
    }

    const Player* p = &game->player;
    int ok = fprintf(file, "MAZE_QUEST_SAVE %d\n", SAVE_VERSION) >= 0 &&
        fprintf(file,
                "%d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d\n",
                p->x, p->y, p->hp, p->max_hp, p->mana, p->max_mana,
                p->attack, p->defense, p->base_attack, p->base_defense,
                p->strength_bonus, p->defense_bonus,
                (int)p->equipped_weapon, (int)p->equipped_armor,
                p->level, p->exp, p->gold, p->xp_for_next_lvl) >= 0 &&
        fprintf(file, "%d %d\n", game->inventory.count, game->won ? 1 : 0) >= 0;

    for (int i = 0; ok && i < game->inventory.count; i++) {
        ok = fprintf(file, "%d %d\n",
                     (int)game->inventory.slots[i].id,
                     game->inventory.slots[i].quantity) >= 0;
    }
    for (int y = 0; ok && y < MAP_HEIGHT; y++) {
        ok = fprintf(file, "%s\n", game->map[y]) >= 0;
    }

    if (fclose(file) != 0) {
        ok = 0;
    }
    return ok;
}

int load_game(Game* game, const char* path) {
    if (game == NULL || path == NULL) {
        return 0;
    }

    FILE* file = fopen(path, "r");
    if (file == NULL) {
        return 0;
    }

    Game loaded = {0};
    int version;
    int inventory_count;
    int won;
    int ok = fscanf(file, "MAZE_QUEST_SAVE %d", &version) == 1 &&
             version == SAVE_VERSION;

    Player* p = &loaded.player;
    if (ok) {
        int equipped_weapon;
        int equipped_armor;
        ok = fscanf(file,
                    "%d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d",
                    &p->x, &p->y, &p->hp, &p->max_hp, &p->mana, &p->max_mana,
                    &p->attack, &p->defense, &p->base_attack, &p->base_defense,
                    &p->strength_bonus, &p->defense_bonus,
                    &equipped_weapon, &equipped_armor,
                    &p->level, &p->exp, &p->gold, &p->xp_for_next_lvl) == 18;
        if (ok) {
            p->equipped_weapon = (Items)equipped_weapon;
            p->equipped_armor = (Items)equipped_armor;
        }
    }
    if (ok) {
        ok = fscanf(file, "%d %d", &inventory_count, &won) == 2 &&
             inventory_count >= 0 && inventory_count <= INVENTORY_CAPACITY &&
             (won == 0 || won == 1);
    }

    if (ok) {
        loaded.inventory.count = inventory_count;
        loaded.won = won != 0;
        loaded.running = true;
        for (int i = 0; i < inventory_count; i++) {
            int id;
            int quantity;
            if (fscanf(file, "%d %d", &id, &quantity) != 2) {
                ok = 0;
                break;
            }
            loaded.inventory.slots[i].id = (Items)id;
            loaded.inventory.slots[i].quantity = quantity;
        }
    }

    for (int y = 0; ok && y < MAP_HEIGHT; y++) {
        if (fscanf(file, "%10s", loaded.map[y]) != 1 ||
            strlen(loaded.map[y]) != MAP_WIDTH) {
            ok = 0;
        }
    }

    if (ok) {
        int extra;
        do {
            extra = fgetc(file);
        } while (extra == ' ' || extra == '\t' || extra == '\n' ||
                 extra == '\r' || extra == '\f' || extra == '\v');
        if (extra != EOF || ferror(file)) {
            ok = 0;
        }
    }

    if (fclose(file) != 0) {
        ok = 0;
    }

    if (!ok || !valid_game(&loaded)) {
        return 0;
    }

    *game = loaded;
    return 1;
}
