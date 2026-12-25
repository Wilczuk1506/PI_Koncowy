#pragma once

#include <vector>
#include <functional>
#include <utility>

template<typename... Args>
class Event {
private:
    std::vector<std::function<void(Args...)>> listeners;

public:
    void AddListener(std::function<void(Args...)> listener) {
        listeners.push_back(std::move(listener));
    }

    void Invoke(Args... args) {
        for (auto& listener : listeners) {
            listener(args...);
        }
    }

    void ClearListeners() {
        listeners.clear();
    }
};