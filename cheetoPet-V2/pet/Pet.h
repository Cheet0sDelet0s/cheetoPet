#pragma once

#include <cstdint>
#include <functional>
// #include <memory>
#include <string>
#include <vector>

#include "../drivers/general/General.h"
#include "../Instances.h"
#include "BehaviorTree.h"

// ====== bitmaps
// goose
#include "../bitmaps/pets/goose/GooseStill1.h"
#include "../bitmaps/pets/goose/GooseStill2.h"
#include "../bitmaps/pets/goose/GooseWalk1.h"
#include "../bitmaps/pets/goose/GooseWalk2.h"
#include "../bitmaps/pets/goose/GooseWalk3.h"
#include "../bitmaps/pets/goose/GooseBack1.h"
#include "../bitmaps/pets/goose/GooseBack2.h"
#include "../bitmaps/pets/goose/GooseBack3.h"
#include "../bitmaps/pets/goose/GooseFront1.h"
#include "../bitmaps/pets/goose/GooseFront2.h"
#include "../bitmaps/pets/goose/GooseFront3.h"
#include "../bitmaps/pets/goose/GooseEat.h"
#include "../bitmaps/pets/goose/GooseSleep.h"

namespace pet {

struct PetAnimationSet {
    const display::Bitmap* stillFrames[2];
    const display::Bitmap* sideFrames[3];
    const display::Bitmap* upFrames[3];
    const display::Bitmap* downFrames[3];
    const display::Bitmap* eatFrame[1];
    const display::Bitmap* sitFrame[1];
    const display::Bitmap* sleepFrame[1];
};

inline std::string speechLines[] = {
    "hello",
    "how are you",
    "hmm what to do",
    "to be or not to be",
    "not sure what to say really",
    "what is my purpose?"
};

inline std::string hungrySpeechLines[] = {
    "i'm hungry!",
    "feed me",
    "oh my god feed me please",
    "im so hungry...",
    "you know food? i would LOVE some."
};

inline size_t speechLinesCount = sizeof speechLines / sizeof speechLines[0];
inline size_t hungrySpeechLinesCount = sizeof hungrySpeechLines / sizeof hungrySpeechLines[0];

class Pet {
public:
    Pet();

    uint8_t petHunger = 30;
    uint8_t petFun = 50;
    uint8_t petSleep = 50;
    uint8_t petPoop = 50;
    uint8_t petCleanliness = 50;

    PetAnimationSet animations = {
        {&GOOSE_STILL1, &GOOSE_STILL2},
        {&GOOSE_WALK1, &GOOSE_WALK2, &GOOSE_WALK3},
        {&GOOSE_BACK1, &GOOSE_BACK2, &GOOSE_BACK3},
        {&GOOSE_FRONT1, &GOOSE_FRONT2, &GOOSE_FRONT3},
        {&GOOSE_EAT},
        {&GOOSE_FRONT2},
        {&GOOSE_SLEEP}
    };

    float hungerModifier = 1.00f; // how much hunger the pet loses every update
    float funModifier = 1.00f; // how quickly the pet gets bored
    float sleepModifier = 1.00f; // how quickly the pet gets tired

    float petMood = 0.5;

    float updateMood();

    void updatePet();
    bool updateMovement();
    bool isMoving() const;
    void getPosition(int& x, int& y) const;

    void setMoveTarget(int x, int y);

    // void setBehaviorRoot(const std::shared_ptr<behavior::Node>& behaviorRoot);
    // behavior::Status tickBehaviorTree();

    void setSpeechText(const std::string& text);
    void clearSpeechText();
    const std::string& speechText() const;

    bt::Status requestSpeech(std::string text);

    void drawPet();

    void setupBehaviorTree();
private:
    void tickBehaviorTree();

    enum class MovementDirection : uint8_t {
        Still,
        Horizontal,
        Up,
        Down
    };

    unsigned long previousMillis_ = 0;

    unsigned long updateInterval_ = 10000; // miliseconds
    int moveSpeed = 30;

    int petX_ = 50;
    int petY_ = 50;

    unsigned long previousMoveMillis_ = 0;
    bool movementTimingInitialized_ = false;
    float movementAccumulatorX_ = 0.0f;
    float movementAccumulatorY_ = 0.0f;

    int destX_ = 50;
    int destY_ = 50;

    unsigned long lastMove = 5000;
    bool movedThisFrame_ = false;
    int animFrame_ = 0;
    int animDirection_ = 1;
    MovementDirection movementDirection_ = MovementDirection::Still;
    MovementDirection lastDrawDirection_ = MovementDirection::Still;
    bool flipped_ = false;

    std::string speechText_;
    int speechRemainingFrames_ = 0;
    unsigned long lastSpeech = 5000;

    bool isEating_ = false;
    bool isSitting_ = false;
    bool isSleeping_ = false;

    unsigned long lastItemBehavior = 5000; // last time an item-related behavior was triggered eg sitting on a couch
    int activeItemBehavior_ = -1;
    int itemBehaviorCursor_ = 0;
    int activeSitItemId_ = -1;
    unsigned long sitStartTime_ = 0;
    std::vector<std::function<bt::Status()>> itemBehaviors_;

    /*
        |=================================|
        |      behavior tree innit        |
        |=================================|
    */

    // IDLE MOVING
    bt::Status checkIfMoving();
    bt::Status checkIfMovedRecently();
    bt::Status idleMoveBehavior();

    bt::Sequence idleMoveSequence{
        [this]() { return checkIfMoving(); },
        [this]() { return checkIfMovedRecently(); },
        [this]() { return idleMoveBehavior(); }
    };

    // IDLE SPEAKING
    bt::Status checkIfSpeaking();
    bt::Status checkIfSpokenRecently();
    bt::Status idleSpeechBehavior();

    bt::Sequence idleSpeechSequence{
        [this]() { return checkIfSpeaking(); },
        [this]() { return checkIfSpokenRecently(); },
        [this]() { return idleSpeechBehavior(); }
    };

    // FOOD EATING
    bt::Status isHungry();
    bt::Status checkIfFoodIsPresent();
    bt::Status moveToFood();
    bt::Status eatFood();
    bt::Status hungrySpeechBehavior();

    bt::Sequence eatFoodSequence{
        [this]() { return checkIfFoodIsPresent(); },
        [this]() { return moveToFood(); },
        [this]() { return eatFood(); }
    };

    bt::Sequence askForFood{
        [this]() { return checkIfSpeaking(); },
        [this]() { return checkIfSpokenRecently(); },
        [this]() { return hungrySpeechBehavior(); }
    };

    bt::Selector fixHunger{
        [this]() { return eatFoodSequence.tick(); },
        [this]() { return askForFood.tick(); }
    };

    bt::Sequence manageHunger{
        [this]() { return isHungry(); },
        [this]() { return fixHunger.tick(); }
    };

    // generic item behavior methods
    bt::Status lookForItem(int id);
    bt::Status checkIfDoneItemBehaviorRecently(); // dear god what is that name
    bt::Status goToItem(int id, int offsetX, int offsetY);
    bt::Status sitOnItem(int id, bool sleep);
    bt::Status tickItemBehaviors();

    // sit on couch behavior
    bt::Sequence sitOnCouch{
        [this]() { return lookForItem(0); },
        [this]() { return checkIfDoneItemBehaviorRecently(); },
        [this]() { return goToItem(0, 8, 0); },
        [this]() { return sitOnItem(0, false); },
    };

    // sit on chair behavior
    bt::Sequence sitOnChair{
        [this]() { return lookForItem(5); },
        [this]() { return checkIfDoneItemBehaviorRecently(); },
        [this]() { return goToItem(5, -2, -4); },
        [this]() { return sitOnItem(5, false); },
    };

    // sleep in bed behavior

    bt::Status increaseSleep(int amt);

    bt::Sequence sleepInBed{
        [this]() { return lookForItem(2); },
        [this]() { return checkIfDoneItemBehaviorRecently(); },
        [this]() { return goToItem(2, 12, 6); },
        [this]() { return sitOnItem(2, true); },
        [this]() { return increaseSleep(5); },
    };

    std::vector<bt::Behavior> behaviors_;

};

}