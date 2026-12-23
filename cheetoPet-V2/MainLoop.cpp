#include "PlatformInstances.h"

#include "items/Item.h"
#include "bitmaps/items/furniture/Couch.h"

namespace ml {

void mainLoop() {
    dev::buttons.update();
    uint32_t previousFrameMillis = dev::g.millis();

    item::Item couch = {1, &COUCH, 10.00, false};
    item::PlacedItem couchPlaced;
    couchPlaced.x = 50;
    couchPlaced.y = 120;
    couchPlaced.item = couch;

    while (!dev::buttons.wasReleased(input::Button::A)) {
        dev::buttons.update();

        uint32_t currentMillis = dev::g.millis();
        if (currentMillis - previousFrameMillis >= 16) {
            previousFrameMillis = currentMillis;

            pet::pet.updatePet();

            dev::display.fillScreen(display::DARK_BROWN);
            couchPlaced.drawItem(2);
            pet::pet.drawPet();

            // ui
            dev::display.setCursor(5, 5);
            dev::display.print("HUN: ");
            dev::display.print(pet::pet.petHunger);

            dev::display.present();
        }
        dev::g.delay(2);
    }
}

}