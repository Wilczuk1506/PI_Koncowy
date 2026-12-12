#include <vector>
#include <functional>
#pragma once
class Event
{
private:
    std::vector<std::function<void()>> listeners;
public:
    void AddListener(std::function<void()> listener)
    {
        listeners.push_back(listener);
    }

    void Invoke()
    {
        for (auto& listener : listeners)
        {
            listener();
        }
    }
};