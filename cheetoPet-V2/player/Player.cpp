#include "Player.h"

#include "../Instances.h"

#include "../bitmaps/items/furniture/Mousehole.h"

namespace player {

void Player::drawHouse() {
    dev::display.fillRect(0, 0, dev::display.width(), 70, display::BROWN);
    dev::display.drawBitmap(20, 60, MOUSEHOLE, 2);
    dev::display.drawFastHLine(0, 70, dev::display.width(), 0); // the lil line that represents where the floor ends
    dev::display.drawFastHLine(0, 71, dev::display.width(), 0);
    for (item::PlacedItem item : houseItems) {
        item.drawItem(2);
    }
}

}