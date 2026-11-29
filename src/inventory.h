#ifndef INVENTORY_H
#define INVENTORY_H
#include "items.h"
#include "player.h"
#define INVENTORY_CAPACITY 10

//Structure that saves info about item and its count in the inventory
typedef struct {
    Items id;
    int quantity;
} ItemStack;

//inventory
typedef struct {
    ItemStack slots[INVENTORY_CAPACITY];
    int count;
} Inventory;

//inventory methods that are implemented in inventory.c
void inventory_init(Inventory* inventory);
int inventory_add(Inventory* inventory, Items id, int quantity);
int inventory_remove(Inventory* inventory, Items id, int quantity);
void inventory_show(Inventory* inventory);
int inventory_use(Inventory* inventory, Player* player, Items id);

#endif