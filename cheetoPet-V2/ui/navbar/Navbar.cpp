#include "Navbar.h"

// #include "../../bitmaps/ui/navbar/NavbarA.h"
// #include "../../bitmaps/ui/navbar/NavbarX.h"
// #include "../../bitmaps/ui/navbar/NavbarB.h"
#include "../../bitmaps/ui/navbar/NavbarButton.h"

#include "../general/InventoryMenu.h"
#include "../general/ShopMenu.h"

#include <cstdint>

namespace ui {

InventoryMenu invMenu;
ShopMenu shopMenu;

void Navbar::drawHint(std::string* text, uint8_t color) {
    // genuinely just kill me
    dev::display.fillRoundRect(2, dev::display.height() - 77, dev::display.width() - 4, 33, 5, display::DARK_GREY);
    dev::display.drawThickRoundRect(2, dev::display.height() - 77, dev::display.width() - 4, 33, 5, 3, display::BLACK);
    dev::display.setCursor(7, dev::display.height() - 68);
    dev::display.setTextSize(2);
    dev::display.setTextColor(color);
    dev::display.print(text->c_str());
}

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

    uint8_t aCenter = 40;
    uint8_t xCenter = 120;
    uint8_t bCenter = 200;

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
        drawHint(hint, color);
    }

    // draw the grey boxes that make up the navbar
    dev::display.drawBitmap(2, ay, NAVBAR_BUTTON);
    dev::display.drawBitmap(81, xy, NAVBAR_BUTTON);
    dev::display.drawBitmap(161, by, NAVBAR_BUTTON);

    // dont draw the icons if they are nullptrs. for menus that have empty buttons n stuff
    if (aButton.icon != nullptr) dev::display.drawBitmap(aCenter - (aButton.icon->width), ay + 10, *aButton.icon, 2);
    if (xButton.icon != nullptr) dev::display.drawBitmap(xCenter - (xButton.icon->width), xy + 10, *xButton.icon, 2);
    if (bButton.icon != nullptr) dev::display.drawBitmap(bCenter - (bButton.icon->width), by + 10, *bButton.icon, 2);
}

void Navbar::updateSpecialCases(input::Button button, bool wasButtonPressed) {
    switch (currentMenu) {
        case 12:
        case 122:
            invMenu.update(button, wasButtonPressed);
            break;
        case 13:
        case 132:
            shopMenu.update(button, wasButtonPressed);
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
        case 13:
        case 132:
            shopMenu.draw(height_);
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