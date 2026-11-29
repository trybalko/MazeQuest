#ifndef ITEMS_H
#define ITEMS_H

typedef enum {
    POTION,
    WEAPON,
    ARMOR
} ItemType;

typedef enum {
    SMALL_HEAL_POTION,
    BIG_HEAL_POTION,
    MANA_POTION,
    STRENGTH_POTION,
    DEFENSE_POTION,

    WOODEN_SWORD,
    IRON_SWORD,
    STEEL_SWORD,
    FIRE_SWORD,
    CRYSTAL_SWORD,

    LEATHER_ARMOR,
    IRON_ARMOR,
    STEEL_ARMOR,
    MAGIC_ARMOR,
    CRYSTAL_ARMOR,

    ITEM_COUNT
} Items;

typedef struct {
    Items id;
    ItemType type;
    char name[30];
    int price;
    int effect;
} Item;

const Item* item_get(Items id);

#endif
