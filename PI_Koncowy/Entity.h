#pragma once
#include <string>
#include <vector>
#include "Item.h"
class Entity
{
public:
    int healthPoints;
    int damagePoints;

    void ReduceHealthPoints(int amount) {
        this->healthPoints -= amount;
    }
    void IncreaseHealthPoints(int amount) {
        this->healthPoints += amount;
    }

    void ReduceDamagePoints(int amount) {
        this->damagePoints -= amount;
    }
    void IncreaseDamagePoints(int amount) {
        this->damagePoints += amount;
    }
};

class Player : public Entity{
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

    std::string AttackEnemy(Enemy& enemy) {
        float chance = (rand() % 100 + 1) / 100.0f;
        if (chance <= this->critChance) {
            enemy.IncreaseHealthPoints(2 * this->damagePoints);
            return "Critical hit! -" + this->damagePoints;
        }
        else {
            enemy.IncreaseHealthPoints(this->damagePoints);
            return "Enemy hit! -" + this->damagePoints;
        }
    }
};

class Enemy : public Entity{
public:
    std::string name;

    std::string AttackPlayer() {
        int chance = rand() % 20 + 1;
        if (chance >= GameManager::Instance().player.armorClass) {
            GameManager::Instance().player.ReduceHealthPoints(this->damagePoints);
            return this->name + " hit you for " + std::to_string(this->damagePoints) + " damage!";
        }
        else {
            return this->name + " missed!";
        }
    }
};

class Boss : public Enemy {
        
};

