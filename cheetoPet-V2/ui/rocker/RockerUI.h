/*
    RockerUI.h + RockerUI.cpp
        ui popup for showing the user what the rocker does at a specific time

        originally written by me, rewritten by copilot
*/

#pragma once

#include "../../bitmaps/ui/rocker/Rocker.h"

#include <string>

namespace ui {

struct RockerText { // contains the 3 hints for the rocker
    std::string upText, clickText, downText;
};

class RockerUI { // renders the rocker hint ui
public:
    void update();
    void draw();
    void reset();
    void setText(RockerText text);
private:
    enum class AnimationStage {
        SlideIn,
        RevealText,
        Wait,
        HideText,
        SlideOut,
        StayHidden
    };

    static constexpr int kHiddenX = -30;
    static constexpr int kShownX = 0;
    static constexpr unsigned int kSlideSteps = 10;
    static constexpr unsigned int kTextCharactersPerUpdate = 1;
    static constexpr unsigned int kWaitUpdates = 40;

    RockerText rockerText_;
    RockerText actualText_;

    std::string::size_type longestTextLength() const;
    void revealText();
    void hideText();
    int slideX(unsigned int progress) const;
    int easedPosition(int start, int end, unsigned int progress, unsigned int steps) const;
    int easedOutPosition(int start, int end, unsigned int progress, unsigned int steps) const;

    unsigned int animationProgress_ = 0;
    AnimationStage animationStage_ = AnimationStage::SlideIn;
    bool shouldDraw_ = false;
    bool shouldLoopThisFrame_ = false;
    
    int x_ = kHiddenX;
    int y_ = 218;
};

}