#pragma once

#include "drivers/Platform.h"
#include "pet/Pet.h"
#include "ui/navbar/Navbar.h"
#include "player/Player.h"
#include "supervisor/Supervisor.h"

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
    
    class Supervisor;
    extern Supervisor supervisor;
}

namespace pet {
    class Pet;
    extern pet::Pet pet;
}

namespace ui {
    class Navbar;
    extern Navbar navbar;
}

namespace player {
    class Player;
    extern Player player;
}