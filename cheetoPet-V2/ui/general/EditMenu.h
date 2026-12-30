#pragma once

#include "../../Instances.h"
#include "../../items/Item.h"

namespace ui {

class EditMenu {
public:
    void update(input::Button b, bool wasBPressed);
    void draw();
private:
    unsigned int selectedIndex = 0;
};

}