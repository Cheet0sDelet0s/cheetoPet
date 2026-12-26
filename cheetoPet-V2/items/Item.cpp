#include "Item.h"

#include "../Instances.h"

namespace item {

Item getItemFromID(int id) {
    for (size_t i = 0; i < itemCount; i++) {
        if (itemList[i].id == id) {
            return itemList[i];
        }
    }
    return getItemFromID(999);
}

int countShopItems() {
    int found = 0;
    for (Item item : itemList) {
        if (item.forSale) found += 1;
    }
    shopItems = found;
    return found;
}

void PlacedItem::drawItem(int scale) {
    dev::display.drawBitmap(x, y, *getItemFromID(id).bmp, scale);
}

}