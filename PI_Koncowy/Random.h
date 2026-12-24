#pragma once
#include <string>

#include "Enemy.h"
#include "ConstValues.h"
class Random
{
public:
	static Enemy enemy() {
		return Enemy{
			"Enemy" + std::to_string(Enemy::counter + 1),
			randomRange(50, 100),
			randomRange(5, 10),
			randomRange(1, 100) / 100.0f,
			randomRange(0, 10)
		};
	}

	static int randomRange(int min, int max) {
		return rand() % (max - min + 1) + min;
	}

	static std::string pocketItemName() {
		std::string items[3] = { ConstValues::PocketItems::Bomb::NAME, ConstValues::PocketItems::Shield::NAME, ConstValues::PocketItems::HealthPotion::NAME};
		return items[randomRange(0, 2)];
	}
};

