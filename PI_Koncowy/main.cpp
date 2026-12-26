#include <iostream>
#include <windows.h>
#include <string>
#include <thread>

#include "Player.h"
#include "Enemy.h"
#include "Event.h"
#include "Room.h"
#include "GameManager.h"
#include "Floor.h"
#include "Random.h"
#include "EnemyRoom.h"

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

void ShowMessage(std::string message) {
	Print(message);
	std::this_thread::sleep_for(std::chrono::milliseconds(200));
}

void Start() {
	GameManager::Instance().events.OnMessageChanged.AddListener(
		[](const std::string& message) {
			ShowMessage(message);
		}
	);

	GameManager::Instance().events.OnEnemyDefeated.AddListener(
		[](Enemy& enemy) {

		}
	);
}

int main()
{
	//TODO: przedmioty pasywne
	//Playera można jebnać jako singleton

	Start();

	for (int i = 1; i < 20; i++) {
		ShowMessage(Random::enemy(i).Description());
		ShowMessage(Random::enemy(i).Description());
		ShowMessage(Random::enemy(i).Description());
	}
	Player player;

	//PrepareConsole();

	/*while (true) {
		Floor CurrentFloor;
		for (const auto& room : CurrentFloor.floorPlan) {
			room->EnterRoom();

		}

		break;
	}*/

	return 0;
}