/*
    Supervisor.h
    manages hardware stuff, eg sleep mode
*/

#pragma once

#include "../Instances.h"

namespace dev {

class Supervisor {
public:
    void update();
    void draw();
private:
    void handleSleep();
};

}