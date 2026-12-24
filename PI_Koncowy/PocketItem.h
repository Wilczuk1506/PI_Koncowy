#pragma once
#include <string>

class PocketItem {
public:
    std::string name;
    std::string description;
    int quantity;

    PocketItem(std::string name, std::string description) :
        name(name),
        description(description),
        quantity(0)
    {
    }

    void UseItem() {

    }
};