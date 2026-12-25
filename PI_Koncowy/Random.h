#pragma once
#include <string>
#include <random>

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
		static std::mt19937 gen(std::random_device{}());

		std::uniform_int_distribution<int> dist(min, max);

		return dist(gen);
	}

	static std::string pocketItemName() {
		static const std::string items[] = { ConstValues::PocketItems::Bomb::NAME, ConstValues::PocketItems::Shield::NAME, ConstValues::PocketItems::HealthPotion::NAME};
		return items[randomRange(0, std::size(items) - 1)];
	}
};

