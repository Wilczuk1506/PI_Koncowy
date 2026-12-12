#pragma once
#include <vector>
#include <string>
#include "Item.h"

class ItemList {
private:
    std::vector<Item> allItems;

public:
    ItemList();

    Item GetRandomItem();
    Item GetItemByName(std::string name);
};