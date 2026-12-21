#pragma once

#include <cstdint>
#include "../drivers/general/General.h"
#include "../PlatformInstances.h"

namespace pet {

class Pet {
public:
    uint8_t petHunger = 50;
    uint8_t petFun = 50;
    uint8_t petSleep = 50;
    uint8_t petPoop = 50;
    uint8_t petCleanliness = 50;

    float hungerModifier = 1.00f; // how much hunger the pet loses every update
    float funModifier = 1.00f; // how quickly the pet gets bored
    float sleepModifier = 1.00f; // how quickly the pet gets tired

    float petMood = 0.5;

    float updateMood();

    void updatePet();
    bool updateMovement();

    void setMoveTarget(int x, int y);
private:
    unsigned long previousMillis_ = 0;

    unsigned long updateInterval_ = 1000; // miliseconds
    int moveSpeed = 10;

    int petX_ = 50;
    int petY_ = 50;

    unsigned long previousMoveMillis_ = 0;

    int destX_ = 50;
    int destY_ = 50;
    
};

}