//
// Created by Tetiana on 25.11.2026.
//

#include "inventory.h"
#include <stdio.h>

// Ініціалізація інвентаря
void inventory_init(Inventory* inventory) {

    inventory->count = 0;
}


// Додавання предмета
int inventory_add(Inventory* inventory, Items id, int quantity) {

    if (quantity <= 0 || id < 0 || id >= ITEM_COUNT) {
        return 0;
    }

    // Перевіряємо, чи предмет вже є в інвентарі
    for (int i = 0; i < inventory->count; i++) {

        if (inventory->slots[i].id == id) {

            inventory->slots[i].quantity += quantity;

            return 1;
        }
    }

    // Перевіряємо, чи є вільне місце
    if (inventory->count >= INVENTORY_CAPACITY) {
        printf("Inventory is full!\n");
        return 0;
    }

    // Додаємо новий предмет
    inventory->slots[inventory->count].id = id;

    inventory->slots[inventory->count].quantity = quantity;

    inventory->count++;

    return 1;
}


// Видалення предмета
int inventory_remove(Inventory* inventory, Items id, int quantity) {

    if (quantity <= 0) {
        return 0;
    }

    for (int i = 0; i < inventory->count; i++) {

        if (inventory->slots[i].id == id) {

            if (inventory->slots[i].quantity < quantity) {
                return 0;
            }

            inventory->slots[i].quantity -= quantity;

            // Якщо предметів більше немає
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


// Відображення інвентаря
void inventory_show(Inventory* inventory) {

    printf("\n========== INVENTORY ==========\n");

    if (inventory->count == 0) {
        printf("Inventory is empty!\n");
    }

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