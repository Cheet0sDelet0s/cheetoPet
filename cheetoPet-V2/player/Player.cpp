#include "Player.h"

namespace player {

void Player::drawHouse() {
    for (item::PlacedItem item : houseItems) {
        item.drawItem(2);
    }
}

}