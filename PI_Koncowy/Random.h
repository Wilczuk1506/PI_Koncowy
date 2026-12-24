#pragma once
#include "Enemy.h"
class Random
{
public:
	static Enemy enemy() {
		return Enemy{
			("Enemy" + std::to_string(Enemy::counter + 1)),
			randomRange(50, 100),
			randomRange(5, 10),
			float(randomRange(1, 100) / 100),
			randomRange(0, 10)
		};
	}

	static int randomRange(int min, int max) {
		return rand() % (max - min + 1) + min;
	}
};

