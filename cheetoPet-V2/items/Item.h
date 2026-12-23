#pragma once

#include "../drivers/display/Display.h"

namespace item {

struct Item {
    int id;
    const display::Bitmap* bmp;
    float price;
    bool edible;
};

class PlacedItem {
public:
    Item item;
    int x, y;

    void drawItem(int scale);

};

}