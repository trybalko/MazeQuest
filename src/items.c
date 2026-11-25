
#include "items.h"

#include <stddef.h>

// Масив усіх предметів у грі
static const Item items[ITEM_COUNT] = {

    // Potions
    {SMALL_POTION, POTION, "Small Potion", 10, 20},
    {BIG_POTION, POTION, "Big Potion", 25, 50},
    {MANA_POTION, POTION, "Mana Potion", 15, 30},
    {STRENGTH_POTION, POTION, "Strength Potion", 20, 5},
    {DEFENSE_POTION, POTION, "Defense Potion", 20, 5},

    // Weapons
    {WOODEN_SWORD, WEAPON, "Wooden Sword", 15, 3},
    {IRON_SWORD, WEAPON, "Iron Sword", 40, 7},
    {STEEL_SWORD, WEAPON, "Steel Sword", 70, 12},
    {FIRE_SWORD, WEAPON, "Fire Sword", 120, 18},
    {CRYSTAL_SWORD, WEAPON, "Crystal Sword", 200, 25},

    // Armor
    {LEATHER_ARMOR, ARMOR, "Leather Armor", 15, 2},
    {IRON_ARMOR, ARMOR, "Iron Armor", 40, 5},
    {STEEL_ARMOR, ARMOR, "Steel Armor", 70, 8},
    {MAGIC_ARMOR, ARMOR, "Magic Armor", 120, 12},
    {CRYSTAL_ARMOR, ARMOR, "Crystal Armor", 200, 18}
};


// Отримання інформації про предмет
const Item* item_get(Items id) {

    if (id < 0 || id >= ITEM_COUNT) {
        return NULL;
    }

    return &items[id];
}
