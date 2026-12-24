#pragma once
#include <vector>

#include "Enemy.h"
#include "Random.h"
class Room
{
public:
	std::vector<Enemy> enemies;
	std::string roomRewardPocketItemName;

	//będzie trzeba dodać jeszcze jakiś balans ale póki co to jebać
	Room() :
		enemies{
			Random::enemy(),
			Random::enemy(),
			Random::enemy()
		},
		roomRewardPocketItemName(Random::pocketItemName())
	{
	}
};

