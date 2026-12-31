#pragma once

#include "../drivers/display/Display.h"

// bitmaps
#include "../bitmaps/items/furniture/Couch.h"
#include "../bitmaps/items/furniture/Mousehole.h"
#include "../bitmaps/misc/debug/MissingTexture.h"
#include "../bitmaps/items/food/Cheese.h"
#include "../bitmaps/items/food/Banana.h"
#include "../bitmaps/items/furniture/Cabinet.h"
#include "../bitmaps/items/furniture/Bed.h"
#include "../bitmaps/items/furniture/Chair.h"
#include "../bitmaps/items/furniture/CoffeeTable.h"

#include <string>

namespace item {

enum ItemCategory { // categories define which shops items get put in.
    FURNITURE,
    NATURALFOOD, // food that gets put in street markets + regular shops (fruit + vegetable)
    MANUFACFOOD, // food in regular shops (processed/manufactured)
    FOOD, // keyword for shops to know to display both natural and manufac food
    DEBUG
};

struct Item {
    int id;
    std::string name;
    const display::Bitmap* bmp;
    float price;
    bool edible;
    bool forSale;
    ItemCategory category;
};

inline Item itemList[] = {
    {0, "Couch", &COUCH, 20.00, false, true, FURNITURE},
    {1, "Cabinet", &CABINET, 15.00, false, true, FURNITURE},
    {2, "Bed", &BED, 30.00, false, true, FURNITURE},
    {3, "Cheese", &CHEESE, 2.99, true, true, MANUFACFOOD},
    {4, "Banana", &BANANA, 1.99, true, true, NATURALFOOD},
    {5, "Chair", &CHAIR, 12.99, false, true, FURNITURE},
    {6, "Coffee Table", &COFFEE_TABLE, 8.99, false, true, FURNITURE},

    {999, "MISSING", &MISSING_TEXTURE, 0.10, false, false, DEBUG},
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