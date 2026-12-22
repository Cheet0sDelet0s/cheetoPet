#include "PlatformInstances.h"

namespace ml {

void mainLoop() {
    dev::buttons.update();
    while (!dev::buttons.wasReleased(input::Button::A)) {
        dev::buttons.update();
        pet::pet.updatePet();

        dev::display.fillScreen(display::DARK_BROWN);
        pet::pet.drawPet();
        dev::display.present();
        dev::g.delay(2);
    }
}

}