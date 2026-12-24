#include "Instances.h"
#include "items/Item.h"

#include "bitmaps/ui/icons/PlayerIcon.h"

namespace ml {

void mainLoop() {
    dev::buttons.update();
    uint32_t previousFrameMillis = dev::g.millis();

    item::PlacedItem couchPlaced;
    couchPlaced.id = 0;
    couchPlaced.x = 30;
    couchPlaced.y = 150;

    ui::navbar.setAIcon(&PLAYER_ICON, "inventory, shopping");
    ui::navbar.setXIcon(&PLAYER_ICON, "inventory, shopping");
    ui::navbar.setBIcon(&PLAYER_ICON, "inventory, shopping");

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
    
            ui::navbar.draw();

            dev::display.present();
        }
        dev::g.delay(2);
    }
}

}