#pragma once

#include "../drivers/display/Display.h"

// bitmaps
#include "../bitmaps/items/furniture/Couch.h"
#include "../bitmaps/items/furniture/Mousehole.h"
#include "../bitmaps/misc/debug/MissingTexture.h"
#include "../bitmaps/items/food/Cheese.h"
#include "../bitmaps/items/furniture/Cabinet.h"
#include "../bitmaps/items/furniture/Bed.h"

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
    {0, "Couch", &COUCH, 20.00, false, true},
    {1, "Cabinet", &CABINET, 15.00, false, true},
    {2, "Bed", &BED, 30.00, false, true},
    {3, "Cheese", &CHEESE, 1.99, true, true},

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