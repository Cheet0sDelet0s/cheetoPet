#include "Navbar.h"

#include "../../bitmaps/ui/navbar/NavbarButton.h"

#include "../general/InventoryMenu.h"
#include "../general/ShopMenu.h"
#include "../general/EditMenu.h"
#include "../pet/PetStatus.h"
#include "../plaza/Plaza.h"

#include <cstdint>

namespace ui {

InventoryMenu invMenu;
ShopMenu shopMenu;
EditMenu editMenu;
PetStatus petStatus;
Plaza plaza;
RockerUI rockUI;

Navbar::Navbar() {
    navSet_ = navMenus[0];
    currentMenu = navMenus[0].id;
    navSet_.rockText = navMenus[0].rockText;
}

void Navbar::drawHint(std::string* text, uint8_t color) {
    // genuinely just kill me
    dev::display.fillRoundRect(2, dev::display.height() - 77, dev::display.width() - 4, 33, 5, display::DARK_GREY);
    dev::display.drawThiccRoundRect(2, dev::display.height() - 77, dev::display.width() - 4, 33, 5, 3, display::BLACK);
    dev::display.setCursor(7, dev::display.height() - 68);
    dev::display.setTextSize(2);
    dev::display.setTextColor(color);
    dev::display.print(text->c_str());
}

void Navbar::update() {
    if (!isNavbarAnimating()) {
        ay = kNavbarShownY;
        xy = kNavbarShownY;
        by = kNavbarShownY;
    }

    input::Button pressedButton;
    bool wasButtonPressed = false;
    const int previousMenu = currentMenu;
    lastRockText = navSet_.rockText;

    // this is ass
    if (dev::buttons.isPressed(input::Button::A)) { if (!isNavbarAnimating()) ay = 280; aHoldTime_++; }
    else {
        if (aHoldTime_ != 0 && aHoldTime_ <= holdTime_) {
            setMenu(navSet_.a.linkedMenu);
            pressedButton = input::Button::A;
            wasButtonPressed = true;
        }
        aHoldTime_ = 0;
    }

    if (dev::buttons.isPressed(input::Button::X)) { if (!isNavbarAnimating()) xy = 280; xHoldTime_++; }
    else {
        if (xHoldTime_ != 0 && xHoldTime_ <= holdTime_) {
            setMenu(navSet_.x.linkedMenu);
            pressedButton = input::Button::X;
            wasButtonPressed = true;
        }
        xHoldTime_ = 0;
    }

    if (dev::buttons.isPressed(input::Button::B)) { if (!isNavbarAnimating()) by = 280; bHoldTime_++; }
    else {
        if (bHoldTime_ != 0 && bHoldTime_ <= holdTime_) {
            setMenu(navSet_.b.linkedMenu);
            pressedButton = input::Button::B;
            wasButtonPressed = true;
        }
        bHoldTime_ = 0;
    }

    updateSpecialCases(pressedButton, wasButtonPressed, previousMenu);

    advanceNavbarAnimation();

    if (navSet_.rockText.upText != lastRockText.upText // aaaaah this is silly. Too bad!
        || navSet_.rockText.clickText != lastRockText.clickText
        || navSet_.rockText.downText != lastRockText.downText
    ) { // if the rocker text has changed, show the new one to the user
        rockUI.setText(navSet_.rockText);
        rockUI.reset();
    }

    rockUI.update();
}

void Navbar::draw() {
    petStatus.draw(); // lol draw first cuz why not

    drawSpecialCases(); // draw special cases BEFORE navbar so stuff like hints draw over

    uint8_t aCenter = 40;
    uint8_t xCenter = 120;
    uint8_t bCenter = 200;

    std::string* hint;
    uint8_t color;
    bool showHint = false;

    // this also kinda sucks, Too bad!
    if (aHoldTime_ > holdTime_) {
       hint = &navSet_.a.hint;
       showHint = true;
       color = 9;
    } else if (xHoldTime_ > holdTime_) {
        hint = &navSet_.x.hint;
        showHint = true;
        color = 18;
    } else if (bHoldTime_ > holdTime_) {
        hint = &navSet_.b.hint;
        showHint = true;
        color = 27;
    }

    if (showHint) {
        drawHint(hint, color);
    }

    // draw the grey boxes that make up the navbar
    dev::display.drawBitmap(2, ay, NAVBAR_BUTTON);
    dev::display.drawBitmap(82, xy, NAVBAR_BUTTON);
    dev::display.drawBitmap(162, by, NAVBAR_BUTTON);

    // dont draw the icons if they are nullptrs. for menus that have empty buttons n stuff
    if (navSet_.a.icon != nullptr) dev::display.drawBitmap(aCenter - (navSet_.a.icon->width), ay + 10, *navSet_.a.icon, 2);
    if (navSet_.x.icon != nullptr) dev::display.drawBitmap(xCenter - (navSet_.x.icon->width), xy + 10, *navSet_.x.icon, 2);
    if (navSet_.b.icon != nullptr) dev::display.drawBitmap(bCenter - (navSet_.b.icon->width), by + 10, *navSet_.b.icon, 2);

    rockUI.draw();
}

void Navbar::updateSpecialCases(
    input::Button button,
    bool wasButtonPressed,
    int previousMenu
) { // update extra menus eg inventory, shop
    switch (currentMenu) {
        case 12: // inventory
        case 122: // inventory placement
            invMenu.update(button, wasButtonPressed);
            break;
        case 13: // edit menu
            editMenu.update(button, wasButtonPressed);
            break;
        case 20: // normal food shop
        case 202:
            shopMenu.update(button, wasButtonPressed, item::FOOD);
            break;
        case 21: // furniture shop
        case 212:
            shopMenu.update(button, wasButtonPressed, item::FURNITURE);
            break;
        case 2: // plaza
            if (previousMenu == 2) {
                plaza.update(button, wasButtonPressed);
            }
            break;
    }
}

void Navbar::drawSpecialCases() {
    switch (currentMenu) {
        case 12: // draw the inventory menu for when it is normally open and when the user is confirming a sell
        case 123: // AND when placing items
        case 122: // case go brrr
            invMenu.draw(height_);
            break;
        case 13: // edit menu
            editMenu.draw();
            break;
        case 20: // normal food shop
        case 202:
            plaza.draw();
            shopMenu.draw(height_, item::FOOD);
            break;
        case 21: // normal food shop
        case 212:
            plaza.draw();
            shopMenu.draw(height_, item::FURNITURE);
            break;
        case 2: // plaza
            plaza.draw();
            break;
    }
}

void Navbar::useNavbarSet(NavbarSet set) {
    navSet_ = set;
}

bool Navbar::buttonsDiffer(const NavbarSet& first, const NavbarSet& second) const {
    const NavbarButton* firstButtons[] = {&first.a, &first.x, &first.b};
    const NavbarButton* secondButtons[] = {&second.a, &second.x, &second.b};

    for (uint8_t i = 0; i < 3; i++) {
        if (firstButtons[i]->icon != secondButtons[i]->icon
            || firstButtons[i]->hint != secondButtons[i]->hint
            || firstButtons[i]->linkedMenu != secondButtons[i]->linkedMenu) {
            return true;
        }
    }
    return false;
}

bool Navbar::isNavbarAnimating() const {
    return navbarAnimationStage_ != NavbarAnimationStage::Idle;
}

void Navbar::advanceNavbarAnimation() {
    if (navbarAnimationStage_ == NavbarAnimationStage::Idle) {
        return;
    }

    const unsigned int progress = navbarAnimationProgress_ + 1;
    const long long denominator =
        static_cast<long long>(kNavbarSlideSteps) * kNavbarSlideSteps;

    if (navbarAnimationStage_ == NavbarAnimationStage::SlideDown) {
        const long long easedProgress =
            progress * progress * (kNavbarHiddenY - kNavbarShownY) / denominator;
        ay = xy = by = kNavbarShownY + static_cast<int>(easedProgress);

        if (progress >= kNavbarSlideSteps) {
            useNavbarSet(pendingNavSet_);
            ay = xy = by = kNavbarHiddenY;
            navbarAnimationStage_ = NavbarAnimationStage::SlideUp;
            navbarAnimationProgress_ = 0;
        } else {
            navbarAnimationProgress_ = progress;
        }
        return;
    }

    const long long easedProgress =
        (static_cast<long long>(2) * progress * kNavbarSlideSteps - progress * progress)
        * (kNavbarShownY - kNavbarHiddenY) / denominator;
    ay = xy = by = kNavbarHiddenY + static_cast<int>(easedProgress);

    if (progress >= kNavbarSlideSteps) {
        ay = xy = by = kNavbarShownY;
        navbarAnimationProgress_ = 0;
        navbarAnimationStage_ = NavbarAnimationStage::Idle;
    } else {
        navbarAnimationProgress_ = progress;
    }
}

void Navbar::setMenu(int menu) {
    dev::debug.println(menu);
    bool failed = true;
    NavbarSet foundSet = navMenus[0];
    for (NavbarSet set : navMenus) {
        if (set.id == menu) {
            foundSet = set;
            failed = false;
            break;
        }
    } // hopefully it doesnt fail. Too bad!

    if (failed) {
        dev::debug.println("failed to find a menu!");
        return;
    }

    if (isNavbarAnimating() && menu == currentMenu) {
        return;
    }

    currentMenu = menu;

    if (buttonsDiffer(navSet_, foundSet)) {
        pendingNavSet_ = foundSet;
        ay = xy = by = kNavbarShownY;
        navbarAnimationProgress_ = 0;
        navbarAnimationStage_ = NavbarAnimationStage::SlideDown;
    } else {
        useNavbarSet(foundSet);
        ay = xy = by = kNavbarShownY;
        navbarAnimationProgress_ = 0;
        navbarAnimationStage_ = NavbarAnimationStage::Idle;
    }
}

}