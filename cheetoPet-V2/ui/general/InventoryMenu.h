#pragma once

#include "../../Instances.h"
#include "../../items/Item.h"

namespace ui {

class InventoryMenu {
public:
    void update(input::Button b, bool wasBPressed);
    void draw(int navbarHeight);
private:
    int selectedItem_ = 0;
    bool requestedSell_ = false;
    bool wasEditingLastFrame_ = false;

    int placingX_ = 0;
    int placingY_ = 65;

    int gridSize_ = 16;
};

}