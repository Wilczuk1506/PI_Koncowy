#pragma once
#include <string>
#include <iostream>
#include "GameManager.h"
class FightMenuUI
{
private:
	const std::string HOME = "\x1b[H";
	const std::string CLEAR_LINE = "\x1b[K";

	int current_selector_position = 0;
	int current_menu_size = 3;

	int inventory_offset = 0; // to bedzie odpowiadalo za zawijanie sie inventory

	enum SelectorState {
		Main,
		Inventory, 
		Item,
		Attack,
		Check,
		Map
	};

	SelectorState selectorState = Main;

	std::string menu_frame = "";
public:
	void GenerateNewFrame() {
		menu_frame.clear();

		menu_frame += HOME;

		for (int i = 0; i < 5; i++) {

			menu_frame += current_selector_position == i && selectorState == Main ? " ► " : "    ";

			switch (i) {
			case 0:
				menu_frame += "Attack \t|";
				break;
			case 1:
				menu_frame += "Inventory \t|";
				break;
			case 2:
				menu_frame += "Check \t|";
				break;
			default:
				menu_frame += "\t\t|";
				break;
			}

			if (selectorState == Inventory || selectorState == Item) {
				menu_frame += current_selector_position == i && selectorState == Inventory ? " ► " : "    ";

				if (i < GameManager::Instance().player.inventory.size()) {
					std::string itemName = GameManager::Instance().player.inventory[i].name;
					
					//Tu sie dzieje magia zeby ladnie wygladalo RAAAAAAAAAAAAAAAAH

					menu_frame += itemName ;
					menu_frame += current_selector_position == i && selectorState == Inventory ? " " : "";
					int amountOftabs = 4 - (itemName.length() + 5) / 8;
					menu_frame.append(amountOftabs, '\t');
					menu_frame += "|";
				}

			}

			menu_frame += CLEAR_LINE;
			menu_frame += '\n';
		}

		std::cout << menu_frame << std::flush;
	}

	void HandleEnter() {
		switch (selectorState) {
		case Main:
			if (current_selector_position == 1) {
				current_selector_position = 0;
				current_menu_size = GameManager::Instance().player.inventory.size() > 5 ? 5 : GameManager::Instance().player.inventory.size();
				selectorState = Inventory;
			}
			break;
		default:
			break;
		}
	}

	void HandleBackspace() {
		switch (selectorState) {
		case Inventory:
			current_selector_position = 0;
			current_menu_size = 3;
			selectorState = Main;

			break;
		default:
			break;
		}
	}

	void MoveSelectorUp() {
		current_selector_position -= 1;
		if (current_selector_position < 0) {
			current_selector_position = current_menu_size - 1;
		}
	}

	void MoveSeletorDown() {
		current_selector_position += 1;
		if (current_selector_position >= current_menu_size) {
			current_selector_position = 0;
		}
	}
};

