#pragma once
#include <string>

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
		health -= damage;

		std::string critMsg = isCritical ? "Critical hit! " : "";

		if (health <= 0) {
			health = 0;
			isAlive = false;
			//będzie musiał zostać dodany listener na to miejsce w Liście enemy w pokoju, który chowa przeciwnika po tym jak został pokonany
			GameManager::Instance().ChangeMessage(critMsg + name + " has been defeated!");
			return;
		}

		GameManager::Instance().ChangeMessage(critMsg + name + " has taken " + std::to_string(damage) + " damage!");
	}


};

