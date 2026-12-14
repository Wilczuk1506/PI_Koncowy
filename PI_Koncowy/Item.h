#pragma once
#include <string>

class Item {
public:
    std::string name;
    std::string item_description;
    std::string effect_description;

    Item(std::string name,
        std::string i_desc,
        std::string e_desc)
    {
        this->name = name;
        this->item_description = i_desc;
        this->effect_description = e_desc;
    }
};