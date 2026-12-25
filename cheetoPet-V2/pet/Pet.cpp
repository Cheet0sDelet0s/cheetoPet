#include "Pet.h"

#include <algorithm>
#include <utility>
#include <vector>

namespace pet {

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
}

void Pet::setBehaviorRoot(const std::shared_ptr<behavior::Node>& behaviorRoot) {
    behaviorRoot_ = behaviorRoot;
}

behavior::Status Pet::tickBehaviorTree() {
    if (!behaviorRoot_) {
        return behavior::Status::Success;
    }
    return behaviorRoot_->tick();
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
}

void Pet::clearSpeechText() {
    speechText_.clear();
}

const std::string& Pet::speechText() const {
    return speechText_;
}

bool Pet::isMoving() const {
    return destX_ != petX_ || destY_ != petY_;
}

void Pet::getPosition(int& x, int& y) const {
    x = petX_;
    y = petY_;
}

SpeechBehavior::SpeechBehavior(Pet& pet)
    : pet_(pet) {}

IdleMoveBehavior::IdleMoveBehavior(Pet& pet)
    : pet_(pet) {}

HungrySpeechBehavior::HungrySpeechBehavior(
    Pet& pet,
    const std::shared_ptr<SpeechBehavior>& speechBehavior)
    : pet_(pet), speechBehavior_(speechBehavior) {}

void SpeechBehavior::requestSpeech(const std::string& text) {
    if (!speechRequested_) {
        requestedSpeech_ = text;
        speechRequested_ = true;
    }
}

bool SpeechBehavior::isSpeaking() const {
    return speechRemainingFrames_ > 0;
}

void SpeechBehavior::setNormalSpeechBlockedWhen(
    std::function<bool()> predicate) {
    normalSpeechBlockedWhen_ = std::move(predicate);
}

behavior::Status SpeechBehavior::tick() {
    if (speechRemainingFrames_ > 0) {
        --speechRemainingFrames_;
        if (speechRemainingFrames_ == 0) {
            pet_.clearSpeechText();
        }
        return behavior::Status::Running;
    }

    if (speechRequested_) {
        speechText_ = requestedSpeech_;
        requestedSpeech_.clear();
        speechRequested_ = false;
        speechRemainingFrames_ =
            std::max(1, static_cast<int>(speechText_.length() * 12));
        pet_.setSpeechText(speechText_);
        return behavior::Status::Running;
    }

    if (normalSpeechBlockedWhen_ && normalSpeechBlockedWhen_()) {
        return behavior::Status::Failure;
    }

    speechTimer_++;
    if (speechTimer_ >= speechCooldownFrames_) {
        speechText_ = speechLines[general::randint(0, speechLinesCount - 1)];
        speechTimer_ = 0;
        speechRemainingFrames_ = std::max(1, static_cast<int>(speechText_.length() * 12));
        pet_.setSpeechText(speechText_);
        return behavior::Status::Running;
    } else {
        return behavior::Status::Failure;
    }
}

behavior::Status HungrySpeechBehavior::tick() {
    succeededThisTick_ = false;

    if (pet_.petHunger >= 20) {
        return behavior::Status::Failure;
    }

    unsigned long currentMillis = dev::g.millis();
    if (nextRequestMillis_ != 0 && currentMillis < nextRequestMillis_) {
        succeededThisTick_ = true;
        return behavior::Status::Success;
    }

    if (!speechBehavior_->isSpeaking()) {
        std::string text = hungrySpeechLines[general::randint(0, hungrySpeechLinesCount - 1)];
        speechBehavior_->requestSpeech(text);
        nextRequestMillis_ = currentMillis + text.length() * 12;
    }
    succeededThisTick_ = true;
    return behavior::Status::Success;
}

bool HungrySpeechBehavior::succeededThisTick() const {
    return succeededThisTick_;
}

behavior::Status IdleMoveBehavior::tick() {
    if (pet_.isMoving()) {
        idleSinceMillis_ = 0;
        idleTimerInitialized_ = false;
        return behavior::Status::Failure;
    }

    unsigned long currentMillis = dev::g.millis();
    if (!idleTimerInitialized_) {
        idleSinceMillis_ = currentMillis;
        idleTimerInitialized_ = true;
    }

    if (currentMillis - idleSinceMillis_ < 1000) {
        return behavior::Status::Failure;
    }

    int currentX;
    int currentY;
    pet_.getPosition(currentX, currentY);

    int targetX = general::randint(0, dev::display.width() - 24);
    int targetY = general::randint(50, dev::display.height());
    // for (int attempts = 0; attempts < 8 &&
    //      targetX == currentX && targetY == currentY; ++attempts) {
    //     targetX = general::randint(0, dev::display.width());
    //     targetY = general::randint(0, dev::display.height());
    // }

    if (targetX == currentX && targetY == currentY) {
        targetX = currentX < dev::display.width() ? currentX + 1 : currentX - 1;
    }

    pet_.setMoveTarget(targetX, targetY);
    idleSinceMillis_ = 0;
    idleTimerInitialized_ = false;
    return behavior::Status::Success;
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