#pragma once

#include "../drivers/display/Display.h"

// bitmaps
#include "../bitmaps/items/furniture/Couch.h"
#include "../bitmaps/items/furniture/Mousehole.h"
#include "../bitmaps/misc/debug/MissingTexture.h"
#include "../bitmaps/items/food/Cheese.h"

#include <string>

namespace item {

struct Item {
    int id;
    std::string name;
    const display::Bitmap* bmp;
    float price;
    bool edible;
    bool forSale;
};

inline Item itemList[] = {
    {0, "couch", &COUCH, 10.00, false, true},
    {1, "cheese", &CHEESE, 1.99, true, true},

    {999, "MISSING", &MISSING_TEXTURE, 0.10, false, false},
};

inline size_t itemCount = sizeof itemList / sizeof itemList[0];
inline int shopItems = 0;

int countShopItems();

Item getItemFromID(int id);

class PlacedItem {
public:
    int id, x, y;
    bool ignoreLayers = false;
    void drawItem(int scale);
};

}