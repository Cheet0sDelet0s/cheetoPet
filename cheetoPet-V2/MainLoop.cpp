#include "Instances.h"
#include "items/Item.h"

#include "bitmaps/ui/icons/PlayerIcon.h"

namespace ml {

void mainLoop() {
    dev::buttons.update();
    uint32_t previousFrameMillis = dev::g.millis();
    ui::navbar.setMenu(0);
    while (dev::display.processEvents()) {
        uint32_t currentMillis = dev::g.millis();
        if (currentMillis - previousFrameMillis >= 16) {
            previousFrameMillis = currentMillis;
            dev::buttons.update();

            pet::pet.updatePet();

            dev::display.fillScreen(display::DARK_BROWN);

            if (
                !(ui::navbar.currentMenu == 2 // if we are in the plaza
                || (ui::navbar.currentMenu >= 20 && ui::navbar.currentMenu <= 29)
                || (ui::navbar.currentMenu >= 200 && ui::navbar.currentMenu <= 299)
            )) { 
                player::player.drawBehindItems(); // dont draw house or pet
                pet::pet.drawPet();
                player::player.drawInfrontItems();
            }

            // ui
            // dev::display.setTextColor(display::BLACK);
            // dev::display.setTextSize(1);
            // dev::display.setCursor(5, 5);
            // dev::display.print("HUN: ");
            // dev::display.print(pet::pet.petHunger);
            // dev::display.setCursor(5, 12);
            // dev::display.print("$");
            // dev::display.print(player::player.money);
            
            ui::navbar.update();
            ui::navbar.draw();

            dev::display.present();
        }
        dev::g.delay(2);
    }
}

}