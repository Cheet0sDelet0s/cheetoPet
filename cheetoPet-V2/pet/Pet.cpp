#include "Pet.h"

namespace pet {

float Pet::updateMood() {
    petMood = (petHunger / 100 + petFun / 100 + petSleep / 100 + petCleanliness / 100);
    return petMood;
}

// update pet needs, state and movement
void Pet::updatePet() { // can be called every frame - implements its own non-blocking timing interval
    unsigned long currentMillis = dev::g.millis();

    if (currentMillis - previousMillis_ >= updateInterval_) {
        previousMillis_ = currentMillis;

        petHunger = general::constrain(petHunger - hungerModifier, 0, 100);
        petFun = general::constrain(petFun - funModifier, 0, 100);
        petSleep = general::constrain(petSleep - sleepModifier, 0, 100);
    }

    //updateMovement(currentMillis);
}

bool Pet::updateMovement() {
    unsigned long currentMillis = dev::g.millis();

    if (destX_ != petX_ || destY_ != petY_) {
        movedThisFrame_ = true;

        if (!movementTimingInitialized_) {
            previousMoveMillis_ = currentMillis;
            movementTimingInitialized_ = true;
            return true;
        }

        unsigned long elapsedMillis = currentMillis - previousMoveMillis_;
        previousMoveMillis_ = currentMillis;

        int diffX = destX_ - petX_;
        int diffY = destY_ - petY_;
        int distanceX = diffX < 0 ? -diffX : diffX;
        int distanceY = diffY < 0 ? -diffY : diffY;
        if (distanceX >= distanceY && diffX != 0) {
            movementDirection_ = MovementDirection::Horizontal;
            flipped_ = diffX < 0;
        } else if (diffY < 0) {
            movementDirection_ = MovementDirection::Up;
        } else if (diffY > 0) {
            movementDirection_ = MovementDirection::Down;
        }

        float availableX = movementAccumulatorX_ + (static_cast<float>(moveSpeed) * elapsedMillis / 1000.0f);
        float availableY = movementAccumulatorY_ + (static_cast<float>(moveSpeed) * elapsedMillis / 1000.0f);

        int actualX = static_cast<int>(availableX);
        int actualY = static_cast<int>(availableY);
        if (actualX > distanceX) actualX = distanceX;
        if (actualY > distanceY) actualY = distanceY;

        movementAccumulatorX_ = actualX == distanceX ? 0.0f : availableX - actualX;
        movementAccumulatorY_ = actualY == distanceY ? 0.0f : availableY - actualY;

        petX_ = general::constrain(petX_ + (diffX < 0 ? -actualX : actualX), 0, dev::display.width());
        petY_ = general::constrain(petY_ + (diffY < 0 ? -actualY : actualY), 0, dev::display.height());
        return true;
    }
    movementTimingInitialized_ = false;
    movementAccumulatorX_ = 0.0f;
    movementAccumulatorY_ = 0.0f;
    movedThisFrame_ = false;
    movementDirection_ = MovementDirection::Still;
    return false;
}

void Pet::setMoveTarget(int x, int y)
{
    destX_ = general::constrain(x, 0, dev::display.width());
    destY_ = general::constrain(y, 0, dev::display.height());
    movementTimingInitialized_ = false;
    movementAccumulatorX_ = 0.0f;
    movementAccumulatorY_ = 0.0f;
}

void Pet::drawPet()
{
    unsigned long currentMillis = dev::g.millis();
    static unsigned long aniMillis = 0;

    MovementDirection drawDirection = movedThisFrame_
        ? movementDirection_
        : MovementDirection::Still;

    const display::Bitmap* const* drawFrames;
    uint8_t frameCount;
    switch (drawDirection) {
        case MovementDirection::Horizontal:
            drawFrames = animations.sideFrames;
            frameCount = 3;
            break;
        case MovementDirection::Up:
            drawFrames = animations.upFrames;
            frameCount = 2;
            break;
        case MovementDirection::Down:
            drawFrames = animations.downFrames;
            frameCount = 2;
            break;
        case MovementDirection::Still:
        default:
            drawFrames = animations.stillFrames;
            frameCount = 2;
            break;
    }

    if (currentMillis - aniMillis >= 200) {
        aniMillis = currentMillis;

        if (drawDirection != lastDrawDirection_) {
            animFrame_ = 0;
            animDirection_ = 1;
            lastDrawDirection_ = drawDirection;
        } else if (frameCount > 1) {
            if (animFrame_ >= frameCount - 1) {
                animDirection_ = -1;
            } else if (animFrame_ <= 0) {
                animDirection_ = 1;
            }
            animFrame_ += animDirection_;
        }
    }

    if (animFrame_ >= frameCount) animFrame_ = 0;
    dev::display.drawBitmap(petX_, petY_, *drawFrames[animFrame_], 2,
        drawDirection == MovementDirection::Horizontal && flipped_);
}

}