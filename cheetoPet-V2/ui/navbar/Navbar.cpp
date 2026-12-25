#include "Navbar.h"

#include "../../bitmaps/ui/navbar/NavbarA.h"
#include "../../bitmaps/ui/navbar/NavbarX.h"
#include "../../bitmaps/ui/navbar/NavbarB.h"

#include "../general/InventoryMenu.h"

#include <cstdint>

namespace ui {

InventoryMenu invMenu;

void Navbar::update() {
    ay = 278;
    xy = 278;
    by = 278;

    input::Button pressedButton;
    bool wasButtonPressed = false;

    if (dev::buttons.isPressed(input::Button::A)) { ay = 280; aHoldTime_++; }
    else {
        if (aHoldTime_ != 0 && aHoldTime_ <= holdTime_) {
            setMenu(aButton.linkedMenu);
            pressedButton = input::Button::A;
            wasButtonPressed = true;
        }
        aHoldTime_ = 0;
    }

    if (dev::buttons.isPressed(input::Button::X)) { xy = 280; xHoldTime_++; }
    else {
        if (xHoldTime_ != 0 && xHoldTime_ <= holdTime_) {
            setMenu(xButton.linkedMenu);
            pressedButton = input::Button::X;
            wasButtonPressed = true;
        }
        xHoldTime_ = 0;
    }

    if (dev::buttons.isPressed(input::Button::B)) { by = 280; bHoldTime_++; }
    else {
        if (bHoldTime_ != 0 && bHoldTime_ <= holdTime_) {
            setMenu(bButton.linkedMenu);
            pressedButton = input::Button::B;
            wasButtonPressed = true;
        }
        bHoldTime_ = 0;
    }

    updateSpecialCases(pressedButton, wasButtonPressed);
}

void Navbar::draw() {
    drawSpecialCases(); // draw special cases BEFORE navbar so stuff like hints draw over

    uint8_t aCenter = 30;
    uint8_t xCenter = 110;
    uint8_t bCenter = 190;

    std::string* hint;
    uint8_t color;
    bool showHint = false;

    // this is the works of a lobotomised individual. Too bad!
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
        // genuinely just kill me
        dev::display.fillRoundRect(2, dev::display.height() - 77, dev::display.width() - 4, 33, 5, display::DARK_GREY);
        // dev::display.drawRoundRect(2, dev::display.height() - 77, dev::display.width() - 4, 33, 5, display::BLACK);
        // dev::display.drawRoundRect(3, dev::display.height() - 76, dev::display.width() - 6, 31, 4, display::BLACK);
        // dev::display.drawRoundRect(4, dev::display.height() - 75, dev::display.width() - 8, 29, 2, display::BLACK);
        dev::display.drawThickRoundRect(2, dev::display.height() - 77, dev::display.width() - 4, 33, 5, 3, display::BLACK);
        dev::display.setCursor(7, dev::display.height() - 68);
        dev::display.setTextSize(2);
        dev::display.setTextColor(color);
        dev::display.print(hint->c_str());
        // i feel like that one valve developer saying "hopefully they'll never let me write UI code again"
        // except i HAVE to write the ui code. :sad:
    }

    // draw the grey boxes that make up the navbar
    dev::display.drawBitmap(2, ay, NAVBARA);
    dev::display.drawBitmap(81, xy, NAVBARX);
    dev::display.drawBitmap(161, by, NAVBARB);

    // dont draw the icons if they are nullptrs. for menus that have empty buttons n stuff
    if (aButton.icon != nullptr) dev::display.drawBitmap(aCenter - (aButton.icon->width / 2), ay + 5, *aButton.icon, 3);
    if (xButton.icon != nullptr) dev::display.drawBitmap(xCenter - (xButton.icon->width / 2), xy + 5, *xButton.icon, 3);
    if (bButton.icon != nullptr) dev::display.drawBitmap(bCenter - (bButton.icon->width / 2), by + 5, *bButton.icon, 3);
}

void Navbar::updateSpecialCases(input::Button button, bool wasButtonPressed) {
    switch (currentMenu) {
        case 12:
        case 122:
            invMenu.update(button, wasButtonPressed);
            break;
    }
}

void Navbar::drawSpecialCases() {
    switch (currentMenu) {
        case 12: // draw the inventory menu for when it is normally open and when the user is confirming a sell
        case 123: // AND when placing items
        case 122:
            invMenu.draw(height_);
            break;
    }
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
    bool failed = true;
    for (NavbarSet set : navMenus) {
        if (set.id == menu) {
            useNavbarSet(set);
            failed = false;
        }
    } /* if this loop fails to find the menu we are kind of fucked,
    however it should never fail as long as im not an absolute moron
    elsewhere in the code. Too bad! ill put a debug thing here just in case
    */
    
    if (failed) dev::debug.println("failed to find a menu!");

    currentMenu = menu;
}

}