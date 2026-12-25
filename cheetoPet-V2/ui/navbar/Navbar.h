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
    {
    0, {&PLAYER_ICON, "inventory + shop", 1},
        {&LOCATION_ICON, "go to plaza + games", 2},
        {&MISCELLANEOUS_ICON, "stats + settings", 3},
    },
    {
    1, {&BACK_ARROW, "back to home", 0},
        {&BOX_ICON, "view your stuff", 12},
        {&SHOPPING_ICON, "buy items", 13},
    }
};

class Navbar {
public:
    void update();
    void draw();

    void setMenu(int menu);

    int currentMenu;
private:
    void setAIcon(NavbarButton button);
    void setXIcon(NavbarButton button);
    void setBIcon(NavbarButton button);

    void useNavbarSet(NavbarSet set);

    NavbarButton aButton = {&MISSING_TEXTURE, "missing", 10};
    NavbarButton xButton = {&MISSING_TEXTURE, "missing", 20};
    NavbarButton bButton = {&MISSING_TEXTURE, "missing", 30};

    int aHoldTime_ = 0;
    int xHoldTime_ = 0;
    int bHoldTime_ = 0;

    int ay;
    int xy;
    int by;

    const int height_ = 30;
    const int holdTime_ = 50;
};

}