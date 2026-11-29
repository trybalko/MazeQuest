#include "shop.h"
#include "game.h"
#include <conio.h>
#include <stdio.h>
#include <stdlib.h>

static const Items stock[3][5] = {
    {SMALL_HEAL_POTION, BIG_HEAL_POTION, MANA_POTION,
     STRENGTH_POTION, DEFENSE_POTION},
    {WOODEN_SWORD, IRON_SWORD, STEEL_SWORD,
     FIRE_SWORD, CRYSTAL_SWORD},
    {LEATHER_ARMOR, IRON_ARMOR, STEEL_ARMOR,
     MAGIC_ARMOR, CRYSTAL_ARMOR}
};

// buying items logic
static void buy_category(Game* game, ItemType type, const char* title) {
    while (1) {
        system("cls");
        printf("=== %s ===\nGold: %d\n\n", title, game->player.gold);

        for (int i = 0; i < 5; i++) {
            const Item* item = item_get(stock[type][i]);
            printf("%d. %s - %d gold\n", i + 1, item->name, item->price);
        }
        printf("\n0. Back\nChoose an item: ");

        int key = _getch();
        if (key == '0') {
            return;
        }
        if (key < '1' || key > '5') {
            continue;
        }

        const Item* item = item_get(stock[type][key - '1']);
        if (game->player.gold < item->price) {
            printf("\nNot enough gold.");
        } else if (inventory_add(&game->inventory, item->id, 1)) {
            game->player.gold -= item->price;
            printf("\nBought %s.", item->name);
        }

        _getch();
    }
}

static void sell_items(Game* game) {
    while (1) {
        system("cls");
        printf("=== Sell items ===\nGold: %d\n\n", game->player.gold);

        if (game->inventory.count == 0) {
            printf("Inventory is empty.\nPress any key...");
            _getch();
            return;
        }

        for (int i = 0; i < game->inventory.count; i++) {
            const Item* item = item_get(game->inventory.slots[i].id);
            char key = i == 9 ? '0' : (char)('1' + i);
            printf("%c. %s x%d\n", key, item->name,
                   game->inventory.slots[i].quantity);
        }
        printf("\n0 selects item 10 when inventory is full; otherwise it returns.\n");

        int key = _getch();
        if (key == '0' && game->inventory.count < INVENTORY_CAPACITY) {
            return;
        }

        int index = key == '0' ? 9 : key - '1';
        if (index < 0 || index >= game->inventory.count) {
            continue;
        }

        Items id = game->inventory.slots[index].id;
        const Item* item = item_get(id);
        int sell_price = item->price / 2;

        if (id == game->player.equipped_weapon ||
            id == game->player.equipped_armor) {
            printf("\nUnequip this item before selling it.");
        } else if (inventory_remove(&game->inventory, id, 1)) {
            game->player.gold += sell_price;
            printf("\nSold %s for %d gold.", item->name, sell_price);
        }
        _getch();
    }
}

void shop_start(struct Game* game) {
    while (1) {
        system("cls");
        printf("=== SHOP ===\nGold: %d\n\n", game->player.gold);
        printf("1. Potions\n2. Weapons\n3. Armor\n4. Sell items\n0. Leave shop\n");

        switch (_getch()) {
            case '1':
                buy_category(game, POTION, "Potions");
                break;
            case '2':
                buy_category(game, WEAPON, "Weapons");
                break;
            case '3':
                buy_category(game, ARMOR, "Armor");
                break;
            case '4':
                sell_items(game);
                break;
            case '0':
                return;
        }
    }
}
