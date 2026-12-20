#pragma once
#include <vector>
#include "Item.h"
#include "Spell.h"
#include "Enemy.h"
#include "DamageType.h"
class Player
{
public:
	int maximum_health_points;
	int current_health_points;
	int damage_points;
	int armor_class;
	int crit_chance = 25;
	int mana_points;
	std::vector<Item> pick_up_items;
	std::vector<Item> passive_items;
	std::vector<Spell> spells;
	int number_of_actions_per_round = 1;

	std::string TriggerDeath(std::string enemy_name) {
		return "You died to " + enemy_name + " ggs";
	}

	std::string DamageEnemy(Enemy& enemy, DamageType damageType) {
		int damage;
		std::string result;

		switch (damageType) {
		case DamageType::Physical:
			int crit_chance = rand() % 100 + 1;
			if (crit_chance >= this->crit_chance) {
				damage = 2 * damage_points * int(1 - enemy.physical_reduction);
				result = "Critical hit! You hit " + enemy.name + " for " + std::to_string(damage) + " damage!";
			}
			else {
				damage = damage_points * int(1 - enemy.physical_reduction);
				result = "You hit " + enemy.name + " for " + std::to_string(damage) + " damage!";
			}
			break;
		case DamageType::Magic:
			break;
		}

		enemy.health_points -= damage;

		if (enemy.health_points <= 0) {
			return result + '\n' + enemy.TriggerDeath();
		}

		return result;

	}

	std::string TakeDamage(Enemy& enemy) {
		int enemy_to_hit = rand() % 20 + 1 + enemy.to_hit_bonus;
		int damage;
		std::string result;

		if (enemy_to_hit >= this->armor_class) {
			if (enemy_to_hit == 20) {
				damage = 2 * enemy.damage_points;
				result = enemy.name + " landed critical hit, dealing " + std::to_string(damage) + " damage!";
			}
			else {
				damage = enemy.damage_points;
				result = enemy.name + " attacked you, dealing " + std::to_string(damage) + " damage!";
			}
		}
		else {
			result = enemy.name + " missed!";
		}

		this->current_health_points -= damage;
		if (this->current_health_points <= 0) {
			return result + '\n' + TriggerDeath(enemy.name);
		}

		return result;
	}
};

