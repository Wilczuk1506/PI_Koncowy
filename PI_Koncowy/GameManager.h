#pragma once
#include <string>

#include "Event.h"
class Events {
public:
    Event OnMessageChanged;
};

class GameManager
{
public:
    Events events;
    std::string message = "";

    void ChangeMessage(std::string newMessage) {
        this->message = newMessage;
        events.OnMessageChanged.Invoke();
    }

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
