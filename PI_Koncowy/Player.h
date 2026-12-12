#pragma once
#include <vector>
#include "Item.h"

class Player {
public:
    int health;
    int damage;
    int armor_class;

    std::vector<Item> inventory;

    Player();

    void AddItemToInventory(const Item& item);
};