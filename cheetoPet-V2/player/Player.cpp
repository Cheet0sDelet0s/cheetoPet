#include "Player.h"

#include "../Instances.h"

#include "../bitmaps/items/furniture/Mousehole.h"

#include "../bitmaps/misc/tiles/Planks32x32.h"

namespace player {

void Player::drawBehindItems() {
    dev::display.fillRect(0, 0, dev::display.width(), 70, display::BROWN);
    dev::display.drawBitmap(20, 60, MOUSEHOLE, 2);
    dev::display.drawFastHLine(0, 70, dev::display.width(), 0); // the lil line that represents where the floor ends
    dev::display.drawFastHLine(0, 71, dev::display.width(), 0);

    // FLOOR TILES
    for (int x = -3; x < dev::display.width(); x += 32) {
        int yJumpCount = 0;
        for (int y = 72; y < dev::display.height(); y += floorDeformations[yJumpCount]) {
            dev::display.drawBitmap(x, y, PLANKS_32X32);
            yJumpCount++;
        }
    }


    for (item::PlacedItem item : houseItems) {
        int x = 0;
        int y = 0;
        pet::pet.getPosition(x, y);
        if (item.y - 2 < y || item::getItemFromID(item.id).edible || item.ignoreLayers) {
            if (item::getItemFromID(item.id).edible) item.drawItem(1);
            else item.drawItem(2);
        }
    }
}

void Player::drawInfrontItems() {
    for (item::PlacedItem item : houseItems) {
        int x = 0;
        int y = 0;
        pet::pet.getPosition(x, y);
        if (item.y - 2 >= y && !item::getItemFromID(item.id).edible && !item.ignoreLayers) {
            item.drawItem(2);
        }
    }
}

}