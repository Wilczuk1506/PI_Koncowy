#pragma once
#include <string>
#include <utility>

#include "GameManager.h"

enum class EnemyType {
	Balanced,
	Tank, //jeżeli żyje reszta przeciwników ma bonus do Resistów z 0.2 brzmi git
	Berserker, //im ma mniej hp tym więcej ma dmg
	Swift //zawsze zaczyna pierwszy
};

class Enemy
{
public:
	std::string name;
	int health;
	int damage;
	float physicalResistance;
	float magicResistance;
	int toHitBonus;
	bool isAlive = true;
	EnemyType enemyType;
	int id;

	Enemy(EnemyType enemyType, std::string name, int health, int damage, float physicalResistance, float magicResistance, int toHitBonus) :
		enemyType(enemyType),
		name(name),
		health(health),
		damage(damage),
		physicalResistance(physicalResistance),
		magicResistance(magicResistance),
		toHitBonus(toHitBonus)
	{
		static int counter = 0;
		this->id = ++counter;
	}

	void ReduceHealth(int damage, bool isCritical) {
		if (!isAlive || damage <= 0)
			return;

		this->health = (std::max)(0, this->health - damage);

		const std::string critMsg = isCritical ? "Critical hit! " : "";

		if (this->enemyType == EnemyType::Berserker) {
			this->damage = static_cast<int>(damage * 1.1f);
		}

		if (health == 0 && isAlive) {
			isAlive = false;
			//będzie musiał zostać dodany listener na to miejsce w Liście enemy w pokoju, który chowa przeciwnika po tym jak został pokonany
			GameManager::Instance().ChangeMessage(critMsg + name + " has been defeated!");

			GameManager::Instance().events.OnEnemyDefeated.Invoke(*this);
			return;
		}

		GameManager::Instance().ChangeMessage(critMsg + name + " has taken " + std::to_string(damage) + " damage!");
	}

	std::string GetTypeAsString() {
		switch (this->enemyType) {
		case EnemyType::Tank:
			return "Tank";
			break;
		case EnemyType::Swift:
			return "Swift";
			break;
		case EnemyType::Berserker:
			return "Berserker";
			break;
		default:
			return "Just a normal dude";
			break;
		}
	}

	std::string Description() {
		return "=========================\nType: " + this->GetTypeAsString() + "\nName: " + this->name + "\nHeakth : " + std::to_string(this->health) + "\nDamage : " + std::to_string(this->damage) + "\nP Res : " + std::to_string(this->physicalResistance) + "\nM Res : " + std::to_string(this->magicResistance) + "\nToHitBonus : " + std::to_string(this->toHitBonus);
	}
};
