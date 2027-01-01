#include "GeneralPC.h"

#include <chrono>
#include <thread>
#include "../../../Instances.h"

namespace general {

void GeneralPC::delay(int milliseconds)
{
    std::this_thread::sleep_for(std::chrono::milliseconds(milliseconds));
}

unsigned long GeneralPC::millis()
{
    using namespace std::chrono;
    static const auto start = steady_clock::now();
    auto elapsed = duration_cast<milliseconds>(steady_clock::now() - start).count();
    return static_cast<unsigned long>(elapsed);
}

void GeneralPC::lightSleep() {
    bool wakeup = false;
    while (!wakeup) {
        dev::buttons.update();
        if (dev::buttons.wasPressed(input::Button::Power)) {
            wakeup = true;
        }
        dev::debug.println("in light sleep");
        dev::g.delay(16);
    }
}

void GeneralPC::deepSleep() {
    while (dev::display.processEvents()) {
        dev::display.fillScreen(display::BLACK);
        dev::display.setCursor(0, 0);
        dev::display.setTextSize(1);
        dev::display.setTextColor(display::WHITE);
        dev::display.println("program entered deep sleep.");
        dev::display.println("this would normally restart everything");
        dev::display.println("you can now close this window");
        dev::display.present();
    }
}

}