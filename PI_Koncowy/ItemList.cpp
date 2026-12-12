#include "ItemList.h"

#include <fstream>
#include <nlohmann/json.hpp>

ItemList::ItemList()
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

Item ItemList::GetRandomItem()
{
    int randomIndex = rand() % allItems.size();

    Item randomItem = allItems[randomIndex];

    allItems.erase(allItems.begin() + randomIndex);

    return randomItem;
}

Item ItemList::GetItemByName(std::string name)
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