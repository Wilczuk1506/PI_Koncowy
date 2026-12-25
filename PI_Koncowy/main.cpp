#include <iostream>
#include <windows.h>
#include <ctime>
#include <string>
#include <thread>

#include "Player.h"
#include "Enemy.h"
#include "Event.h"
#include "Room.h"
#include "GameManager.h"
#include "Floor.h"

void PrepareConsole() {
	HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);

	DWORD mode = 0;
	GetConsoleMode(hOut, &mode);

	mode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
	SetConsoleMode(hOut, mode);

	SetConsoleCP(CP_UTF8);
	SetConsoleOutputCP(CP_UTF8);

	CONSOLE_CURSOR_INFO info = { 1, FALSE };
	SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);

	std::cout << "\x1b[2J";
}

void Print(auto cos) {
	std::cout << cos << std::endl;
}

void ShowMessage() {
	Print(GameManager::Instance().message);
	std::this_thread::sleep_for(std::chrono::milliseconds(500));
	GameManager::Instance().message = "";
}

int main()
{
	srand(time(NULL));


	GameManager::Instance().events.OnMessageChanged.AddListener([] {ShowMessage();});

	//PrepareConsole();
	Player player;

	while (true) {
		Floor CurrentFloor;
		for (const auto& room : CurrentFloor.floorPlan) {
			room->EnterRoom();
		}
		break;
	}






	EnemyRoom room;

	//dzisiaj przygotowałem państwu, a w sumie to jeszcze nie, pomysł: gra będzie w while(true) - duh, w środku będzie nowo tworzenie pięter, a w nich pętle przez pokoje

	int chosenEnemy;
	while (room.isInCombat) {
		std::cin >> chosenEnemy;

		player.AttackEnemy(room.enemies[chosenEnemy - 1]);

		for (Enemy enemy : room.enemies) {
			if (enemy.isAlive) {
				player.TakeDamageFromEnemy(enemy);
			}
		}
		room.RemoveDeadEnemies();
	}
	for (std::string itemName : room.roomRewardPocketItemNames) {
		player.AddPocketItemByName(itemName);
	}





	return 0;
}

