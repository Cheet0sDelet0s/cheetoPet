#include "Navbar.h"

#include "../../bitmaps/ui/navbar/NavbarA.h"
#include "../../bitmaps/ui/navbar/NavbarX.h"
#include "../../bitmaps/ui/navbar/NavbarB.h"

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
}

}