#pragma once
#include <vector>

#include "Enemy.h"
#include "Random.h"
class Room
{
public:
	std::vector<Enemy> enemies;

	//będzie trzeba dodać jeszcze jakiś balans ale póki co to jebać
	Room() {
		enemies.push_back(Random::enemy());
		enemies.push_back(Random::enemy());
		enemies.push_back(Random::enemy());
	}
};

