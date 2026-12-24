#include <iostream>
#include <windows.h>
#include <ctime>
#include <string>

#include "Player.h"
#include "Enemy.h"
#include "Event.h"
#include "Room.h"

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


int main()
{
	srand(time(NULL));

	//PrepareConsole();
	Player player;
	Room room{3};

	std::cout << room.enemies[0].name << std::endl;
	std::cout << room.enemies[0].health << std::endl;
	std::cout << room.enemies[1].name << std::endl;
	std::cout << room.enemies[1].health << std::endl;
	std::cout << room.enemies[2].name << std::endl;
	std::cout << room.enemies[2].health << std::endl;

	Print(player.inventory[2].name);

	Print(player.armorClass);
	/*
	Teraz będzie pora na zrobienie tur w combacie, czyli, pętla while wszyscy przeciwnicy żyją, wpierw atakuje gracz, potem pętla przez pozostałych przeciwników, w kółko i w kółko, 
	jak wszyscy umrą, zrobić jakiś handle że zakończyć comabat, ale chyba na to za wcześnie
	potem żeby to gracz musiał klikać funkcje napierdalania, z możliwością wyboru komu jebniesz

	*/

	int chosenEnemy;
	while (room.isInCombat) {
		std::cin >> chosenEnemy;

		Print(player.AttackEnemy(room.enemies[chosenEnemy]));

		for (Enemy enemy : room.enemies) {
			if (enemy.isAlive) {
				Print(player.TakeDamageFromEnemy(enemy));
			}
		}
		room.RemoveDeadEnemies();
	}



	return 0;
}

