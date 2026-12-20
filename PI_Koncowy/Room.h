#pragma once
#include "Enemy.h"
#include <vector>
#include "Item.h"
class Room
{
public:
	std::vector<Enemy> enemies;
	Item reward_item;

	void GenerateRoom() {

	}

	void GiveRoomReward() {

	}
};

