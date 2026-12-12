#pragma once
#include <string>

class Item {
public:
    std::string name;
    std::string item_description;
    std::string effect_description;

    Item(std::string name,
        std::string i_desc,
        std::string e_desc);
};