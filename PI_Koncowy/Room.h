#pragma once
#include <vector>

class Room {
public:
	virtual ~Room() = default;

	virtual void EnterRoom() = 0;
	virtual void LeaveRoom() = 0;
};

