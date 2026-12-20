#pragma once
#include <string>
class Enemy
{
public:
	std::string name;
	int health_points;
	int damage_points;
	float physical_reduction = 0;
	float magic_reduction = 0;
	int to_hit_bonus;

	std::string TriggerDeath() {
		return "You defeated " + this->name;
	}
};

