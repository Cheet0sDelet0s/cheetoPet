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
    int scrollOffset_ = 0;
    bool requestedSell_ = false;
    bool wasEditingLastFrame_ = false;

    int placingX_ = dev::display.width() / 2 - 32; // should get the centre of the objects
    int placingY_ = 65;

    int gridSize_ = 16;
    int gridHintTimer = 0;
};

}