#pragma once
#include <vector>

class Room {
public:
	virtual void EnterRoom() = 0;
	virtual void LeaveRoom() = 0;
};

