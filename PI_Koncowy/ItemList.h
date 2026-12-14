#pragma once
#include <vector>
#include <string>
#include "Item.h"
#include <fstream>
#include <nlohmann/json.hpp>

class ItemList {
private:
    std::vector<Item> allItems;

public:
    ItemList()
    {
        std::ifstream file("items.json");

        nlohmann::json data;
        file >> data;

        for (const auto& item : data)
        {
            allItems.emplace_back(
                item["name"],
                item["item_description"],
                item["effect_description"]
            );
        }
    }

    Item GetRandomItem()
    {
        int randomIndex = rand() % allItems.size();

        Item randomItem = allItems[randomIndex];

        allItems.erase(allItems.begin() + randomIndex);

        return randomItem;
    }

    Item GetItemByName(std::string name)
    {
        for (size_t i = 0; i < allItems.size(); i++)
        {
            if (allItems[i].name == name)
            {
                Item item = allItems[i];
                allItems.erase(allItems.begin() + i);
                return item;
            }
        }

        throw std::runtime_error("Item not found");
    }
};