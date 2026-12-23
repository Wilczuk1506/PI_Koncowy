#include <iostream>
#include <windows.h>
#include <ctime>
#include <string>

#include "Player.h"
#include "Enemy.h"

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


int main()
{
	//PrepareConsole();
	srand(time(NULL));
	Player player;
	Enemy enemy{"kanapka", 50, 5, 0.0f, 1};

	//dodać powtarzalną walkę aż do śmierci :D
	int i = 1;
	while (player.health > 0 && enemy.health > 0) {
		std::cout << "tura " + std::to_string(i) << std::endl;
		std::cout << enemy.health << std::endl;
		std::cout << player.AttackEnemy(enemy) << std::endl;
		std::cout << enemy.health << std::endl;
		std::cout << player.health << std::endl;
		std::cout << player.TakeDamageFromEnemy(enemy) << std::endl;
		std::cout << player.health << std::endl;
		i++;
	}




	return 0;
}

