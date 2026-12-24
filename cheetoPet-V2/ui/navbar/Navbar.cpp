#include "Navbar.h"

#include "../../bitmaps/ui/navbar/NavbarA.h"
#include "../../bitmaps/ui/navbar/NavbarX.h"
#include "../../bitmaps/ui/navbar/NavbarB.h"

#include <cstdint>

namespace ui {

void Navbar::draw() {
    int ay = 278;
    int xy = 278;
    int by = 278;

    if (dev::buttons.isPressed(input::Button::A)) ay = 280;
    if (dev::buttons.isPressed(input::Button::X)) xy = 280;
    if (dev::buttons.isPressed(input::Button::B)) by = 280;

    dev::display.drawBitmap(2, ay, NAVBARA);
    dev::display.drawBitmap(81, xy, NAVBARX);
    dev::display.drawBitmap(161, by, NAVBARB);

    uint8_t aCenter = 30;
    uint8_t xCenter = 110;
    uint8_t bCenter = 190;

    dev::display.drawBitmap(aCenter - (aIcon_->width / 2), ay + 5, *aIcon_, 3);
    dev::display.drawBitmap(xCenter - (xIcon_->width / 2), xy + 5, *xIcon_, 3);
    dev::display.drawBitmap(bCenter - (bIcon_->width / 2), by + 5, *bIcon_, 3);
}

void Navbar::setAIcon(const display::Bitmap* icon, std::string hint) {
    aIcon_ = const_cast<display::Bitmap *>(icon);
    aHint_ = hint;
}

void Navbar::setXIcon(const display::Bitmap* icon, std::string hint) {
    xIcon_ = const_cast<display::Bitmap *>(icon);
    xHint_ = hint;
}

void Navbar::setBIcon(const display::Bitmap* icon, std::string hint) {
    bIcon_ = const_cast<display::Bitmap *>(icon);
    bHint_ = hint;
}

}