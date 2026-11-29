#include "inventory.h"
#include "player.h"
#include <stdio.h>

//initialization of inventory
void inventory_init(Inventory* inventory) {
    if (inventory == 0) {
        return;
    }
    //initial taken inventory slots is 0
    inventory->count = 0;
    for (int i = 0; i < INVENTORY_CAPACITY; i++) {
        inventory->slots[i].id = (Items)0;
        inventory->slots[i].quantity = 0;
    }
}

//method to add item to inventory (example: from Shop)
int inventory_add(Inventory* inventory, Items id, int quantity) {

    if (quantity <= 0 || id < 0 || id >= ITEM_COUNT) {
        return 0;
    }
    //iterating through inventory
    for (int i = 0; i < inventory->count; i++) {
        if (inventory->slots[i].id == id) {
            inventory->slots[i].quantity += quantity;
            return 1;
        }
    }

    if (inventory->count >= INVENTORY_CAPACITY) {
        printf("Inventory is full!\n");
        return 0;
    }

    inventory->slots[inventory->count].id = id;
    inventory->slots[inventory->count].quantity = quantity;
    inventory->count++;

    return 1;
}

int inventory_remove(Inventory* inventory, Items id, int quantity) {

    if (quantity <= 0) {
        return 0;
    }
    //iterating through inventory
    for (int i = 0; i < inventory->count; i++) {

        if (inventory->slots[i].id == id) {

            if (inventory->slots[i].quantity < quantity) {
                return 0;
            }
            inventory->slots[i].quantity -= quantity;

            if (inventory->slots[i].quantity == 0) {

                for (int j = i; j < inventory->count - 1; j++) {
                    inventory->slots[j] = inventory->slots[j + 1];
                }

                inventory->count--;
            }
            return 1;
        }
    }
    return 0;
}

void inventory_show(Inventory* inventory) {

    printf("\n========== INVENTORY ==========\n");

    if (inventory->count == 0) {
        printf("Inventory is empty!\n");
    }
    //iterating through inventory
    for (int i = 0; i < inventory->count; i++) {

        const Item* item = item_get(inventory->slots[i].id);
        if (item != NULL) {
            printf("%d. %-20s x%d\n",
                   i + 1,
                   item->name,
                   inventory->slots[i].quantity);
        }
    }

    printf("Slots: %d/%d\n",
           inventory->count,
           INVENTORY_CAPACITY);

    printf("===============================\n");
}
//using of the inventory items
int inventory_use(Inventory* inventory, Player* player, Items id) {
    const Item* item = item_get(id);
    if (inventory == 0 || player == 0 || item == 0) {
        return 0;
    }

    switch (id) {
        case SMALL_HEAL_POTION:
        case BIG_HEAL_POTION:
            if (player->hp >= player->max_hp) {
                printf("HP is already full.\n");
                return 0;
            }
            player->hp += item->effect;
            if (player->hp > player->max_hp) {
                player->hp = player->max_hp;
            }
            inventory_remove(inventory, id, 1);
            printf("Used %s. HP: %d/%d\n",
                   item->name, player->hp, player->max_hp);
            return 1;

        case MANA_POTION:
            if (player->mana >= player->max_mana) {
                printf("Mana is already full.\n");
                return 0;
            }
            player->mana += item->effect;
            if (player->mana > player->max_mana) {
                player->mana = player->max_mana;
            }
            inventory_remove(inventory, id, 1);
            printf("Used %s. Mana: %d/%d\n",
                   item->name, player->mana, player->max_mana);
            return 1;

        case STRENGTH_POTION:
            player->strength_bonus += item->effect;
            player->attack = player->base_attack + player->strength_bonus;
            if (player->equipped_weapon >= 0) {
                const Item* weapon = item_get(player->equipped_weapon);
                if (weapon != 0) {
                    player->attack += weapon->effect;
                }
            }
            inventory_remove(inventory, id, 1);
            printf("Used %s. Attack: %d\n", item->name, player->attack);
            return 1;

        case DEFENSE_POTION:
            player->defense_bonus += item->effect;
            player->defense = player->base_defense + player->defense_bonus;
            if (player->equipped_armor >= 0) {
                const Item* armor = item_get(player->equipped_armor);
                if (armor != 0) {
                    player->defense += armor->effect;
                }
            }
            inventory_remove(inventory, id, 1);
            printf("Used %s. Defense: %d\n", item->name, player->defense);
            return 1;

        default:
            if (item->type == WEAPON) {
                player->equipped_weapon = id;
                player->attack = player->base_attack + player->strength_bonus
                               + item->effect;
                printf("Equipped %s. Attack: %d\n", item->name, player->attack);
                return 1;
            }
            if (item->type == ARMOR) {
                player->equipped_armor = id;
                player->defense = player->base_defense + player->defense_bonus
                                + item->effect;
                printf("Equipped %s. Defense: %d\n", item->name, player->defense);
                return 1;
            }
            return 0;
    }
}