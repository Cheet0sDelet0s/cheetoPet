#include "Pet.h"

// #include <algorithm>
// #include <utility>
#include <vector>

namespace pet {

Pet::Pet() {
    setupBehaviorTree();
}

float Pet::updateMood() {
    petMood = (petHunger / 100 + petFun / 100 + petSleep / 100 + petCleanliness / 100);
    return petMood;
}

// update pet needs, state and movement
void Pet::updatePet() { // can be called every frame - implements its own non-blocking timing interval
    unsigned long currentMillis = dev::g.millis();

    tickBehaviorTree();

    if (currentMillis - previousMillis_ >= updateInterval_) {
        previousMillis_ = currentMillis;

        petHunger = general::constrain(petHunger - hungerModifier, 0, 100);
        petFun = general::constrain(petFun - funModifier, 0, 100);
        petSleep = general::constrain(petSleep - sleepModifier, 0, 100);
    }

    updateMovement();

    // update speech
    if (speechRemainingFrames_ > 0) {
        speechRemainingFrames_--;
    }
    if (speechRemainingFrames_ == 0) {
        clearSpeechText();
    }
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

void Pet::setSpeechText(const std::string& text) {
    speechText_ = text;
    speechRemainingFrames_ = text.length() * 12;
}

void Pet::clearSpeechText() {
    speechText_.clear();
}

const std::string& Pet::speechText() const {
    return speechText_;
}

bt::Status Pet::requestSpeech(std::string text) {
    if (speechRemainingFrames_ > 0) return bt::FAILURE;
    setSpeechText(text);
    lastSpeech = dev::g.millis();
    return bt::SUCCESS;
}

bool Pet::isMoving() const {
    return destX_ != petX_ || destY_ != petY_;
}

void Pet::getPosition(int& x, int& y) const {
    x = petX_;
    y = petY_;
}

// EATING
bt::Status Pet::isHungry() {
    if (petHunger <= 30) return bt::SUCCESS;
    else if ((petHunger <= 100 && checkIfFoodIsPresent() == bt::SUCCESS)) return bt::SUCCESS;
    else return bt::FAILURE;
}

bt::Status Pet::checkIfFoodIsPresent() {
    if (player::player.foodPresent) return bt::SUCCESS;
    return bt::FAILURE;
}

bt::Status Pet::moveToFood() { // this should use goToItem() instead. Too bad!
    bool found = false;
    int x = 0;
    int y = 0;
    for (size_t i = 0; i < player::player.houseItems.size(); i++) { // search for the food
        const item::PlacedItem& item = player::player.houseItems[i];
        if (item::getItemFromID(item.id).edible) {
            x = item.x - 27;
            y = item.y - 20;
            found = true;
            break;
        }
    }
    if (!found) return bt::FAILURE;

    int targetX = general::constrain(x, 0, dev::display.width());
    int targetY = general::constrain(y, 0, dev::display.height());
    if (destX_ != targetX || destY_ != targetY) setMoveTarget(targetX, targetY);
    if (petX_ == targetX && petY_ == targetY) return bt::SUCCESS;
    return bt::RUNNING;
}

bt::Status Pet::eatFood() {
    static int eatProgress = 0;
    eatProgress++;
    isEating_ = true;
    flipped_ = false;
    if (eatProgress > 120) {
        eatProgress = 0;
        isEating_ = false;
        for (uint8_t i = 0; i < player::player.houseItems.size(); i++) { // search for the food
            item::PlacedItem item = player::player.houseItems[i];
            if (item::getItemFromID(item.id).edible) {
                player::player.houseItems.erase(player::player.houseItems.begin() + i);
                petHunger += 30;

                bool found = false;
                for (item::PlacedItem item : player::player.houseItems) {
                    if (item::getItemFromID(item.id).edible) {
                        found = true;
                    }
                }
                if (!found) player::player.foodPresent = false;
            }
        }
        return bt::SUCCESS;
    }
    return bt::RUNNING;
}

bt::Status Pet::hungrySpeechBehavior() {
    requestSpeech(hungrySpeechLines[general::randint(0, hungrySpeechLinesCount - 1)]);
    lastSpeech = dev::g.millis();
    return bt::SUCCESS;
}

// IDLE MOVING

bt::Status Pet::checkIfMoving() {
    if (isMoving()) return bt::FAILURE;
    return bt::SUCCESS;
}

bt::Status Pet::checkIfMovedRecently() {
    unsigned long currentMillis = dev::g.millis();
    if (currentMillis - lastMove > 9000) return bt::SUCCESS;
    return bt::FAILURE;
}

bt::Status Pet::idleMoveBehavior() {
    lastMove = dev::g.millis();
    int targetX = general::randint(0, dev::display.width() - 32);
    int targetY = general::randint(50, dev::display.height() - 60);
    setMoveTarget(targetX, targetY);
    return bt::SUCCESS;
}

// IDLE SPEAKING

bt::Status Pet::checkIfSpeaking() {
    if (speechRemainingFrames_ > 0) return bt::FAILURE;
    return bt::SUCCESS;
}

bt::Status Pet::checkIfSpokenRecently() {
    unsigned long currentMillis = dev::g.millis();
    if (currentMillis - lastSpeech > 10000) return bt::SUCCESS;
    return bt::FAILURE;
}

bt::Status Pet::idleSpeechBehavior() {
    lastSpeech = dev::g.millis();
    return requestSpeech(speechLines[general::randint(0, speechLinesCount - 1)]);
}

bt::Status Pet::lookForItem(int id) {
    for (uint8_t i = 0; i < player::player.houseItems.size(); i++) {
        if (player::player.houseItems[i].id == id) {
            return bt::SUCCESS;
        }
    }
    return bt::FAILURE;
}

bt::Status Pet::checkIfDoneItemBehaviorRecently() { // lord forgive me for this naming
    const unsigned long COOLDOWN = 10000;
    if (dev::g.millis() - lastItemBehavior > COOLDOWN) {
        return bt::SUCCESS;
    }
    return bt::FAILURE;
}

bt::Status Pet::goToItem(int id, int offsetX, int offsetY) {
    int x = 0;
    int y = 0;
    bool found = false;
    for (uint8_t i = 0; i < player::player.houseItems.size(); i++) {
        if (player::player.houseItems[i].id == id) {
            found = true;
            x = player::player.houseItems[i].x + offsetX;
            y = player::player.houseItems[i].y + offsetY;
        }
    }

    if (!found) return bt::FAILURE;

    int targetX = general::constrain(x, 0, dev::display.width());
    int targetY = general::constrain(y, 0, dev::display.height());
    if (destX_ != targetX || destY_ != targetY) setMoveTarget(targetX, targetY);
    if (petX_ == targetX && petY_ == targetY) return bt::SUCCESS;
    return bt::RUNNING;
}

bt::Status Pet::sitOnItem(int id, bool sleep) {
    const unsigned long SIT_TIME = 5000;

    bool found = false;
    for (uint8_t i = 0; i < player::player.houseItems.size(); i++) {
        if (player::player.houseItems[i].id == id) {
            found = true;
            break;
        }
    }

    if (!found) {
        activeSitItemId_ = -1;
        isSitting_ = false;
        isSleeping_ = false;
        return bt::FAILURE;
    }

    if (activeSitItemId_ == -1) {
        activeSitItemId_ = id;
        sitStartTime_ = dev::g.millis();
        for (uint8_t i = 0; i < player::player.houseItems.size(); i++) {
            if (player::player.houseItems[i].id == id) {
                player::player.houseItems[i].ignoreLayers = true;
            }
        }
    }
    
    if (sleep) isSleeping_ = true;
    else isSitting_ = true;

    if (dev::g.millis() - sitStartTime_ > SIT_TIME) {
        if (sleep) isSleeping_ = false;
        else isSitting_ = false;
        activeSitItemId_ = -1;
        lastItemBehavior = dev::g.millis();
        for (uint8_t i = 0; i < player::player.houseItems.size(); i++) {
            if (player::player.houseItems[i].id == id) {
                player::player.houseItems[i].ignoreLayers = false;
            }
        }

        int targetX = general::constrain(petX_, 0, dev::display.width());
        int targetY = general::constrain(petY_ + 30, 0, dev::display.height());
        setMoveTarget(targetX, targetY);

        return bt::SUCCESS;
    }
    return bt::RUNNING;
}

bt::Status Pet::increaseSleep(int amt) {
    petSleep += amt;
    return bt::SUCCESS;
}

bt::Status Pet::tickItemBehaviors() {
    const int itemBehaviorCount = static_cast<int>(itemBehaviors_.size());
    if (itemBehaviorCount == 0) {
        return bt::FAILURE;
    }

    if (activeItemBehavior_ >= 0) {
        const int activeBehavior = activeItemBehavior_;
        bt::Status result = itemBehaviors_[activeBehavior]();

        if (result == bt::RUNNING) {
            return bt::RUNNING;
        }

        activeItemBehavior_ = -1;
        itemBehaviorCursor_ = (activeBehavior + 1) % itemBehaviorCount;
        if (result == bt::SUCCESS) {
            return bt::SUCCESS;
        }
    }

    for (int offset = 0; offset < itemBehaviorCount; offset++) {
        const int behaviorIndex = (itemBehaviorCursor_ + offset) % itemBehaviorCount;
        bt::Status result = itemBehaviors_[behaviorIndex]();

        if (result == bt::RUNNING) {
            activeItemBehavior_ = behaviorIndex;
            itemBehaviorCursor_ = (behaviorIndex + 1) % itemBehaviorCount;
            return bt::RUNNING;
        }
        if (result == bt::SUCCESS) {
            itemBehaviorCursor_ = (behaviorIndex + 1) % itemBehaviorCount;
            return bt::SUCCESS;
        }
    }

    itemBehaviorCursor_ = (itemBehaviorCursor_ + 1) % itemBehaviorCount;
    return bt::FAILURE;
}

void Pet::tickBehaviorTree() {
    for (bt::Behavior& behavior : behaviors_) {
        bt::Status result = behavior.run();
        if (!behavior.parallel && result != bt::FAILURE) {
            return;
        }
    }
}

void Pet::setupBehaviorTree() {
    behaviors_.clear();
    itemBehaviors_.clear();
    itemBehaviors_.emplace_back([this]() { return sitOnCouch.tick(); });
    itemBehaviors_.emplace_back([this]() { return sleepInBed.tick(); });
    itemBehaviors_.emplace_back([this]() { return sitOnChair.tick(); });
    // Add higher-priority behaviors before the idle fallbacks. A successful
    // or running non-parallel behavior stops the tick, preventing lower-
    // priority behaviors from overwriting its movement target.

    // the bool at the end of the behavior marks whether it should run in parallel
    // with the behavior below it.

    behaviors_.emplace_back(
        [this]() { return manageHunger.tick(); },
        false);
    behaviors_.emplace_back(
        [this]() { return tickItemBehaviors(); },
        false);
    behaviors_.emplace_back(
        [this]() { return idleMoveSequence.tick(); },
        true);
    behaviors_.emplace_back(
        [this]() { return idleSpeechSequence.tick(); },
        true);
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
            frameCount = 3;
            break;
        case MovementDirection::Down:
            drawFrames = animations.downFrames;
            frameCount = 3;
            break;
        case MovementDirection::Still:
        default:
            if (isEating_) {
                drawFrames = animations.eatFrame;
                frameCount = 1; 
            } else if (isSitting_) {
                drawFrames = animations.sitFrame;
                frameCount = 1;
            } else if (isSleeping_) {
                drawFrames = animations.sleepFrame;
                frameCount = 1;
            } else {
                drawFrames = animations.stillFrames;
                frameCount = 2;
            }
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
        (drawDirection == MovementDirection::Horizontal ||
         drawDirection == MovementDirection::Still) &&
        flipped_);

    if (!speechText().empty()) {
        dev::display.setTextSize(1);
        dev::display.setTextColor(display::BLACK);

        const int screenWidth = dev::display.width();
        const int screenHeight = dev::display.height();
        const int edgeMargin = 4;
        const int arrowSize = 8;
        const int bubblePadding = 4;
        const int bubbleGap = 6;
        const int textSize = 1;
        const int fontHeight = dev::display.fontHeight();
        const int lineSpacing = dev::display.getFont().lineSpacing;
        const int maxTextWidth = std::max(1, screenWidth - 2 * (edgeMargin + arrowSize + bubblePadding) - 35);

        std::vector<std::string> lines;
        const std::string& text = speechText();
        size_t explicitLineStart = 0;
        while (explicitLineStart <= text.length()) {
            size_t explicitLineEnd = text.find('\n', explicitLineStart);
            if (explicitLineEnd == std::string::npos) {
                explicitLineEnd = text.length();
            }

            const std::string sourceLine =
                text.substr(explicitLineStart, explicitLineEnd - explicitLineStart);
            std::string current;
            size_t wordStart = 0;
            while (wordStart <= sourceLine.length()) {
                size_t wordEnd = sourceLine.find(' ', wordStart);
                if (wordEnd == std::string::npos) {
                    wordEnd = sourceLine.length();
                }

                const std::string word = sourceLine.substr(wordStart, wordEnd - wordStart);
                if (!word.empty() && dev::display.textWidth(word.c_str()) > maxTextWidth) {
                    if (!current.empty()) {
                        lines.push_back(current);
                        current.clear();
                    }

                    std::string fragment;
                    for (char character : word) {
                        std::string candidate = fragment + character;
                        if (!fragment.empty() &&
                            dev::display.textWidth(candidate.c_str()) > maxTextWidth) {
                            lines.push_back(fragment);
                            fragment = std::string(1, character);
                        } else {
                            fragment = candidate;
                        }
                    }
                    if (!fragment.empty()) {
                        lines.push_back(fragment);
                    }
                } else if (!word.empty()) {
                    std::string candidate =
                        current.empty() ? word : current + " " + word;
                    if (dev::display.textWidth(candidate.c_str()) <= maxTextWidth) {
                        current = candidate;
                    } else {
                        if (!current.empty()) {
                            lines.push_back(current);
                        }
                        current = word;
                    }
                }

                if (wordEnd == sourceLine.length()) {
                    break;
                }
                wordStart = wordEnd + 1;
            }
            if (!current.empty()) {
                lines.push_back(current);
            } else if (sourceLine.empty()) {
                lines.push_back("");
            }

            if (explicitLineEnd == text.length()) {
                break;
            }
            explicitLineStart = explicitLineEnd + 1;
        }
        if (lines.empty()) {
            lines.push_back("");
        }

        int widestLine = 0;
        for (const std::string& line : lines) {
            widestLine = std::max(widestLine, dev::display.textWidth(line.c_str()));
        }
        widestLine = std::min(widestLine, maxTextWidth);
        const int bubbleWidth = widestLine + 2 * bubblePadding;
        const int bubbleHeight = static_cast<int>(lines.size()) *
            fontHeight * textSize +
            (static_cast<int>(lines.size()) - 1) * lineSpacing * textSize +
            2 * bubblePadding;

        const int petWidth = (*drawFrames[animFrame_]).width * 2;
        const int petHeight = (*drawFrames[animFrame_]).height * 2;
        const int petCenterX = petX_ + petWidth / 2;
        const int petCenterY = petY_ + petHeight / 2;

        int bubbleX;
        if (petCenterX < screenWidth / 2) {
            bubbleX = petX_ + petWidth + bubbleGap;
        } else {
            bubbleX = petX_ - bubbleGap - bubbleWidth;
        }

        const int bubbleMinX = edgeMargin + arrowSize;
        const int bubbleMaxX = screenWidth - edgeMargin - arrowSize - bubbleWidth;
        bubbleX = std::max(bubbleMinX, std::min(bubbleMaxX, bubbleX));

        int bubbleY = petY_ - bubbleHeight - bubbleGap;
        bubbleY = std::max(edgeMargin,
            std::min(screenHeight - edgeMargin - bubbleHeight, bubbleY));

        dev::display.fillRoundRect(bubbleX, bubbleY, bubbleWidth, bubbleHeight, 5, display::WHITE);
        dev::display.drawRoundRect(bubbleX, bubbleY, bubbleWidth, bubbleHeight, 5, display::BLACK);

        const int bubbleCenterX = bubbleX + bubbleWidth / 2;
        const bool arrowOnLeft = petCenterX < bubbleCenterX;
        const int arrowY = std::max(bubbleY + 6,
            std::min(bubbleY + bubbleHeight - 6, petCenterY));
        if (arrowOnLeft) {
            dev::display.fillTriangle(bubbleX, arrowY - 5,
                bubbleX - arrowSize, arrowY,
                bubbleX, arrowY + 5, display::BLACK);
        } else {
            dev::display.fillTriangle(bubbleX + bubbleWidth, arrowY - 5,
                bubbleX + bubbleWidth + arrowSize, arrowY,
                bubbleX + bubbleWidth, arrowY + 5, display::BLACK);
        }

        for (size_t line = 0; line < lines.size(); ++line) {
            dev::display.setCursor(bubbleX + bubblePadding,
                bubbleY + bubblePadding + static_cast<int>(line) *
                    (fontHeight + lineSpacing) * textSize);
            dev::display.print(lines[line].c_str());
        }
    }
}

}