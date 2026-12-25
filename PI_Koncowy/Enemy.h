#pragma once
#include <string>
#include <utility>

#include "GameManager.h"

class Enemy
{
public:
	inline static int counter = 0;
	std::string name;
	int health;
	int damage;
	float physicalReduction;
	int toHitBonus;
	int id;
	bool isAlive = true;

	Enemy(std::string name, int health, int damage, float physicalReduction, int toHitBonus) :
		name(name),
		health(health),
		damage(damage),
		physicalReduction(physicalReduction),
		toHitBonus(toHitBonus),
		id(++counter)
	{
	}

	void ReduceHealth(int damage, bool isCritical) {
		if (!isAlive || damage <= 0)
			return;

		this->health = (std::max)(0, this->health - damage);

		const std::string critMsg = isCritical ? "Critical hit! " : "";

		if (health == 0 && isAlive) {
			isAlive = false;
			//będzie musiał zostać dodany listener na to miejsce w Liście enemy w pokoju, który chowa przeciwnika po tym jak został pokonany
			GameManager::Instance().ChangeMessage(critMsg + name + " has been defeated!");

			GameManager::Instance().events.OnEnemyDefeated.Invoke(*this);
			return;
		}

		GameManager::Instance().ChangeMessage(critMsg + name + " has taken " + std::to_string(damage) + " damage!");
	}
};
