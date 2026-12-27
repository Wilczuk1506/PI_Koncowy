#pragma once
#include <string>

#include "GameManager.h"
#include "Room.h"
#include "Enemy.h"
#include "Random.h"
#include "Player.h"
#include "ConstValues.h"
class EnemyRoom : public Room
{
public:
	std::vector<Enemy> enemies; //do przechowywania i wyświetlania przeciwników
	std::vector<int> turnOrder; //odpowiedzialne za turnOrder, niec no kurwa stary, komentarz stulecia
	std::vector<std::string> roomRewardPocketItemNames;
	bool isInCombat = true;

	void EnterRoom() override {
		GameManager::Instance().events.OnEnemyDefeated.AddListener([](Enemy& enemy) {});
		GameManager::Instance().ChangeMessage("Entered EnemyRoom");
		GameManager::Instance().ChangeMessage("Enemy amount: " + std::to_string(enemies.size()));

		std::string res = "Turn order:";
		for (int& i : turnOrder) {
			res += " " + enemies[i].name + " " + std::to_string(i);
		}
		GameManager::Instance().ChangeMessage(res);
		for (Enemy& e : enemies) {
			GameManager::Instance().ChangeMessage(e.Description());

		}

	}
	void LeaveRoom() override {
		GameManager::Instance().events.OnEnemyDefeated.ClearListeners();
		GameManager::Instance().ChangeMessage("Left EnemyRoom");
	}

	void RemoveTankBuffs(Enemy& enemy) {
		if (enemy.enemyType != EnemyType::Tank) {
			return;
		}

		for (Enemy& e : enemies) {
			e.physicalResistance -= ConstValues::Enemy::Tank::BONUS_PR;
		}
	}

	void ApplyEnemyTypes() {
		//ustawianie swifta jako pierwszego w kolejce
		for (int i = 0; i < enemies.size(); i++) {
			Enemy& enemy = enemies[i];
			if (enemy.enemyType == EnemyType::Swift){
				turnOrder.push_back(i);
			}

			if (enemy.enemyType == EnemyType::Tank) {
				for (Enemy& other : enemies) {
					if (enemy.id != other.id) {
						other.physicalResistance = (std::min)(0.9f, other.physicalResistance + 0.2f);
					}
				}
			}
		}
		for (int i = 0; i < enemies.size(); i++) {
			Enemy& enemy = enemies[i];
			if (enemy.enemyType != EnemyType::Swift) {
				turnOrder.push_back(i);
			}
		}
		for (Enemy& tankEnemy : enemies) {
			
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