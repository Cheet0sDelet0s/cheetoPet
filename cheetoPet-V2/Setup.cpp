// fonts
#include "drivers/display/fonts/Font5x7.h"

// bitmaps
#include "bitmaps/ui/welcome/Welcome.h"
#include "bitmaps/ui/welcome/ContinueButton.h"
#include "bitmaps/ui/welcome/NewPetButton.h"
#include "bitmaps/ui/welcome/NewPlayerButton.h"

// display audio rtc etc objects
#include "PlatformInstances.h"

// scripts
#include "MainLoop.h"

int main() {
    dev::debug.begin();
    dev::debug.println("debug initialised!");

    if (!dev::display.begin()) {
        dev::debug.println("failed to initialise audio");
        return 1;
    }

    dev::display.setSoftBrightness(0);
    dev::display.fillScreen(display::BLACK); 

    dev::display.setFont(display::fonts::Font5x7);
    dev::display.setTextColor(display::WHITE);
    dev::display.setTextSize(1);

    dev::display.setCursor(10, 10);
    dev::display.println("booting...");
    dev::display.present();
    dev::display.setCursor(10, 40);
    
    if (!dev::buttons.begin()) {
        dev::debug.println("failed to initialise input");
        return 1;
    }

    dev::display.print("1");
    dev::display.present();

    if (!dev::clock.begin()) {
        dev::debug.println("failed to initialise clock");
        return 1;
    }

    dev::display.print("2");
    dev::display.present();

    if (!dev::bat.begin()) {
        dev::debug.println("failed to initialise battery");
        return 1;
    }

    dev::display.print("3");
    dev::display.present();

    if (!dev::imu.begin()) {
        dev::debug.println("failed to initialise imu");
        return 1;
    }

    dev::display.print("4");
    dev::display.present();
    
    if (!dev::audio.begin()) {
        dev::debug.println("failed to initialise audio");
        return 1;
    }

    dev::display.print("5");
    dev::display.present();

    

    if (!dev::internalStorage.begin()) {
        dev::debug.println("failed to initialise internal EEPROM");
        return 1;
    }

    dev::display.print("6");
    dev::display.present();
    
    if (!dev::cartridgeStorage.begin()) {
        dev::debug.println("failed to initialise cartridge EEPROM");
        return 1;
    }

    dev::display.print("7!");
    dev::display.present();
    dev::g.delay(100);

    dev::buttons.update();

    while (!(dev::buttons.wasReleased(input::Button::A) || dev::buttons.wasReleased(input::Button::B) || dev::buttons.wasReleased(input::Button::X))) {
        dev::buttons.update();

        dev::display.fillScreen(display::BLACK);
        dev::display.drawBitmap(0, 0, WELCOME, 1);
        dev::display.present();

        dev::g.delay(50);
    }

    display::Bitmap button;
    int by;

    if (dev::buttons.wasReleased(input::Button::A)) {
        button = CONTINUE_BUTTON;
        by = 120;
    } else if (dev::buttons.wasReleased(input::Button::B)) {
        button = NEW_PET_BUTTON;
        by = 164;
    } else if (dev::buttons.wasReleased(input::Button::X)) {
        button = NEW_PLAYER_BUTTON;
        by = 200;
    }

    for (int bright = 255; bright > -255; bright -= 4) {
        dev::display.setSoftBrightness(bright);
        dev::display.drawBitmap(0, by, button, 1);
        dev::display.present();
        dev::g.delay(2);
    }

    dev::display.setSoftBrightness(-255);
    dev::display.present();

    dev::g.delay(500);
    dev::display.setSoftBrightness(0);

    // Run independent behaviors concurrently.
    auto behaviorRoot = std::make_shared<behavior::Parallel>();
    auto speechBehavior =
        std::make_shared<pet::SpeechBehavior>(pet::pet);
    auto hungrySpeechBehavior =
        std::make_shared<pet::HungrySpeechBehavior>(
            pet::pet, speechBehavior);
    speechBehavior->setNormalSpeechBlockedWhen(
        [hungrySpeechBehavior]() {
            return hungrySpeechBehavior->succeededThisTick();
        });

    // Tick the higher-priority behavior before normal speech.
    behaviorRoot->addChild(
        std::make_shared<pet::IdleMoveBehavior>(pet::pet));
    behaviorRoot->addChild(
        hungrySpeechBehavior);
    behaviorRoot->addChild(speechBehavior);
    pet::pet.setBehaviorRoot(behaviorRoot);
    
    ml::mainLoop();

    return 0;
}