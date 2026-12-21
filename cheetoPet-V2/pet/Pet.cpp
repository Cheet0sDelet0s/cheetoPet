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
        int diffX = destX_ - petX_;
        int diffY = destY_ - petY_;

        if (previousMoveMillis_ == 0) {
            previousMoveMillis_= currentMillis;
        } else {
            int actualX = diffX;
            int actualY = diffY;
            
            if (diffX >= moveSpeed) actualX = moveSpeed;
            if (diffY >= moveSpeed) actualY = moveSpeed;

            unsigned long delta = (currentMillis - previousMoveMillis_) / 1000; // get time since last move in seconds
            actualX *= delta;
            actualY *= delta;
            
            petX_ = general::constrain(petX_ + actualX, 0, dev::display.width());
            petY_ = general::constrain(petY_ + actualY, 0, dev::display.height());

        }
        return true;
    }
    return false;
    
}

void Pet::setMoveTarget(int x, int y)
{
    destX_ = general::constrain(x, 0, dev::display.width());
    destY_ = general::constrain(y, 0, dev::display.height());
}

}