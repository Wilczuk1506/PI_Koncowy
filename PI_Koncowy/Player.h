#pragma once
#include <string>
#include <vector>
#include <algorithm>
#include <cmath>

#include "Enemy.h"
#include "PocketItem.h"
#include "ConstValues.h"
#include "Random.h"
#include "GameManager.h"


class Player
{
public:
	int health;
	int damage;
	int critRate;
	int armorClass;
	PocketItem inventory[3];
	int bonusAC = 0;

	Player() :
		health(ConstValues::Player::Starting::HEALTH),
		damage(ConstValues::Player::Starting::DAMAGE),
		critRate(ConstValues::Player::Starting::CRIT_RATE),
		armorClass(ConstValues::Player::Starting::ARMOR_CLASS),
		inventory{
			PocketItem{ ConstValues::PocketItems::Bomb::NAME, "Deals " + std::to_string(ConstValues::PocketItems::Bomb::DAMAGE) + " DMG to a selected enemy." },
			PocketItem{ ConstValues::PocketItems::Shield::NAME, "Increases armor class by " + std::to_string(ConstValues::PocketItems::Shield::ARMOR_CLASS_BONUS) + "." },
			PocketItem{ ConstValues::PocketItems::HealthPotion::NAME, "Heals the player for " + std::to_string(ConstValues::PocketItems::HealthPotion::HEAL_AMOUNT) + " HP." }
		}
	{
	}

	void AttackEnemy(Enemy& enemy) {
		int damageDeviationBonus = static_cast<int>(std::pow(damage, 0.25f));

		int trueDamage = static_cast<int>((damage + Random::randomRange(-damageDeviationBonus, damageDeviationBonus)) * (1 - enemy.physicalReduction));

		bool isCritical = Random::randomRange(1, 100) <= critRate;
		if (isCritical) {
			trueDamage *= 2;
		}

		enemy.ReduceHealth(trueDamage, isCritical);
	}

	void TakeDamageFromEnemy(Enemy& enemy) {
		bool isHit = Random::randomRange(1, 100) + enemy.toHitBonus >= armorClass + bonusAC;

		if (isHit) {
			int damageDeviationBonus = static_cast<int>(std::pow(enemy.damage, 0.25f));

			int trueDamage = enemy.damage - Random::randomRange(-damageDeviationBonus, damageDeviationBonus);

			this->health -= trueDamage;
			GameManager::Instance().ChangeMessage(enemy.name + " hits you for " + std::to_string(trueDamage) + " damage!");
			return;
		}

		GameManager::Instance().ChangeMessage(enemy.name + " missed!");
	}

	void Heal(int amount) {
		this->health += amount;
		GameManager::Instance().ChangeMessage("Restored " + std::to_string(amount) + " HP!");
	}

	void SetBonusAC(int amount) {
		this->bonusAC = ConstValues::PocketItems::Shield::ARMOR_CLASS_BONUS;
		GameManager::Instance().ChangeMessage("Temporarly gained " + std::to_string(amount) + " bonus AC!");
	}

	void ResetBonusAC() {
		this->bonusAC = 0;
	}

	void AddPocketItemByName(std::string item) {
		for (PocketItem pItem : inventory) {
			if (pItem.name == item) {
				pItem.quantity++;
				GameManager::Instance().ChangeMessage(item + " was added to inventory!");
				break;
			}
		}
	}

	void useItem(std::string itemName, Enemy* targetEnemy = nullptr ) {
		if (itemName == ConstValues::PocketItems::HealthPotion::NAME) {
			GameManager::Instance().ChangeMessage("Used " + itemName + "!");
			this->Heal(ConstValues::PocketItems::HealthPotion::HEAL_AMOUNT);
			this->inventory[2].quantity -= 1;
			return;
		}
		if (itemName == ConstValues::PocketItems::Shield::NAME) {
			GameManager::Instance().ChangeMessage("Used " + itemName + "!");
			this->inventory[1].quantity -= 1;

			return;
		}
		if (itemName == ConstValues::PocketItems::Bomb::NAME) {
			GameManager::Instance().ChangeMessage("Used " + itemName + " on " + targetEnemy->name + "!");
			targetEnemy->ReduceHealth(ConstValues::PocketItems::Bomb::DAMAGE, false);
			this->inventory[0].quantity -= 1;

			return;
		}
	}
};

