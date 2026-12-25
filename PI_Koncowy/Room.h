#pragma once
#include <vector>

#include "Enemy.h"
#include "Event.h"
#include "Random.h"

class Room {
public:
	virtual void EnterRoom() = 0;
};

class ItemRoom : public Room {
	void EnterRoom() override {
		GameManager::Instance().ChangeMessage("ItemRoom");
	}
};

class BossRoom : public Room {
	void EnterRoom() override {
		GameManager::Instance().ChangeMessage("BossRoom");
	}
};

class EnemyRoom : public Room
{
public:
	std::vector<Enemy> enemies;
	std::vector<std::string> roomRewardPocketItemNames;
	bool isInCombat = true;

	void EnterRoom() override {
		GameManager::Instance().ChangeMessage("EnemyRoom");
	}

	//Invoke wykonuje sie przy smierci enemy, 

	//będzie trzeba dodać jeszcze jakiś balans ale póki co to jebać
	//Doda się template'y pokoi gdzie parametrem tworzenia pokoju będzie difficulty wywodzące się z piętra, i potem tam będą losowani przeciwnicy, w tym bossy,
	//co 3 piętra difficulty w górę, bossowie nie powinni sie powtarzać, ale kto mnie powstrzyma
	EnemyRoom() {
		int roomSize = Random::randomRange(1, 3);

		for (int i = 0; i < roomSize; i++) {
			Enemy enemy = Random::enemy();

			enemies.push_back(enemy);
			roomRewardPocketItemNames.push_back(Random::pocketItemName());
		}
	}

	void RemoveDeadEnemies() {
		for (Enemy& _ : enemies) {
			std::erase_if(enemies, [](const Enemy& enemy) {
				return !enemy.isAlive;
				});
		}
		if (enemies.size() == 0) {
			isInCombat = false;
		}
	}

};

