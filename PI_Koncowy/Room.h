#pragma once
#include <vector>
#include "Entity.h"
class Room
{
public:
	std::vector<Enemy> list_of_enemies;
	Item room_reward;

	Room(std::vector<Enemy> list_of_enemies, Item room_reward) {

	}
};

