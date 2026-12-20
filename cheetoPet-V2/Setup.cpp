#include "drivers/Platform.h"
#include "ui/Ui.h"
#include "ui/Menu.h"

#include "drivers/display/fonts/Font5x7.h"

#include "bitmaps/Welcome.h"
#include "bitmaps/ContinueButton.h"

#include <algorithm>

using namespace display;

int main() {
    platform::Debug debug;

    debug.begin();
    debug.println("debug initialised!");

    platform::RTC clock;
    platform::Battery bat;
    platform::IMU imu;
    platform::Audio audio;
    platform::Display display;
    platform::Input buttons;
    platform::General g;

    ui::Ui ui(
        display,
        buttons
    );

    if (!display.begin()) {
        debug.println("failed to initialise audio");
        return 1;
    }
    display.setSoftBrightness(0);
    display.fillScreen(BLACK); 

    display.setFont(fonts::Font5x7);
    display.setTextColor(WHITE);
    display.setTextSize(1);

    display.setCursor(10, 10);
    display.println("booting...");
    display.present();
    display.setCursor(10, 40);
    
    if (!buttons.begin()) {
        debug.println("failed to initialise input");
        return 1;
    }

    display.print("1");
    display.present();

    if (!clock.begin()) {
        debug.println("failed to initialise clock");
        return 1;
    }

    display.print("2");
    display.present();

    if (!bat.begin()) {
        debug.println("failed to initialise battery");
        return 1;
    }

    display.print("3");
    display.present();

    if (!imu.begin()) {
        debug.println("failed to initialise imu");
        return 1;
    }

    display.print("4");
    display.present();
    
    if (!audio.begin()) {
        debug.println("failed to initialise audio");
        return 1;
    }

    display.print("5");
    display.present();

    auto internalStorage =
        platform::createInternalStorage();

    auto cartridgeStorage =
        platform::createCartridgeStorage();

    if (!internalStorage.begin()) {
        debug.println("failed to initialise internal EEPROM");
        return 1;
    }

    display.print("6");
    display.present();
    
    if (!cartridgeStorage.begin()) {
        debug.println("failed to initialise cartridge EEPROM");
        return 1;
    }

    display.print("7!");
    display.present();
    g.delay(100);

    buttons.update();

    while (!buttons.wasReleased(input::Button::A)) {
        buttons.update();

        display.fillScreen(BLACK);
        display.drawBitmap(0, 0, WELCOME);
        display.present();

        g.delay(50);
    }

    for (int bright = 256; bright > 0; bright -= 2) {
        display.setSoftBrightness(bright);
        display.drawBitmap(0, 120, CONTINUE_BUTTON);
        display.present();
        g.delay(2);
    }
    display.setSoftBrightness(0);
    display.present();
    g.delay(1000);
    
    return 0;
}