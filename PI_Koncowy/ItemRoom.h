#pragma once
#include "Room.h"
#include "GameManager.h"

class ItemRoom : public Room {
	void EnterRoom() override {
		GameManager::Instance().ChangeMessage("Entered ItemRoom");
		//nwm jak to tutaj zrobić, czy wgl funkcja leave jest potrzebna?
		//chyba że leave room bedzie mialo 
	}
	void LeaveRoom() override {
		GameManager::Instance().ChangeMessage("Left ItemRoom");

	}
};

