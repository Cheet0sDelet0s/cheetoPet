#pragma once

#include <cstdint>
#include <functional>
#include <memory>
#include <string>

#include "BehaviorTree.h"
#include "../drivers/general/General.h"
#include "../PlatformInstances.h"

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

namespace pet {

struct PetAnimationSet {
    const display::Bitmap* stillFrames[2];
    const display::Bitmap* sideFrames[3];
    const display::Bitmap* upFrames[3];
    const display::Bitmap* downFrames[3];
};

inline std::string speechLines[] = {
    "hello",
    "how are you",
    "hmm what to do",
    "this is a really long piece of text; designed to test text wrapping, and the speech bubble in general. very interesting."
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
    uint8_t petHunger = 50;
    uint8_t petFun = 50;
    uint8_t petSleep = 50;
    uint8_t petPoop = 50;
    uint8_t petCleanliness = 50;

    PetAnimationSet animations = {
        {&GOOSE_STILL1, &GOOSE_STILL2},
        {&GOOSE_WALK1, &GOOSE_WALK2, &GOOSE_WALK3},
        {&GOOSE_BACK1, &GOOSE_BACK2, &GOOSE_BACK3},
        {&GOOSE_FRONT1, &GOOSE_FRONT2, &GOOSE_FRONT3}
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

    void setBehaviorRoot(const std::shared_ptr<behavior::Node>& behaviorRoot);
    behavior::Status tickBehaviorTree();

    void setSpeechText(const std::string& text);
    void clearSpeechText();
    const std::string& speechText() const;

    void drawPet();
private:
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

    bool movedThisFrame_ = false;
    int animFrame_ = 0;
    int animDirection_ = 1;
    MovementDirection movementDirection_ = MovementDirection::Still;
    MovementDirection lastDrawDirection_ = MovementDirection::Still;
    bool flipped_ = false;

    std::string speechText_;

    std::shared_ptr<behavior::Node> behaviorRoot_;
};

class IdleMoveBehavior : public behavior::Node {
public:
    explicit IdleMoveBehavior(Pet& pet);
    behavior::Status tick() override;

private:
    Pet& pet_;
    unsigned long idleSinceMillis_ = 0;
    bool idleTimerInitialized_ = false;
};

class SpeechBehavior : public behavior::Node {
public:
    explicit SpeechBehavior(Pet& pet);
    behavior::Status tick() override;
    void requestSpeech(const std::string& text);
    bool isSpeaking() const;
    void setNormalSpeechBlockedWhen(std::function<bool()> predicate);

private:
    Pet& pet_;
    std::string speechText_;
    std::string requestedSpeech_;
    bool speechRequested_ = false;
    int speechTimer_ = 0;
    int speechCooldownFrames_ = 200;
    int speechRemainingFrames_ = 0;
    std::function<bool()> normalSpeechBlockedWhen_;
};

class HungrySpeechBehavior : public behavior::Node {
public:
    HungrySpeechBehavior(Pet& pet,
        const std::shared_ptr<SpeechBehavior>& speechBehavior);
    behavior::Status tick() override;
    bool succeededThisTick() const;

private:
    Pet& pet_;
    std::shared_ptr<SpeechBehavior> speechBehavior_;
    unsigned long nextRequestMillis_ = 0;
    bool succeededThisTick_ = false;
};

}