#pragma once

#include <string>
#include <utility>

#include "Event.h"

class Enemy;

class Events {
public:
    Event<const std::string&> OnMessageChanged;
    Event<Enemy&> OnEnemyDefeated;
};

class GameManager {
public:
    Events events;
    int currentFloor = 0;

    void ChangeMessage(std::string message) {
        events.OnMessageChanged.Invoke(message);
    }

    static GameManager& Instance() {
        static GameManager instance;
        return instance;
    }

    GameManager(const GameManager&) = delete;
    GameManager& operator=(const GameManager&) = delete;

private:
    GameManager() = default;
};