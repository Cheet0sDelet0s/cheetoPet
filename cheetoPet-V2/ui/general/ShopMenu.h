#pragma once

#include "../../Instances.h"
#include "../../items/Item.h"

namespace ui {

class ShopMenu {
public:
    ShopMenu() {
        item::countShopItems();
    }
    void update(input::Button b, bool wasBPressed);
    void draw(int navbarHeight);


private:
    int selectedItem_ = 0;
    int scrollOffset_ = 0;
    int actualIndex_ = 0;
    bool requestedBuy_ = false;
    bool canBuyLastFrame = false;

    void findActualIndex();
};

}