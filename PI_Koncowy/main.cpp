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
	Print(GameManager::Instance().bonusMessage + GameManager::Instance().message); 
	std::this_thread::sleep_for(std::chrono::milliseconds(500));
	GameManager::Instance().bonusMessage = "";
	GameManager::Instance().message = "";
}

int main()
{
	srand(time(NULL));


	GameManager::Instance().events.OnMessageChanged.AddListener([] {ShowMessage();});

	//PrepareConsole();
	Player player;
	Room room{2};

	/*
	Teraz będzie pora na zrobienie tur w combacie, czyli, pętla while wszyscy przeciwnicy żyją, wpierw atakuje gracz, potem pętla przez pozostałych przeciwników, w kółko i w kółko, 
	jak wszyscy umrą, zrobić jakiś handle że zakończyć comabat, ale chyba na to za wcześnie
	potem żeby to gracz musiał klikać funkcje napierdalania, z możliwością wyboru komu jebniesz

	*/

	//teraz zrobimy wyświetlanie info o przeciniwku jako sidequest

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

