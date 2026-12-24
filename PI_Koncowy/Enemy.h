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

	std::string ReduceHealth(int damage) {
		health -= damage;

		if (health <= 0) {
			health = 0;
			isAlive = false;
			//będzie musiał zostać dodany listener na to miejsce w Liście enemy w pokoju, który chowa przeciwnika po tym jak został pokonany
			return name + " has been defeated!";
		}

		return name + " has taken " + std::to_string(damage) + " damage!";
	}


};

