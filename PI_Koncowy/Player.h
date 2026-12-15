#pragma once
#include <vector>
#include "Item.h"
#include "Spell.h"
class Player
{
public:
	int maximum_health_points;
	int current_health_points;
	int damage_points;
	int armor_class;
	int crit_chance;
	int mana_points;
	std::vector<Item> pick_up_items;
	std::vector<Item> passive_items;
	std::vector<Spell> spells;
};

