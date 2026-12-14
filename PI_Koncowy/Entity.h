#pragma once
#include <string>
#include <vector>
#include "Item.h"
class Entity
{
public:
    int healthPoints;
    int damagePoints;
};

class Player : Entity{
public:
    std::vector<Item> inventory;

    int armorClass;
    float critChance;

    Player()
    {
        healthPoints = 5;
        damagePoints = 3;
        armorClass = 3;
        critChance = 0.5f;
    }

    void AddItemToInventory(const Item& item)
    {
        inventory.push_back(item);
    }
};

class Enemy : Entity{
public:
    std::string name;
};

