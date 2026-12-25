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

void ShowMessage() {
	Print(GameManager::Instance().message);
	std::this_thread::sleep_for(std::chrono::seconds(1));
	GameManager::Instance().message = "";
}

int main()
{
	srand(static_cast<int>(time(NULL)));

	Player player;

	GameManager::Instance().events.OnMessageChanged.AddListener([] {ShowMessage();});

	//PrepareConsole();

	EnemyRoom room;
	
	player.useItem("Health Potion");

	while (true) {
		Floor CurrentFloor;
		for (const auto& room : CurrentFloor.floorPlan) {
			room->EnterRoom();

		}

		break;
	}

	return 0;
}