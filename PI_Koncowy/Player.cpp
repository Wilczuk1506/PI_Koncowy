#include "Player.h"

Player::Player()
{
    health = 5;
    damage = 3;
    armor_class = 3;
}

void Player::AddItemToInventory(const Item& item)
{
    inventory.push_back(item);
}