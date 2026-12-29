#pragma once

#include "../../Instances.h"
#include "../../items/Item.h"

namespace ui {

class ShopMenu {
public:
    ShopMenu() {
        item::countShopItems();
    }
    void update(input::Button b, bool wasBPressed, item::ItemCategory shopCategory);
    void draw(int navbarHeight, item::ItemCategory shopCategory);


private:
    item::ItemCategory previousShopType = item::DEBUG;
    int baseMenu_ = 0;
    int shopCategoryItems = 0; // how many items of the current shops' category are available
    int selectedItem_ = 0;
    int scrollOffset_ = 0;
    int actualIndex_ = 0;
    bool requestedBuy_ = false;
    bool canBuyLastFrame = false;

    void findActualIndex();
};

}