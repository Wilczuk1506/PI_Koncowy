#pragma once
#include <string>
#include <random>
#include <optional>
#include <algorithm>
#include <cmath>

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

    static int randomRange(
        int min,
        int max,
        std::optional<double> mean = std::nullopt,
        double standardDeviation = 20.0
    ) {
        static std::mt19937 gen(std::random_device{}());

        if (min > max)
            std::swap(min, max);

        if (!mean.has_value()) {
            std::uniform_int_distribution<int> dist(min, max);
            return dist(gen);
        }

        std::normal_distribution<double> dist(
            mean.value(),
            standardDeviation
        );

        int result = static_cast<int>(std::round(dist(gen)));

        return std::clamp(result, min, max);
    }

	static std::string pocketItemName() {
		static const std::string items[] = { ConstValues::PocketItems::Bomb::NAME, ConstValues::PocketItems::Shield::NAME, ConstValues::PocketItems::HealthPotion::NAME };
		return items[randomRange(0, std::size(items) - 1)];
	}
};

