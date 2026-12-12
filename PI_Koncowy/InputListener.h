#pragma once
#include <conio.h>
#include "Event.h"
#include "GameManager.h"
class InputListener
{
public:
	void ArrowUpPressed() {
		GameManager::Instance().inputEvents.OnArrowUpPressed.Invoke();
	}
	void ArrowDownPressed() {
		GameManager::Instance().inputEvents.OnArrowDownPressed.Invoke();
	}
	void EnterPressed() {
		GameManager::Instance().inputEvents.OnEnterPressed.Invoke();
	}
	void BackspacePressed() {
		GameManager::Instance().inputEvents.OnBackspacePressed.Invoke();
	}
	void InputHandler() {
		int input = _getch();

		switch (input) {
		case 'z':
		case 'Z':
		case 13:
			EnterPressed();
			break;

		case 'x':
		case 'X':
		case 8:
			BackspacePressed();
			break;

		case 224:
			input = _getch();

			switch (input) {
			case 72:
				ArrowUpPressed();
				break;

			case 80:
				ArrowDownPressed();
				break;

			case 75:
				BackspacePressed();
				break;

			case 77:
				EnterPressed();
				break;
			}

			break;
		}
	}
};

