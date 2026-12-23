#include "Item.h"

#include "../PlatformInstances.h"

namespace item {

void PlacedItem::drawItem(int scale) {
    dev::display.drawBitmap(x, y, *item.bmp, scale);
}

}