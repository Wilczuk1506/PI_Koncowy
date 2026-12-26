#pragma once
#include <string>

class PassiveItem
{
public:
	//bonusowe stattystyki, a chuj, losowe
	std::string name;
	int maxHP;
	int damage;
	int critRate;
	int armorClass;

	PassiveItem(std::string name, int maxHP, int damage, int critRate, int armorClass) :
		name(name),
		maxHP(maxHP),
		damage(damage),
		critRate(critRate),
		armorClass(armorClass)
	{
	}
};