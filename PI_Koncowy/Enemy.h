#pragma once
#include <string>
class Enemy
{
public:
	std::string name;
	int health;
	int damage;
	float physicalReduction;
	int toHitBonus;

	Enemy(std::string name, int health, int damage, float physicalReduction, int toHitBonus) {
		this->name = name;
		this->health = health;
		this->damage = damage;
		this->physicalReduction = physicalReduction;
		this->toHitBonus = toHitBonus;
	}

	std::string ReduceHealth(int damage) {
		health -= damage;

		if (health <= 0) {
			//będzie musiał zostać dodany listener na to miejsce w Liście enemy w pokoju, który chowa przeciwnika po tym jak został pokonany
			return name + " has been defeated!";
		}

		return name + " has taken " + std::to_string(damage) + " damage!";
	}
};

