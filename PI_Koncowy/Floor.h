#pragma once
#include <algorithm>
#include <vector>
#include <memory>

#include "Room.h"
#include "BossRoom.h"
#include "EnemyRoom.h"
#include "ItemRoom.h"
#include "ConstValues.h"
class Floor {
public:
    inline static int currentFloor = 0;
    std::vector<std::unique_ptr<Room>> floorPlan;
    int currentRoom = 0;

    Floor() {
        GenerateFloorPlan(ConstValues::Floor::Starting::SIZE + currentFloor);
        currentFloor++;
    }

    void GenerateFloorPlan(int roomCount) {
        int itemRoomCount = (std::max)(1, (roomCount - 1) / 5);
        int enemyRoomCount = roomCount - itemRoomCount - 1;

        int gaps = itemRoomCount + 1;

        int baseGap = enemyRoomCount / gaps;
        int remainder = enemyRoomCount % gaps;

        for (int i = 0; i < gaps; i++) {
            int gapSize = baseGap;

            if (i >= gaps - remainder)
                gapSize++;

            // Generowanie zwyklych pokoi
            for (int j = 0; j < gapSize; j++) {
                floorPlan.push_back(
                    std::make_unique<EnemyRoom>()
                );
            }

            // Generowanie pokoi z itemami
            if (i < itemRoomCount) {
                floorPlan.push_back(
                    std::make_unique<ItemRoom>()
                );
            }
        }

        // Boss zawsze na koncu
        floorPlan.push_back(
            std::make_unique<BossRoom>()
        );
    }
};

