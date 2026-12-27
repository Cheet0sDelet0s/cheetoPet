#include "RockerUI.h"

#include "../../Instances.h"

//#include <algorithm>
#include <string>

namespace ui {

void RockerUI::update() {
    switch (animationStage_) {
        case AnimationStage::SlideIn:
            shouldDraw_ = true;
            x_ = slideX(animationProgress_);
            animationProgress_++;
            if (animationProgress_ >= kSlideSteps) {
                animationStage_ = AnimationStage::RevealText;
                animationProgress_ = 0;
                x_ = kShownX;
            }
            break;
        case AnimationStage::RevealText:
            revealText();
            animationProgress_++;
            if (animationProgress_ * kTextCharactersPerUpdate >= longestTextLength()) {
                animationProgress_ = 0;
                animationStage_ = AnimationStage::Wait;
            }
            break;
        case AnimationStage::Wait:
            animationProgress_++;
            if (animationProgress_ >= kWaitUpdates) {
                animationProgress_ = 0;
                animationStage_ = AnimationStage::HideText;
            }
            break;
        case AnimationStage::HideText:
            hideText();
            animationProgress_++;
            if (animationProgress_
                > (longestTextLength() + kTextCharactersPerUpdate - 1)
                    / kTextCharactersPerUpdate) {
                animationProgress_ = 0;
                animationStage_ = AnimationStage::SlideOut;
            }
            break;
        case AnimationStage::SlideOut:
            x_ = easedPosition(kShownX, kHiddenX, animationProgress_ + 1, kSlideSteps);
            animationProgress_++;
            if (animationProgress_ >= kSlideSteps) {
                animationProgress_ = 0;
                actualText_.upText = "";
                actualText_.clickText = "";
                actualText_.downText = "";
                x_ = kHiddenX;
                shouldDraw_ = false;
                if (shouldLoopThisFrame_) { animationStage_ = AnimationStage::SlideIn; shouldLoopThisFrame_ = false; }
                else animationStage_ = AnimationStage::StayHidden;
            }
            break;
        case AnimationStage::StayHidden:
            break;
    }
}

std::string::size_type RockerUI::longestTextLength() const {
    std::string::size_type longest = rockerText_.upText.length();
    if (rockerText_.clickText.length() > longest) longest = rockerText_.clickText.length();
    if (rockerText_.downText.length() > longest) longest = rockerText_.downText.length();
    return longest;
}

void RockerUI::revealText() {
    std::string::size_type characters =
        (static_cast<std::string::size_type>(animationProgress_) + 1)
        * kTextCharactersPerUpdate;

    actualText_.upText = rockerText_.upText.substr(0, std::min(characters, rockerText_.upText.length()));
    actualText_.clickText = rockerText_.clickText.substr(0, std::min(characters, rockerText_.clickText.length()));
    actualText_.downText = rockerText_.downText.substr(0, std::min(characters, rockerText_.downText.length()));
}

void RockerUI::hideText() {
    std::string::size_type characters =
        static_cast<std::string::size_type>(animationProgress_)
        * kTextCharactersPerUpdate;

    actualText_.upText = characters < rockerText_.upText.length()
        ? rockerText_.upText.substr(0, rockerText_.upText.length() - characters)
        : "";
    actualText_.clickText = characters < rockerText_.clickText.length()
        ? rockerText_.clickText.substr(0, rockerText_.clickText.length() - characters)
        : "";
    actualText_.downText = characters < rockerText_.downText.length()
        ? rockerText_.downText.substr(0, rockerText_.downText.length() - characters)
        : "";
}

int RockerUI::slideX(unsigned int progress) const {
    return easedOutPosition(kHiddenX, kShownX, progress + 1, kSlideSteps);
}

int RockerUI::easedPosition(int start, int end, unsigned int progress, unsigned int steps) const {
    const int distance = end - start;
    const long long numerator =
        static_cast<long long>(distance) * progress * progress;
    const int easedProgress =
        static_cast<int>(numerator / static_cast<long long>(steps * steps));
    return start + easedProgress;
}

int RockerUI::easedOutPosition(int start, int end, unsigned int progress, unsigned int steps) const {
    const int distance = end - start;
    const long long denominator = static_cast<long long>(steps) * steps;
    const long long easedProgress =
        (static_cast<long long>(2) * progress * steps - progress * progress) * distance
        / denominator;
    return start + static_cast<int>(easedProgress);
}

void RockerUI::draw() {
    if (shouldDraw_) {
        dev::display.drawBitmap(x_, y_, ROCKER);
        if (animationStage_ == AnimationStage::RevealText
            || animationStage_ == AnimationStage::Wait
            || animationStage_ == AnimationStage::HideText) {
            dev::display.setTextSize(1);
            dev::display.setTextColor(display::WHITE);

            const auto drawHint = [](const std::string& text, int textY) {
                if (text.empty()) {
                    return;
                }

                const int textX = 36;
                constexpr int padding = 2;
                const int textWidth = dev::display.textWidth(text.c_str());
                const int textHeight = dev::display.fontHeight();
                const int boxX = textX - padding - 1;
                const int boxY = textY - padding - 1;
                const int boxWidth = textWidth + (padding * 2) + 2;
                const int boxHeight = textHeight + (padding * 2) + 2;

                dev::display.fillRect(
                    boxX + 1,
                    boxY + 1,
                    boxWidth - 2,
                    boxHeight - 2,
                    display::GREY
                );
                dev::display.drawRect(boxX, boxY, boxWidth, boxHeight, display::BLACK);

                dev::display.setCursor(textX, textY);
                dev::display.print(text.c_str());
            };

            drawHint(actualText_.upText, y_ + 7);
            drawHint(actualText_.clickText, y_ + 22);
            drawHint(actualText_.downText, y_ + 38);
        }
    }
}

void RockerUI::reset() {
    animationProgress_ = 0;
    
    actualText_.upText = "";
    actualText_.clickText = "";
    actualText_.downText = "";
    if (animationStage_ != AnimationStage::StayHidden) {
        shouldLoopThisFrame_ = true;
        animationStage_ = AnimationStage::SlideOut;
    } else {
        animationStage_ = AnimationStage::SlideIn;
        x_ = kHiddenX;
        shouldDraw_ = false;
    }
    if (rockerText_.upText.empty() && rockerText_.clickText.empty() && rockerText_.downText.empty()) {
        animationStage_ = AnimationStage::StayHidden;
        x_ = kHiddenX;
        shouldDraw_ = false;
        shouldLoopThisFrame_ = false;
    }
}

void RockerUI::setText(RockerText text) {
    rockerText_ = text;
}

}
