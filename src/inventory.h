#ifndef INVENTORY_H
#define INVENTORY_H

#include "items.h"
#include "player.h"

#define INVENTORY_CAPACITY 10

// Один слот інвентаря
typedef struct {
    Items id;
    int quantity;
} ItemStack;

// Інвентар гравця
typedef struct {
    ItemStack slots[INVENTORY_CAPACITY];
    int count;
} Inventory;


// Функції інвентаря
void inventory_init(Inventory* inventory);

int inventory_add(Inventory* inventory, Items id, int quantity);

int inventory_remove(Inventory* inventory, Items id, int quantity);

void inventory_show(Inventory* inventory);

int inventory_use(Inventory* inventory, Player* player, Items id);

#endif