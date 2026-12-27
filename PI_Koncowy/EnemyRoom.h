#pragma once
#include <string>

#include "GameManager.h"
#include "Room.h"
#include "Enemy.h"
#include "Random.h"
#include "Player.h"
class EnemyRoom : public Room
{
public:
	std::vector<Enemy> enemies; //do przechowywania i wyświetlania przeciwników
	std::vector<int> turnOrder; //odpowiedzialne za turnOrder
	std::vector<std::string> roomRewardPocketItemNames;
	bool isInCombat = true;

	void EnterRoom() override {
		GameManager::Instance().ChangeMessage("Entered EnemyRoom");
	}
	void LeaveRoom() override {
		GameManager::Instance().ChangeMessage("Left EnemyRoom");
	}

	void ApplyEnemyTypes() {
		//ustawianie swifta jako pierwszego w kolejce
		for (int i = 0; i < static_cast<int>(enemies.size()); i++) {
			if (enemies[i].enemyType == EnemyType::Swift) {
				turnOrder.push_back(i);
			}
			//Tankowanie tanków
			if (enemies[i].enemyType == EnemyType::Tank) {
				for (int j = 0; j < static_cast<int>(enemies.size()); j++) {
					if (i != j) {
						enemies[i].physicalResistance += 0.2f;
					}
				}
			}
		}
		for (int i = 0; i < static_cast<int>(enemies.size()); i++) {

			if (enemies[i].enemyType != EnemyType::Swift) {
				turnOrder.push_back(i);
			}
		}		
	}

	EnemyRoom() {
		int roomSize = Random::randomRange(1, 3);
		enemies.reserve(roomSize);

		for (int i = 0; i < roomSize; i++) {
			enemies.push_back(Random::enemy(GameManager::Instance().currentFloor));
			roomRewardPocketItemNames.push_back(Random::pocketItemName());
		}
		ApplyEnemyTypes();
	}

	void GrantRoomRewards(Player& player) {
		for (std::string itemName : roomRewardPocketItemNames) {
			player.AddPocketItemByName(itemName);
		}
	}

	void UpdateCombatState() {
		isInCombat = std::any_of(
			enemies.begin(),
			enemies.end(),
			[](const Enemy& enemy) {
				return enemy.isAlive;
			}
		);
	}
};