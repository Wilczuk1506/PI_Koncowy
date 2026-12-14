#pragma once
#include <vector>
#include "Item.h"

class Player {
public:
    int health;
    int damage;
    int armor_class;

    std::vector<Item> inventory;

    Player()
    {
        health = 5;
        damage = 3;
        armor_class = 3;
    }

    void AddItemToInventory(const Item& item)
    {
        inventory.push_back(item);
    }
};