#pragma once

#include "drivers/Platform.h"
#include "ui/Ui.h"
#include "pet/Pet.h"
#include "ui/navbar/Navbar.h"

namespace pet {
    class Pet;
}

namespace dev { // devices
    extern platform::RTC clock;
    extern platform::Battery bat;
    extern platform::IMU imu;
    extern platform::Audio audio;
    extern platform::Display display;
    extern platform::Input buttons;
    extern platform::General g;
    extern platform::Debug debug;
    extern platform::Storage internalStorage;
    extern platform::Storage cartridgeStorage;
    extern ui::Ui ui;
}

namespace pet {
    extern pet::Pet pet;
}

namespace ui {
    class Navbar;
    extern Navbar navbar;
}