#pragma once

#include "../drivers/display/Display.h"

// bitmaps
#include "../bitmaps/items/furniture/Couch.h"
#include "../bitmaps/misc/debug/MissingTexture.h"

#include <string>

namespace item {

struct Item {
    int id;
    std::string name;
    const display::Bitmap* bmp;
    float price;
    bool edible;
};

inline Item itemList[] = {
    {0, "couch", &COUCH, 10.00, false},

    {999, "MISSING", &MISSING_TEXTURE, 0.10, false},
};

inline size_t itemCount = sizeof itemList / sizeof itemList[0];

Item getItemFromID(int id);

class PlacedItem {
public:
    int id, x, y;

    void drawItem(int scale);
};

}