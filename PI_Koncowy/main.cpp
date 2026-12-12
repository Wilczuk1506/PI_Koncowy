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

	CONSOLE_CURSOR_INFO info = { 1, FALSE };
	SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);

	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
	COORD pos = { 0, 0 };

	GameManager::Instance().player.AddItemToInventory(GameManager::Instance().itemList.GetRandomItem());
	GameManager::Instance().player.AddItemToInventory(GameManager::Instance().itemList.GetRandomItem());
	GameManager::Instance().player.AddItemToInventory(GameManager::Instance().itemList.GetRandomItem());
	GameManager::Instance().player.AddItemToInventory(GameManager::Instance().itemList.GetRandomItem());
	GameManager::Instance().player.AddItemToInventory(GameManager::Instance().itemList.GetRandomItem());

	while (true) {
		SetConsoleCursorPosition(hConsole, pos);

		if (GameManager::Instance().is_fight_active) {
			FightMenuUI.GenerateNewFrame();
		}
		
		inputListener.InputHandler();	
	}
}

