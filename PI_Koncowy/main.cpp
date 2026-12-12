#include <iostream>
#include <windows.h>
#include <ctime>

#include "InputListener.h"
#include "FightMenuUI.h"

InputListener inputListener;
FightMenuUI FightMenuUI;


void Start() {
	GameManager::Instance().inputEvents.OnArrowUpPressed.AddListener([] { FightMenuUI.MoveSelectorUp(); });
	GameManager::Instance().inputEvents.OnArrowDownPressed.AddListener([] { FightMenuUI.MoveSeletorDown(); });
	GameManager::Instance().inputEvents.OnEnterPressed.AddListener([] { FightMenuUI.HandleEnter(); });
	GameManager::Instance().inputEvents.OnBackspacePressed.AddListener([] { FightMenuUI.HandleBackspace(); });
}

int main()
{
	Start();

	srand(time(NULL));

	HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);

	DWORD mode = 0;
	GetConsoleMode(hOut, &mode);

	mode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
	SetConsoleMode(hOut, mode);

	SetConsoleCP(CP_UTF8);
	SetConsoleOutputCP(CP_UTF8);

	CONSOLE_CURSOR_INFO info = { 1, FALSE };
	SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);

	GameManager::Instance().player.AddItemToInventory(GameManager::Instance().itemList.GetRandomItem());
	GameManager::Instance().player.AddItemToInventory(GameManager::Instance().itemList.GetRandomItem());
	GameManager::Instance().player.AddItemToInventory(GameManager::Instance().itemList.GetRandomItem());
	GameManager::Instance().player.AddItemToInventory(GameManager::Instance().itemList.GetRandomItem());
	GameManager::Instance().player.AddItemToInventory(GameManager::Instance().itemList.GetRandomItem());

	std::cout << "\x1b[2J"; // wyczyść ekran raz na starcie

	while (true) {

		if (GameManager::Instance().is_fight_active) {
			FightMenuUI.GenerateNewFrame();
		}
		
		inputListener.InputHandler();	
	}
}

