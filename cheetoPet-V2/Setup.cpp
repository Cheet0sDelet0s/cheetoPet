#include "drivers/Platform.h"
#include "ui/Ui.h"
#include "ui/Menu.h"

#include "drivers/display/fonts/Font5x7.h"

#include <algorithm>
#include <iostream>

namespace main
{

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

    ui::Ui ui(
        display,
        buttons
    );

    if (!display.begin())
        return 1;
    
    if (!buttons.begin())
        return 1;

    if (!clock.begin())
        return 1;
    
    if (!bat.begin())
        return 1;

    if (!imu.begin())
        return 1;
    
    if (!audio.begin())
        return 1;

    auto internalStorage =
        platform::createInternalStorage();

    auto cartridgeStorage =
        platform::createCartridgeStorage();

    if (!internalStorage.begin()) {
        std::cout << "FUCK"; 
        return 1;
    }
    
    if (!cartridgeStorage.begin())
        return 1;
}

}