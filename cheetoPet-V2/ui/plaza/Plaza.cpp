#include "Plaza.h"

#include "../../Instances.h"
#include "../../bitmaps/misc/tiles/Cobble.h"
#include "../../bitmaps/misc/player/PlayerFStill1.h"
#include "../../bitmaps/misc/player/PlayerFStill2.h"
#include "../../bitmaps/misc/player/PlayerFWalk1.h"
#include "../../bitmaps/misc/player/PlayerFWalk2.h"
#include "../../bitmaps/misc/player/PlayerBWalk1.h"
#include "../../bitmaps/misc/player/PlayerBWalk2.h"
#include "../../bitmaps/misc/player/PlayerBStill1.h"
#include "../../bitmaps/misc/player/PlayerBStill2.h"

namespace ui {

namespace {

constexpr int kTileSize = 64;
constexpr int kPlayerScale = 2;
constexpr int kScrollSpeed = 2;

int positiveModulo(int value, int modulus) {
    int result = value % modulus;
    return result < 0 ? result + modulus : result;
}

} // namespace

void Plaza::update(input::Button button, bool wasButtonPressed) {
    if (wasButtonPressed
        && (button == input::Button::A || button == input::Button::B)) {
        enterNearestBuilding(button);
    }

    const bool walkingUp = dev::buttons.isPressed(input::Button::Up);
    const bool walkingDown = dev::buttons.isPressed(input::Button::Down);
    walkFrame_++;
    if (walkingUp != walkingDown) {
        scrollOffset_ += walkingUp ? kScrollSpeed : -kScrollSpeed;
        scrollOffset_ = general::constrain(scrollOffset_, 0, dev::display.height());
        //dev::debug.println(scrollOffset_);
        
    }
    if (walkFrame_ > 127) walkFrame_ = 0;
}

void Plaza::enterNearestBuilding(input::Button direction) {
    const int playerCenterX = dev::display.width() / 2;
    int nearestIndex = -1;
    int nearestDistance = dev::display.width() + 1;

    for (unsigned int i = 0; i < sizeof(plazaObjects) / sizeof(plazaObjects[0]); i++) {
        const PlazaObject& object = plazaObjects[i];
        if (object.type != PlazaObjectType::Building
            || object.bitmap == nullptr
            || object.linkedMenu < 0) {
            continue;
        }

        const int objectCenterX = object.x + object.bitmap->width;
        if ((direction == input::Button::A && objectCenterX >= playerCenterX)
            || (direction == input::Button::B && objectCenterX <= playerCenterX)) {
            continue;
        }

        const int distance = direction == input::Button::A
            ? playerCenterX - objectCenterX
            : objectCenterX - playerCenterX;
        if (distance >= 0 && distance < nearestDistance) {
            nearestDistance = distance;
            nearestIndex = static_cast<int>(i);
        }
    }

    if (nearestIndex >= 0) {
        navbar.setMenu(plazaObjects[nearestIndex].linkedMenu);
    }
}

void Plaza::draw() {
    dev::display.fillScreen(display::DARK_GREY);

    const int tileOffset = positiveModulo(scrollOffset_, kTileSize);
    const int tileStartY = tileOffset - kTileSize;

    for (int y = tileStartY; y < dev::display.height(); y += kTileSize) {
        for (int x = 0; x < dev::display.width(); x += kTileSize) {
            dev::display.drawBitmap(x, y, COBBLE, 2);
        }
    }

    for (const PlazaObject& object : plazaObjects) {
        if (object.bitmap == nullptr) {
            continue;
        }

        const int objectY = object.y + scrollOffset_;
        if (objectY + object.bitmap->height * 2 >= 0
            && objectY < dev::display.height()) {
            dev::display.drawBitmap(object.x, objectY, *object.bitmap, 2);
        }
    }
    const bool walkingUp = dev::buttons.isPressed(input::Button::Up);
    const bool walkingDown = dev::buttons.isPressed(input::Button::Down);
    const bool walking = walkingUp != walkingDown;
    const display::Bitmap* playerSprite = &PLAYER_BSTILL1;
    
    if (walking) {
        if (walkingDown) {
            facingDown_ = true;
            if ((walkFrame_ / 8) % 2) playerSprite = &PLAYER_FWALK1;
            else playerSprite = &PLAYER_FWALK2;
        } else {
            facingDown_ = false;
            if ((walkFrame_ / 8) % 2) playerSprite = &PLAYER_BWALK1;
            else playerSprite = &PLAYER_BWALK2;
        }
    } else {
        if (facingDown_) {
            if ((walkFrame_ / 16) % 2) playerSprite = &PLAYER_STILL1;
            else playerSprite = &PLAYER_STILL2;
        } else {
            if ((walkFrame_ / 16) % 2) playerSprite = &PLAYER_BSTILL1;
            else playerSprite = &PLAYER_BSTILL2;
        }
    }

    const int playerX =
        (dev::display.width() - playerSprite->width * kPlayerScale) / 2;
    const int playerY =
        (dev::display.height() - playerSprite->height * kPlayerScale) / 2;
    dev::display.drawBitmap(playerX, playerY, *playerSprite, kPlayerScale);
}

} // namespace ui
