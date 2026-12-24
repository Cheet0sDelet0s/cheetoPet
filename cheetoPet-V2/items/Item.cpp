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

void PlacedItem::drawItem(int scale) {
    dev::display.drawBitmap(x, y, *getItemFromID(id).bmp, scale);
}

}