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

	int windowSize = 1; // odpowiada za rozmiar renederowanego UI

	std::string menu_frame = "";
public:
	void GenerateNewFrame() {
		menu_frame.clear();

		menu_frame += HOME;

		menu_frame += CLEAR_LINE;
		menu_frame += GenerateTopBorder();

		for (int i = 0; i < 5; i++) {
			menu_frame += VERTICAL_LINE;
			menu_frame += (current_selector_position == i && windowSize == 1) || menu_selector_position == i ? " ► " : "    ";

			switch (i) {
			case 0:
				menu_frame += "Attack";
				break;
			case 1:
				menu_frame += "Item";
				break;
			case 2:
				menu_frame += "Check"; // what would this guys even do
				break;
			default:
				menu_frame += "\t";
				break;
			}
			menu_frame += " \t" + VERTICAL_LINE;

			menu_frame += CLEAR_LINE;


			menu_frame += '\n';
		}

		menu_frame += CLEAR_LINE;
		menu_frame += GenerateBottomBorder();

		std::cout << menu_frame << std::flush;
	}


	std::string GenerateTopBorder() {
		std::string topBorder = "╭───────────────╮";
		if (windowSize >= 2) {
			topBorder += "╭──────────────────────────────────────╮";
		}

		return topBorder + '\n';
	}

	std::string GenerateBottomBorder() {
		std::string topBorder = "╰───────────────╯";
		if (windowSize >= 2) {
			topBorder += "╰──────────────────────────────────────╯";
		}

		return topBorder + '\n';
	}

	void HandleEnter() {
		switch (windowSize) {
		case 1:
			if (current_selector_position == 0) { //Sprawdza czy klikniety Enter na Attacku
				current_selector_position = 0;
				
			}
			break;
		default:
			break;
		}
		windowSize += 1;
	}

	void HandleBackspace() {
		switch (windowSize) {
		case 2:
			current_selector_position = 1;
			current_menu_size = 3;
			menu_selector_position = -1;
			break;
		default:
			break;
		}

		windowSize -= 1;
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

