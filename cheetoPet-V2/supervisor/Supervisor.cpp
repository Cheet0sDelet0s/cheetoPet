#include "Supervisor.h"

namespace dev {

void Supervisor::handleSleep() { // blocks entire program
    // draw screen
    for (int i = 0; i > -255; i -= 10) {
        display.setSoftBrightness(i);
        display.present();
        g.delay(5);
    }
    display.setSoftBrightness(-255);
    display.present();

    // put peripherals in sleep mode

    buttons.update();
    while (buttons.isPressed(input::Button::Power)) {
        buttons.update();
        g.delay(10);
    }

    // go to sleep
    g.lightSleep();
    buttons.update();
    while (buttons.isPressed(input::Button::Power)) {
        buttons.update();
        g.delay(10);
    }

    // take peripherals out of sleep mode

    for (int i = -255; i < 0; i += 10) {
        display.setSoftBrightness(i);
        display.present();
        g.delay(5);
    }
    display.setSoftBrightness(0);
    display.present();
}

void Supervisor::update() {
    if (buttons.wasReleased(input::Button::Power)) {
        handleSleep();
    }

    if (buttons.wasReleased(input::Button::KillBat)) { // for debug
        bat.triggerKillBat();
        debug.println("KILLING BAT");
    }

    if (bat.getActualPercentage() < 5.01f) { // battery too low - shutdown
        // save game here
        display.fillScreen(display::BLACK);
        display.setTextSize(2);
        display.setTextColor(display::WHITE);
        display.drawCenteredText("low battery!", 50);
        display.present();
        g.delay(2000);
        display.fillScreen(display::BLACK);
        display.present();
        g.deepSleep();
        // program will never continue from here (unless running on pc lol)
    }
}

}