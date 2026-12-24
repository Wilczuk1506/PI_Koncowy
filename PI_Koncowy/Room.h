#pragma once
#include <vector>

#include "Enemy.h"
#include "Random.h"
class Room
{
public:
	std::vector<Enemy> enemies;
	std::vector<std::string> roomRewardPocketItemNames;

	//będzie trzeba dodać jeszcze jakiś balans ale póki co to jebać
    Room(int roomSize) {
        for (int i = 0; i < roomSize; i++) {
            enemies.push_back(Random::enemy());
            roomRewardPocketItemNames.push_back(Random::pocketItemName());
        }
    }
};

