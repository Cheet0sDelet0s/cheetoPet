#include "Instances.h"

namespace dev {
    platform::RTC clock;
    platform::Battery bat;
    platform::IMU imu;
    platform::Audio audio;
    platform::Display display;
    platform::Input buttons;
    platform::General g;
    platform::Debug debug;

    platform::Storage internalStorage =
        platform::createInternalStorage();

    platform::Storage cartridgeStorage =
        platform::createCartridgeStorage();

    Supervisor supervisor;
}

namespace pet {
    Pet pet;
    
}

namespace ui {
    Navbar navbar;
}

namespace player {
    Player player;
}