#pragma once

#include "../../Instances.h"
#include "../../drivers/display/Display.h"

#include <string>

namespace ui { // navbar

class Navbar {
public:
    void draw();
private:
    display::Bitmap* aIcon_;
    display::Bitmap* xIcon_;
    display::Bitmap* bIcon_;

    std::string aHint_;
    std::string xHint_;
    std::string bHint_;

    const int height_ = 30;
};

}