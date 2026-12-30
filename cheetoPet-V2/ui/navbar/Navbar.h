#pragma once

#include "../../drivers/display/Display.h"
#include "../../drivers/input/Input.h"
#include "../rocker/RockerUI.h"

#include "../../bitmaps/misc/debug/MissingTexture.h"

// icons
#include "../../bitmaps/ui/icons/BackArrow.h"
#include "../../bitmaps/ui/icons/PlayerIcon.h"
#include "../../bitmaps/ui/icons/LocationIcon.h"
#include "../../bitmaps/ui/icons/MiscellaneousIcon.h"
#include "../../bitmaps/ui/icons/BoxIcon.h"
#include "../../bitmaps/ui/icons/ShoppingIcon.h"
#include "../../bitmaps/ui/icons/PlaceIcon.h"
#include "../../bitmaps/ui/icons/Tick.h"
#include "../../bitmaps/ui/icons/Cross.h"
#include "../../bitmaps/ui/icons/MoneyIcon.h"
#include "../../bitmaps/ui/icons/LeftArrow.h"
#include "../../bitmaps/ui/icons/RightArrow.h"
#include "../../bitmaps/ui/icons/Pencil.h"

#include <string>

namespace ui { // navbar

struct NavbarButton {
    const display::Bitmap* icon;
    std::string hint;
    int linkedMenu;
};

// struct RockerText {
//     std::string upText, clickText, downText;
// };

struct NavbarSet {
    int id;
    NavbarButton a, x, b;
    RockerText rockText;
};

inline NavbarSet navMenus[] = {
    {   // home
    0, {&PLAYER_ICON, "inventory + shop", 1},
        {&LOCATION_ICON, "go to plaza + games", 2},
        {&MISCELLANEOUS_ICON, "stats + settings", 3},
        {"pet", "", "home"}
    },
    {   // home -> player menu
    1, {&BACK_ARROW, "back to home", 0},
        {&BOX_ICON, "view your stuff", 12},
        {&PENCIL_ICON, "pick up items", 13},
        {"pet", "", "home"}
    },
    {   // plaza
    2, {&LEFT_ARROW, "enter left building", 2},
        {nullptr, "", 2},
        {&RIGHT_ARROW, "enter right building", 2},
        {"walk up", "", "walk down"}
    },
    {   // inventory
    12, {&BACK_ARROW, "exit inventory", 1},
        {&PLACE_ICON, "place selected item", 122},
        {&MONEY_ICON, "sell selected item", 12},
        {"up", "", "down"}
    },
    {
    13, {&BACK_ARROW, "stop editing", 1},
        {&TICK, "pick up selected item", 13},
        {nullptr, "", 13},
        {"previous item", "", "next item"}
    },
    {   // object placement
    122, {&LEFT_ARROW, "move object left", 122},
         {&TICK, "confirm placement", 122},
         {&RIGHT_ARROW, "move object right", 122},
         {"move up", "grid size", "move down"}
    },
    {   // sell confirm
    123, {&TICK, "confirm sell", 12},
         {nullptr, "", 123},
         {&CROSS, "cancel sell", 12},
         {"", "", ""}
    },

    {   // -- normal food shop
    20, {&BACK_ARROW, "exit shop", 2},
        {&MONEY_ICON, "buy selected item", 202},
        {nullptr, "", 20},
        {"up", "", "down"}
    }, 
    {   // buy confirm
    202, {&TICK, "confirm buy", 202},
         {nullptr, "", 202},
         {&CROSS, "cancel buy", 202},
         {"", "", ""}
    },
    {   // -- furniture shop
    21, {&BACK_ARROW, "exit shop", 2},
        {&MONEY_ICON, "buy selected item", 212},
        {nullptr, "", 21},
        {"up", "", "down"}
    }, 
    {   // buy confirm
    212, {&TICK, "confirm buy", 212},
         {nullptr, "", 212},
         {&CROSS, "cancel buy", 212},
         {"", "", ""}
    }
};

class Navbar {
public:
    Navbar();

    void update();
    void draw();

    void setMenu(int menu);

    void drawHint(std::string* text, uint8_t color);

    int currentMenu;
private:
    enum class NavbarAnimationStage {
        Idle,
        SlideDown,
        SlideUp
    };

    NavbarSet navSet_;
    void useNavbarSet(NavbarSet set);

    void updateSpecialCases(
        input::Button button,
        bool wasButtonPressed,
        int previousMenu
    );
    void drawSpecialCases();
    bool buttonsDiffer(const NavbarSet& first, const NavbarSet& second) const;
    void advanceNavbarAnimation();
    bool isNavbarAnimating() const;

    NavbarButton aButton = {&MISSING_TEXTURE, "missing", 10};
    NavbarButton xButton = {&MISSING_TEXTURE, "missing", 20};
    NavbarButton bButton = {&MISSING_TEXTURE, "missing", 30};

    RockerText lastRockText;

    int aHoldTime_ = 0;
    int xHoldTime_ = 0;
    int bHoldTime_ = 0;

    int ay;
    int xy;
    int by;

    NavbarSet pendingNavSet_ = navMenus[0];
    NavbarAnimationStage navbarAnimationStage_ = NavbarAnimationStage::Idle;
    unsigned int navbarAnimationProgress_ = 0;
    static constexpr unsigned int kNavbarSlideSteps = 10;
    static constexpr int kNavbarShownY = 278;
    static constexpr int kNavbarHiddenY = 320;

    const int height_ = 44;
    const int holdTime_ = 50;
};

}