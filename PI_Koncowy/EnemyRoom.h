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
	std::vector<Enemy> enemies;
	std::vector<std::string> roomRewardPocketItemNames;
	bool isInCombat = true;

	void EnterRoom() override {
		GameManager::Instance().ChangeMessage("Entered EnemyRoom");
	}
	void LeaveRoom() override {
		GameManager::Instance().ChangeMessage("Left EnemyRoom");
	}

	EnemyRoom() {
		int roomSize = Random::randomRange(1, 3);
		enemies.reserve(roomSize);

		for (int i = 0; i < roomSize; i++) {
			enemies.push_back(Random::enemy(GameManager::Instance().currentFloor));
			roomRewardPocketItemNames.push_back(Random::pocketItemName());
		}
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