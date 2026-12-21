#include "Pet.h"

namespace pet {

float Pet::updateMood() {
    petMood = (petHunger / 100 + petFun / 100 + petSleep / 100 + petCleanliness / 100);
    return petMood;
}

void Pet::updatePet() { // can be called every frame - implements its own non-blocking timing interval
    unsigned long currentMillis = dev::g.millis();

    if (currentMillis - previousMillis_ >= updateInterval_) {
        previousMillis_ = currentMillis;

        petHunger = general::constrain(petHunger - hungerModifier, 0, 100);
        petFun = general::constrain(petFun - funModifier, 0, 100);
        petSleep = general::constrain(petSleep - sleepModifier, 0, 100);
    }
}

}