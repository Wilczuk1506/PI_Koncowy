#pragma once
#include <string>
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

	Enemy(std::string name, int health, int damage, float physicalReduction, int toHitBonus) {
		counter++;
		this->name = name;
		this->health = health;
		this->damage = damage;
		this->physicalReduction = physicalReduction;
		this->toHitBonus = toHitBonus;
		this->id = counter;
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

