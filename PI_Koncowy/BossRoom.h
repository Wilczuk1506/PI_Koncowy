#pragma once
#include "Room.h"
#include "GameManager.h"

class BossRoom : public Room {
	void EnterRoom() override {
		GameManager::Instance().ChangeMessage("Entered BossRoom");
		//zajeb bossfight
	}
	void LeaveRoom() override {
		GameManager::Instance().ChangeMessage("Left BossRoom");
		GameManager::Instance().currentFloor++;
		//nowe piętro, ale to wsm samo się generuje
		//boss fight rewards
	}
};

