#pragma once

#include <string>
#include <vector>
#include <cstdint>

#include "../items/Item.h"

namespace player {

inline uint8_t floorDeformations[12] { // values to jump tile y values by
    28, 32, 26, 30,
    32, 24, 30, 28,
    32, 26, 28, 32
};

class Player {
public:
    float money = 20;
    
    std::vector<int> inventory = {1, 0, 0, 0};
    std::vector<item::PlacedItem> houseItems;

    bool foodPresent = false;
    
    void drawBehindItems();
    void drawInfrontItems();
};

}