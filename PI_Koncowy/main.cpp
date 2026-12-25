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
	std::this_thread::sleep_for(std::chrono::seconds(1));
}

void Start() {
	srand(static_cast<int>(time(NULL)));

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
	Start();

	Player player;

	//PrepareConsole();

	while (true) {
		Floor CurrentFloor;
		for (const auto& room : CurrentFloor.floorPlan) {
			room->EnterRoom();

		}

		break;
	}

	return 0;
}