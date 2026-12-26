#pragma once

#include "../../Instances.h"
#include "../../drivers/display/Display.h"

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

#include <string>

namespace ui { // navbar

struct NavbarButton {
    const display::Bitmap* icon;
    std::string hint;
    int linkedMenu;
};

struct NavbarSet {
    int id;
    NavbarButton a, x, b;
};

inline NavbarSet navMenus[] = {
    {   // home
    0, {&PLAYER_ICON, "inventory + shop", 1},
        {&LOCATION_ICON, "go to plaza + games", 2},
        {&MISCELLANEOUS_ICON, "stats + settings", 3},
    },
    {   // home -> player menu
    1, {&BACK_ARROW, "back to home", 0},
        {&BOX_ICON, "view your stuff", 12},
        {&SHOPPING_ICON, "buy items", 13},
    },
    {   // inventory
    12, {&BACK_ARROW, "exit inventory", 1},
        {&PLACE_ICON, "place selected item", 122},
        {&MONEY_ICON, "sell selected item", 12},
    },
    {   // shop
    13, {&BACK_ARROW, "exit shop", 1},
        {&MONEY_ICON, "buy selected item", 132},
        {nullptr, "", 13},
    },
    {   // object placement
    122, {&LEFT_ARROW, "move object left", 122},
         {&TICK, "confirm placement", 122},
         {&RIGHT_ARROW, "move object right", 122},
    },
    {   // sell confirm
    123, {&TICK, "confirm sell", 12},
         {nullptr, "", 123},
         {&CROSS, "cancel sell", 12},
    },
    {   // buy confirm
    132, {&TICK, "confirm buy", 132},
         {nullptr, "", 132},
         {&CROSS, "cancel buy", 132},
    }
};

class Navbar {
public:
    void update();
    void draw();

    void setMenu(int menu);

    void drawHint(std::string* text, uint8_t color);

    int currentMenu;
private:
    void setAIcon(NavbarButton button);
    void setXIcon(NavbarButton button);
    void setBIcon(NavbarButton button);

    void useNavbarSet(NavbarSet set);

    void updateSpecialCases(input::Button button, bool wasButtonPressed);
    void drawSpecialCases();

    NavbarButton aButton = {&MISSING_TEXTURE, "missing", 10};
    NavbarButton xButton = {&MISSING_TEXTURE, "missing", 20};
    NavbarButton bButton = {&MISSING_TEXTURE, "missing", 30};

    int aHoldTime_ = 0;
    int xHoldTime_ = 0;
    int bHoldTime_ = 0;

    int ay;
    int xy;
    int by;

    const int height_ = 44;
    const int holdTime_ = 50;
};

}