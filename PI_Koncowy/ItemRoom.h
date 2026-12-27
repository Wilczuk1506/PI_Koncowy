#pragma once
#include "Room.h"
#include "GameManager.h"
#include "PassiveItem.h"
#include "Random.h"

class ItemRoom : public Room {
	PassiveItem itemReward = Random::passiveItem(GameManager::Instance().currentFloor);
	PassiveItem itemReward2= Random::passiveItem(GameManager::Instance().currentFloor);

	void EnterRoom() override {
		GameManager::Instance().ChangeMessage("Entered ItemRoom");
		//wybieranie itemu sposrod dwoch, potem sie zrobi ze spell i wgl balans bla bla bla
		// actually to zrobię jak będzie UI

		//nwm jak to tutaj zrobić, czy wgl funkcja leave jest potrzebna? <- haha jest!
		//chyba że leave room bedzie mialo 
		//no i kurwa typek nie dokończył, się nie dowiemy
		//ja tez dalej nie wiem
	}
	void LeaveRoom() override {
		GameManager::Instance().ChangeMessage("Left ItemRoom");

	}
};

