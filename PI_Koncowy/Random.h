#pragma once
#include <string>
#include <random>
#include <optional>
#include <algorithm>
#include <cmath>

#include "Enemy.h"
#include "ConstValues.h"
#include "PassiveItem.h"
class Random
{
private:
	struct EnemyModifiers {
		double health;
		double damage;
		double physicalResistance;
		double toHitBonus;
	};

	static EnemyModifiers getEnemyModifiers(EnemyType type) {
		switch (type) {
		case EnemyType::Tank:
			return { 1.5, 0.7, 1.2, 0.8 };

		case EnemyType::Berserker:
			return { 0.8, 1.5, 0.7, 1.0 };

		case EnemyType::Swift:
			return { 0.6, 1.3, 0.8, 1.5 };

		default:
			return { 1.0, 1.0, 1.0, 1.0 };
		}
	}

	inline static std::mt19937 gen{ std::random_device{}() };

public:
	static PassiveItem passiveItem(int level) {
		static int counter = 0;

		int stats[] { 
			ConstValues::Passive::BaseStats::MAX_HP, 
			ConstValues::Passive::BaseStats::DAMAGE,
			ConstValues::Passive::BaseStats::CRIT_RATE,
			ConstValues::Passive::BaseStats::ARMOR_CLASS
		};

		int statsAmount = std::size(stats);
		int randomStatIndex = randomRange(0, statsAmount - 1);

		for (int i = 0; i < statsAmount - 1; i++) {
			if (randomStatIndex == i) {
				stats[i] *= level;
			}
			else {
				stats[i] *= 0;
			}
		}

		return PassiveItem{"Item " + std::to_string(++counter), stats[0], stats[1], stats[2], stats[3]};
	}

	static Enemy enemy(int level) {
		static int counter = 0;

		EnemyType enemyType = randomEnemyType();
		EnemyModifiers enemyModifiers = getEnemyModifiers(enemyType);

		int health = randomRange(level * 5, level * 10, level * 7.5, level);
		int damage = randomRange(level, level * 5, level * 3, level);
		int toHitBonus = randomRange(0, 10, level, 1);

		float physRes = randomRange(5, 90, (std::min)(50, 7 * level + 1), (std::min)(20, level + 5)) / 100.0f;
		physRes = std::clamp(static_cast<float>(physRes * enemyModifiers.physicalResistance), 0.05f, 0.90f);
		physRes = std::round(physRes * 100.0f) / 100.0f;

		float magicRes = 1 - physRes;

		return Enemy{
			enemyType,
			"Enemy" + std::to_string(++counter) + " " + std::to_string(level),
			static_cast<int>(std::round(health * enemyModifiers.health)),
			static_cast<int>(std::round(damage * enemyModifiers.damage)),
			physRes,
			magicRes,
			std::clamp(static_cast<int>(std::round(toHitBonus * enemyModifiers.toHitBonus)), 0, 50),
		};
	}

	static EnemyType randomEnemyType() {
		static std::discrete_distribution<int> dist{ 1, 5, 1, 1 }; //normalny, tank, berserk, swift chyba

		return static_cast<EnemyType>(dist(gen));
	}

	static int randomRange(int min, int max, std::optional<double> mean = std::nullopt, double standardDeviation = 10.0) {
		if (min > max)
			std::swap(min, max);
		if (standardDeviation <= 0.0 || !std::isfinite(standardDeviation))
			standardDeviation = 10.0;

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

