#pragma once
#include <string>
#include <iostream>
#include "GameManager.h"
class MenuUI
{
private:
	const std::string HOME = "\x1b[H";
	const std::string CLEAR_LINE = "\x1b[K";
	const std::string VERTICAL_LINE = "│";

	int current_selector_position = 0;
	int current_menu_size = 3;

	int menu_selector_position = -1;

	int inventory_offset = 0; // to bedzie odpowiadalo za zawijanie sie inventory

	int selectorSize = 1; // odpowiada za rozmiar renederowanego UI

	std::string menu_frame = "";
public:
	void GenerateNewFrame() {
		menu_frame.clear();

		
		menu_frame += HOME;

		menu_frame += CLEAR_LINE;
		menu_frame += GenerateTopBorder();


		for (int i = 0; i < 5; i++) {
			menu_frame += VERTICAL_LINE;
			menu_frame += (current_selector_position == i && selectorSize == 1) || menu_selector_position == i ? " ► " : "    ";

			switch (i) {
			case 0:
				menu_frame += "Attack";
				break;
			case 1:
				menu_frame += "Inventory";
				break;
			case 2:
				menu_frame += "Check";
				break;
			default:
				menu_frame += "\t";
				break;
			}
			menu_frame += " \t" + VERTICAL_LINE;

			if (selectorSize == 2) {
				menu_frame += VERTICAL_LINE;
				menu_frame += current_selector_position == i && selectorSize == 2 ? " ► " : "    ";

				if (i < GameManager::Instance().player.inventory.size()) {
					std::string itemName = GameManager::Instance().player.inventory[i].name;
					
					//Tu sie dzieje magia zeby ladnie wygladalo RAAAAAAAAAAAAAAAAH

					menu_frame += itemName ;
					menu_frame += current_selector_position == i && selectorSize == 2 ? " " : "";
					int amountOftabs = 5 - (itemName.length() + 6) / 8;
					menu_frame.append(amountOftabs, '\t');
					menu_frame += VERTICAL_LINE;
				}

			}

			menu_frame += CLEAR_LINE;
			menu_frame += '\n';
		}

		menu_frame += CLEAR_LINE;
		menu_frame += GenerateBottomBorder();

		std::cout << menu_frame << std::flush;
	}

	std::string GenerateTopBorder() {
		std::string topBorder = "╭───────────────╮";
		if (selectorSize == 2) {
			topBorder += "╭──────────────────────────────────────╮";
		}

		return topBorder + '\n';
	}

	std::string GenerateBottomBorder() {
		std::string topBorder = "╰───────────────╯";
		if (selectorSize == 2) {
			topBorder += "╰──────────────────────────────────────╯";
		}

		return topBorder + '\n';
	}

	void HandleEnter() {
		switch (selectorSize) {
		case 1:
			if (current_selector_position == 1) {
				current_selector_position = 0;
				current_menu_size = GameManager::Instance().player.inventory.size() > 5 ? 5 : GameManager::Instance().player.inventory.size();
				menu_selector_position = 1;
			}
			break;
		default:
			break;
		}
		selectorSize += 1;
	}

	void HandleBackspace() {
		switch (selectorSize) {
		case 2:
			current_selector_position = 1;
			current_menu_size = 3;
			menu_selector_position = -1;
			break;
		default:
			break;
		}

		selectorSize -= 1;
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

