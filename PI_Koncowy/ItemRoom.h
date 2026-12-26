#pragma once
#include "Room.h"
#include "GameManager.h"
#include "PassiveItem.h"
#include "Random.h"

class ItemRoom : public Room {
	PassiveItem itemReward = Random::passiveItem(GameManager::Instance().currentFloor);

	void EnterRoom() override {
		GameManager::Instance().ChangeMessage("Entered ItemRoom");
		//nwm jak to tutaj zrobić, czy wgl funkcja leave jest potrzebna?
		//chyba że leave room bedzie mialo 
		//no i kurwa typek nie dokończył, się nie dowiemy
	}
	void LeaveRoom() override {
		GameManager::Instance().ChangeMessage("Left ItemRoom");

	}
};

