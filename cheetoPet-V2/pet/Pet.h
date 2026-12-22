#pragma once

#include <cstdint>
#include "../drivers/general/General.h"
#include "../PlatformInstances.h"

// == bitmaps

// goose
#include "../bitmaps/pets/goose/GooseStill1.h"
#include "../bitmaps/pets/goose/GooseStill2.h"
#include "../bitmaps/pets/goose/GooseWalk1.h"
#include "../bitmaps/pets/goose/GooseWalk2.h"
#include "../bitmaps/pets/goose/GooseWalk3.h"
#include "../bitmaps/pets/goose/GooseBack1.h"
#include "../bitmaps/pets/goose/GooseBack2.h"
#include "../bitmaps/pets/goose/GooseFront1.h"
#include "../bitmaps/pets/goose/GooseFront2.h"

namespace pet {

struct PetAnimationSet {
    const display::Bitmap* stillFrames[2];
    const display::Bitmap* sideFrames[3];
    const display::Bitmap* upFrames[2];
    const display::Bitmap* downFrames[2];
};

class Pet {
public:
    uint8_t petHunger = 50;
    uint8_t petFun = 50;
    uint8_t petSleep = 50;
    uint8_t petPoop = 50;
    uint8_t petCleanliness = 50;

    PetAnimationSet animations = {
        {&GOOSE_STILL1, &GOOSE_STILL2},
        {&GOOSE_WALK1, &GOOSE_WALK2, &GOOSE_WALK3},
        {&GOOSE_BACK1, &GOOSE_BACK2},
        {&GOOSE_FRONT1, &GOOSE_FRONT2}
    };

    float hungerModifier = 1.00f; // how much hunger the pet loses every update
    float funModifier = 1.00f; // how quickly the pet gets bored
    float sleepModifier = 1.00f; // how quickly the pet gets tired

    float petMood = 0.5;

    float updateMood();

    void updatePet();
    bool updateMovement();

    void setMoveTarget(int x, int y);

    void drawPet();
private:
    enum class MovementDirection : uint8_t {
        Still,
        Horizontal,
        Up,
        Down
    };

    unsigned long previousMillis_ = 0;

    unsigned long updateInterval_ = 1000; // miliseconds
    int moveSpeed = 30;

    int petX_ = 50;
    int petY_ = 50;

    unsigned long previousMoveMillis_ = 0;
    bool movementTimingInitialized_ = false;
    float movementAccumulatorX_ = 0.0f;
    float movementAccumulatorY_ = 0.0f;

    int destX_ = 50;
    int destY_ = 50;

    bool movedThisFrame_ = false;
    int animFrame_ = 0;
    int animDirection_ = 1;
    MovementDirection movementDirection_ = MovementDirection::Still;
    MovementDirection lastDrawDirection_ = MovementDirection::Still;
    bool flipped_ = false;
};

}