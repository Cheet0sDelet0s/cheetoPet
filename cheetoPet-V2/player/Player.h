#pragma once

#include <string>
#include <vector>

#include "../items/Item.h"

namespace player {

class Player {
public:
    float money = 20;
    
    std::vector<int> inventory = {0, 0, 0, 0};
    std::vector<item::PlacedItem> houseItems = {{0, 40, 150}};

    void drawHouse();
};

}