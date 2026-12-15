#pragma once
#include <vector>
#include "Entity.h"
class FightManager
{
	std::vector<Enemy> enemies;

	enum FightStage {
		player,
		enemies
	};

};

