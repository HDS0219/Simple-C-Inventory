#include <stdio.h>
#include <string.h>

#define ITEM_MAX 5

typedef struct {
    char name[50];
    int value;
    int type;   // 1 = battle, 2 = buff
} Item;

typedef struct {
    char name[50];
    int gold;
    Item inventory[ITEM_MAX];
    int numItems; // how many items are actually stored (0..ITEM_MAX)
} Player;

/*
    Returns:
    0 = success
    1 = error
*/
int addItem(Player *p, Item item) {
    if (p->numItems >= ITEM_MAX) {
        printf("Inventory full!\n");
        return 1;
    }

    p->inventory[p->numItems] = item;
    p->numItems++;
    return 0;
}

/*
    Removes an item by index (shifts items left).

    Returns:
    0 = success
    1 = error
*/
int removeItem(Player *p, int index) {
    if (p->numItems <= 0) {
        printf("No items to remove.\n");
        return 1;
    }

    if (index < 0 || index >= p->numItems) {
        printf("Invalid index.\n");
        return 1;
    }

    for (int i = index; i < p->numItems - 1; i++) {
        p->inventory[i] = p->inventory[i + 1];
    }

    p->numItems--;
    return 0;
}

void printItems(const Item *items, int count) {
    for (int i = 0; i < count; i++) {
        printf("Item %d\n", i);
        printf("Name : %s\n", items[i].name);
        printf("Value: %d\n", items[i].value);
        printf("Type : %d\n\n", items[i].type);
    }
}

/*
    Uses an item by index (demo behavior) and removes it.

    Returns:
    0 = success
    1 = error
*/
int useItem(Player *p, int index) {
    if (p->numItems <= 0) {
        printf("No items to use.\n");
        return 1;
    }

    if (index < 0 || index >= p->numItems) {
        printf("Invalid index.\n");
        return 1;
    }

    if (p->inventory[index].type == 1) {
        printf("Attack item used!\n");
    } else if (p->inventory[index].type == 2) {
        printf("Buff item used!\n");
    } else {
        printf("Unknown item type.\n");
        return 1;
    }

    return removeItem(p, index);
}

int main(void) {
    Player player;
    player.numItems = 0;
    strcpy(player.name, "Player");
    player.gold = 100;

    // Item types:
    // 1 = battle
    // 2 = buff

    Item sword;
    strcpy(sword.name, "GreatSword");
    sword.type = 1;
    sword.value = 50;

    Item healingPotion;
    strcpy(healingPotion.name, "Healing_Potion");
    healingPotion.type = 2;
    healingPotion.value = 10;

    addItem(&player, sword);
    addItem(&player, healingPotion);

    printf("Player name: %s\n", player.name);
    printf("Gold: %d\n\n", player.gold);

    printf("=== Inventory (%d/%d) ===\n\n", player.numItems, ITEM_MAX);
    printItems(player.inventory, player.numItems);

    // Demo: use the first item
    useItem(&player, 0);

    printf("\n=== Inventory after using item (0) ===\n\n");
    printItems(player.inventory, player.numItems);

    return 0;
}
