#pragma once
#include <string>
class ConstValues
{
public:
	struct Enemy {
		struct Tank {
			inline static const float BONUS_PR = 0.2f;
		};
	};
	struct Passive {
		struct BaseStats {
			inline static const int MAX_HP = 10;
			inline static const int DAMAGE = 3;
			inline static const int CRIT_RATE = 2;
			inline static const int ARMOR_CLASS = 5;
		};
	};
	struct Floor {
		struct Starting {
			inline static const int SIZE = 5;
		};
	};
	struct Player {
		struct Starting {
			inline static const int MAX_HEALTH = 100;
			inline static const int DAMAGE = 40;
			inline static const int CRIT_RATE = 10; //podawany w procentach nie po przecinku
			inline static const int ARMOR_CLASS = 5;
		};
		struct Max {
			inline static const int CRIT_RATE = 100;
			inline static const int ARMOR_CLASS = 100;
		};
	};
	struct PocketItems {
		struct Bomb {
			inline static const std::string NAME = "Bomb";
			inline static const int DAMAGE = 30;
		};
		struct Shield {//AC ma wartości od 0 do 100
			inline static const std::string NAME = "Shield";
			inline static const int ARMOR_CLASS_BONUS = 60;
		};
		struct HealthPotion {
			inline static const std::string NAME = "Health Potion";
			inline static const int HEAL_AMOUNT = 50;
		};
	};
};

