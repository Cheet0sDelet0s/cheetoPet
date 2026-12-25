#include "Navbar.h"

#include "../../bitmaps/ui/navbar/NavbarA.h"
#include "../../bitmaps/ui/navbar/NavbarX.h"
#include "../../bitmaps/ui/navbar/NavbarB.h"

#include <cstdint>

namespace ui {

void Navbar::update() {
    ay = 278;
    xy = 278;
    by = 278;

    if (dev::buttons.isPressed(input::Button::A)) { ay = 280; aHoldTime_++; }
    else {
        if (aHoldTime_ != 0 && aHoldTime_ <= holdTime_) {
            setMenu(aButton.linkedMenu);
        }
        aHoldTime_ = 0;
    }

    if (dev::buttons.isPressed(input::Button::X)) { xy = 280; xHoldTime_++; }
    else {
        if (xHoldTime_ != 0 && xHoldTime_ <= holdTime_) {
            setMenu(xButton.linkedMenu);
        }
        xHoldTime_ = 0;
    }

    if (dev::buttons.isPressed(input::Button::B)) { by = 280; bHoldTime_++; }
    else {
        if (bHoldTime_ != 0 && bHoldTime_ <= holdTime_) {
            setMenu(bButton.linkedMenu);
        }
        bHoldTime_ = 0;
    }
}

void Navbar::draw() {
    uint8_t aCenter = 30;
    uint8_t xCenter = 110;
    uint8_t bCenter = 190;

    std::string* hint;
    uint8_t color;
    bool showHint = false;

    if (aHoldTime_ > holdTime_) {
       hint = &aButton.hint;
       showHint = true;
       color = 9;
    } else if (xHoldTime_ > holdTime_) {
        hint = &xButton.hint;
        showHint = true;
        color = 18;
    } else if (bHoldTime_ > holdTime_) {
        hint = &bButton.hint;
        showHint = true;
        color = 27;
    }

    if (showHint) {
        dev::display.fillRoundRect(2, dev::display.height() - 77, dev::display.width() - 4, 33, 5, display::DARK_GREY);
        dev::display.drawRoundRect(2, dev::display.height() - 77, dev::display.width() - 4, 33, 5, display::BLACK);
        dev::display.drawRoundRect(3, dev::display.height() - 76, dev::display.width() - 6, 31, 4, display::BLACK);
        dev::display.drawRoundRect(4, dev::display.height() - 75, dev::display.width() - 8, 29, 2, display::BLACK);
        dev::display.setCursor(7, dev::display.height() - 68);
        dev::display.setTextSize(2);
        dev::display.setTextColor(color);
        dev::display.print(hint->c_str());
    }

    dev::display.drawBitmap(2, ay, NAVBARA);
    dev::display.drawBitmap(81, xy, NAVBARX);
    dev::display.drawBitmap(161, by, NAVBARB);

    

    dev::display.drawBitmap(aCenter - (aButton.icon->width / 2), ay + 5, *aButton.icon, 3);
    dev::display.drawBitmap(xCenter - (xButton.icon->width / 2), xy + 5, *xButton.icon, 3);
    dev::display.drawBitmap(bCenter - (bButton.icon->width / 2), by + 5, *bButton.icon, 3);
}

void Navbar::setAIcon(NavbarButton button) {
    aButton = button;
}

void Navbar::setXIcon(NavbarButton button) {
    xButton = button;
}

void Navbar::setBIcon(NavbarButton button) {
    bButton = button;
}

void Navbar::useNavbarSet(NavbarSet set) {
    setAIcon(set.a);
    setXIcon(set.x);
    setBIcon(set.b);
}

void Navbar::setMenu(int menu) {
    for (NavbarSet set : navMenus) {
        if (set.id == menu) {
            useNavbarSet(set);
        }
    }
    currentMenu = menu;
}

}