#include "Plaza.h"

#include "../../Instances.h"

// tiles
#include "../../bitmaps/misc/tiles/Cobble.h"
#include "../../bitmaps/misc/tiles/Pavement.h"

// buildings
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
constexpr int kObjScale = 2;
constexpr int kPatternTileScale = 2;
constexpr int kEntrySpeed = 2;

int positiveModulo(int value, int modulus) {
    int result = value % modulus;
    return result < 0 ? result + modulus : result;
}

} // namespace

void Plaza::update(input::Button button, bool wasButtonPressed) {
    walkFrame_++;

    if (enteringBuilding_) {
        const int distanceX = entryTargetX_ - enteringPlayerX_;
        const int distanceY = entryTargetY_ - enteringPlayerY_;
        if (distanceX != 0) {
            const int stepX = general::constrain(distanceX, -kEntrySpeed, kEntrySpeed);
            enteringPlayerX_ += stepX;
        }
        if (distanceY != 0) {
            const int stepY = general::constrain(distanceY, -kEntrySpeed, kEntrySpeed);
            enteringPlayerY_ += stepY;
        }

        if (distanceX == 0 && distanceY == 0) {
            enteringBuilding_ = false;
            navbar.setMenu(entryLinkedMenu_);
            entryLinkedMenu_ = -1;
        }
        if (walkFrame_ > 127) walkFrame_ = 0;
        return;
    }

    if (wasButtonPressed
        && (button == input::Button::A || button == input::Button::B)) {
        enterNearestBuilding(button);
    }

    const bool walkingUp = dev::buttons.isPressed(input::Button::Up);
    const bool walkingDown = dev::buttons.isPressed(input::Button::Down);
    if (walkingUp != walkingDown) {
        scrollOffset_ += walkingUp ? kScrollSpeed : -kScrollSpeed;
        scrollOffset_ = general::constrain(scrollOffset_, 0, dev::display.height());
        //dev::debug.println(scrollOffset_);
        
    }
    if (walkFrame_ > 127) walkFrame_ = 0;
}

void Plaza::enterNearestBuilding(input::Button direction) {
    const int playerCenterX = dev::display.width() / 2;
    const int playerCenterY = dev::display.height() / 2;
    int nearestIndex = -1;
    int nearestDistance = -1;

    for (unsigned int i = 0; i < sizeof(plazaObjects) / sizeof(plazaObjects[0]); i++) {
        const PlazaObject& object = plazaObjects[i];
        if (object.type != PlazaObjectType::Building
            || object.bitmap == nullptr
            || object.linkedMenu < 0) {
            continue;
        }

        const int objectCenterX =
            object.x + (object.bitmap->width * kObjScale) / 2 + object.entryOffsetX;
        if ((direction == input::Button::A && objectCenterX >= playerCenterX)
            || (direction == input::Button::B && objectCenterX <= playerCenterX)) {
            continue;
        }

        const int objectCenterY =
            object.y + scrollOffset_ + (object.bitmap->height * kObjScale) / 2 + object.entryOffsetY;
        const int distanceX = playerCenterX - objectCenterX;
        const int distanceY = playerCenterY - objectCenterY;
        const int distance = distanceX * distanceX + distanceY * distanceY;
        if (nearestDistance < 0 || distance < nearestDistance) {
            nearestDistance = distance;
            nearestIndex = static_cast<int>(i);
        }
    }

    if (nearestIndex >= 0) {
        const PlazaObject& object = plazaObjects[nearestIndex];
        const display::Bitmap* playerSprite = &PLAYER_FWALK1;
        const int playerWidth = playerSprite->width * kPlayerScale;
        const int playerHeight = playerSprite->height * kPlayerScale;
        enteringPlayerX_ =
            (dev::display.width() - playerWidth) / 2;
        enteringPlayerY_ =
            (dev::display.height() - playerHeight) / 2;

        const int objectCenterX =
            object.x + (object.bitmap->width * kObjScale) / 2;
        const int objectCenterY =
            object.y + scrollOffset_ + (object.bitmap->height * kObjScale) / 2;
        entryTargetX_ =
            objectCenterX + object.entryOffsetX - playerWidth / 2;
        entryTargetY_ =
            objectCenterY + object.entryOffsetY - playerHeight / 2;
        entryLinkedMenu_ = object.linkedMenu;
        enteringBuilding_ = true;
        facingDown_ = entryTargetY_ >= enteringPlayerY_;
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

    for (const PlazaTileMap& tileMap : plazaTileMaps) {
        if (tileMap.bitmap == nullptr
            || tileMap.rows == nullptr
            || tileMap.width == 0
            || tileMap.width > 8) {
            continue;
        }

        const int tileWidth = (tileMap.bitmap->width - 1) * kPatternTileScale;
        const int tileHeight = (tileMap.bitmap->height - 1) * kPatternTileScale;
        for (int row = 0; row < tileMap.height; row++) {
            const int tileY = tileMap.y + scrollOffset_ + row * tileHeight;
            if (tileY + tileHeight <= 0 || tileY >= dev::display.height()) {
                continue;
            }

            for (int column = 0; column < tileMap.width; column++) {
                const uint8_t mask =
                    static_cast<uint8_t>(1U << (tileMap.width - 1 - column));
                if ((tileMap.rows[row] & mask) == 0) {
                    continue;
                }

                const int tileX = tileMap.x + column * tileWidth;
                dev::display.drawBitmap(
                    tileX,
                    tileY,
                    *tileMap.bitmap,
                    kPatternTileScale
                );
            }
        }
    }

    for (const PlazaObject& object : plazaObjects) {
        if (object.bitmap == nullptr) {
            continue;
        }

        const int objectY = object.y + scrollOffset_;
        if (objectY + object.bitmap->height * 2 >= 0
            && objectY < dev::display.height()) {
            dev::display.drawBitmap(object.x, objectY, *object.bitmap, kObjScale);
        }
    }
    const bool walkingUp = dev::buttons.isPressed(input::Button::Up);
    const bool walkingDown = dev::buttons.isPressed(input::Button::Down);
    const bool walking = enteringBuilding_
        || walkingUp != walkingDown;
    const display::Bitmap* playerSprite = &PLAYER_BSTILL1;
    
    if (enteringBuilding_) {
        if (facingDown_) {
            if ((walkFrame_ / 8) % 2) playerSprite = &PLAYER_FWALK1;
            else playerSprite = &PLAYER_FWALK2;
        } else {
            if ((walkFrame_ / 8) % 2) playerSprite = &PLAYER_BWALK1;
            else playerSprite = &PLAYER_BWALK2;
        }
    } else if (walking) {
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

    int playerX =
        (dev::display.width() - playerSprite->width * kPlayerScale) / 2;
    int playerY =
        (dev::display.height() - playerSprite->height * kPlayerScale) / 2;
    if (enteringBuilding_) {
        playerX = enteringPlayerX_;
        playerY = enteringPlayerY_;
    }
    dev::display.drawBitmap(playerX, playerY, *playerSprite, kPlayerScale);
}

} // namespace ui
