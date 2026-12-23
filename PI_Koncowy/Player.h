#pragma once
#include <string>
#include "Enemy.h"
class Player
{
public:
	int health;
	int damage;
	int critRate;
	int armorClass;

	Player() {
		this->health = 100;
		this->damage = 15;
		this->critRate = 20;
		this->armorClass = 5;
	}

	std::string AttackEnemy(Enemy& enemy) {
		int trueDamage = damage * (1 - enemy.physicalReduction);

		bool isCritical = rand() % 100 + 1 >= critRate;
		if (isCritical) {
			trueDamage *= 2;
		}
		
		return (isCritical ? "Critical hit! " : "") + enemy.ReduceHealth(trueDamage);
	}

	std::string TakeDamageFromEnemy(Enemy& enemy) {
		bool isHit = rand() % 100 + 1 + enemy.toHitBonus >= armorClass;

		if (isHit) {
			health -= enemy.damage;
			return enemy.name + " hits you for " + std::to_string(enemy.damage) + " damage!";
		}

		return enemy.name + " missed!";
	}
};

