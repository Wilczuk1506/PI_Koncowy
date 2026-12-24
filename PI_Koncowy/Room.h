#pragma once
#include <vector>

#include "Enemy.h"
#include "Random.h"
class Room
{
public:
	std::vector<Enemy> enemies;
	std::vector<std::string> roomRewardPocketItemNames;
    bool isInCombat = true;

	//będzie trzeba dodać jeszcze jakiś balans ale póki co to jebać
    //Doda się template'y pokoi gdzie parametrem tworzenia pokoju będzie difficulty wywodzące się z piętra, i potem tam będą losowani przeciwnicy, w tym bossy,
    //co 3 piętra difficulty w górę, bossowie nie powinni sie powtarzać, ale kto mnie powstrzyma
    Room(int roomSize) {
        for (int i = 0; i < roomSize; i++) {
            enemies.push_back(Random::enemy());
            roomRewardPocketItemNames.push_back(Random::pocketItemName());
        }
    }
};

