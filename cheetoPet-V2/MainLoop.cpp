#include "PlatformInstances.h"

namespace ml {

void mainLoop() {
    dev::buttons.update();
    while (!dev::buttons.wasReleased(input::Button::A)) {
        dev::buttons.update();
        dev::display.fillScreen(display::BROWN_GREY);
        
        if (!pet::pet.updateMovement()) {
            for (int i = 0; i < 50; i++) {
                dev::display.fillScreen(display::BROWN_GREY);
                pet::pet.drawPet();
                dev::display.present();
                pet::pet.updateMovement();
                dev::g.delay(50);
            }

            pet::pet.setMoveTarget(general::randint(40, 200), general::randint(40, 280));
        }

        pet::pet.drawPet();
        dev::display.present();
        dev::g.delay(2);
    }
}

}