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
            
            ui::navbar.update();
            ui::navbar.draw();

            dev::supervisor.update();

            dev::display.present();
        }
        dev::g.delay(2);
    }
}

}