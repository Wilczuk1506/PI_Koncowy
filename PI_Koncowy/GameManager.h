#pragma once
#include "Event.h"
#include "Player.h"
#include "ItemList.h"
#include <vector>

class InputEvents {
public:
    Event OnArrowDownPressed;
    Event OnArrowUpPressed;
    Event OnEnterPressed;
    Event OnBackspacePressed;
};

class GameManager
{
public:
    bool is_fight_active = true;

    Player player;
    ItemList itemList;
    InputEvents inputEvents;

    static GameManager& Instance()
    {
        static GameManager instance;
        return instance;
    }

    GameManager(const GameManager&) = delete;
    GameManager& operator=(const GameManager&) = delete;

private:
    GameManager() {}
};