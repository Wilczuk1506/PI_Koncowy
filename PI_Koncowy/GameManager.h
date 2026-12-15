#pragma once
class GameManager
{
public:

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