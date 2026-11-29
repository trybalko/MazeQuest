#include "items.h"
#include <stddef.h>

//constants of items to simplify their calling
static const Item items[ITEM_COUNT] = {

    {SMALL_HEAL_POTION, POTION, "Small Heal Potion", 10, 20},
    {BIG_HEAL_POTION, POTION, "Big Heal Potion", 25, 50},
    {MANA_POTION, POTION, "Mana Potion", 15, 30},
    {STRENGTH_POTION, POTION, "Strength Potion", 20, 5},
    {DEFENSE_POTION, POTION, "Defense Potion", 20, 5},

    {WOODEN_SWORD, WEAPON, "Wooden Sword", 15, 3},
    {IRON_SWORD, WEAPON, "Iron Sword", 40, 7},
    {STEEL_SWORD, WEAPON, "Steel Sword", 70, 12},
    {FIRE_SWORD, WEAPON, "Fire Sword", 120, 18},
    {CRYSTAL_SWORD, WEAPON, "Crystal Sword", 200, 25},

    {LEATHER_ARMOR, ARMOR, "Leather Armor", 15, 2},
    {IRON_ARMOR, ARMOR, "Iron Armor", 40, 5},
    {STEEL_ARMOR, ARMOR, "Steel Armor", 70, 8},
    {MAGIC_ARMOR, ARMOR, "Magic Armor", 120, 12},
    {CRYSTAL_ARMOR, ARMOR, "Crystal Armor", 200, 18}
};

//getter, returns item
const Item* item_get(Items id) {

    if (id < 0 || id >= ITEM_COUNT) {
        return NULL;
    }

    return &items[id];
}
