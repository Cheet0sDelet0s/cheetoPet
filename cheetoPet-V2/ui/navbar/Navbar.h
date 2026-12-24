#pragma once

#include "../../Instances.h"
#include "../../drivers/display/Display.h"

#include "../../bitmaps/misc/debug/MissingTexture.h"

#include <string>

namespace ui { // navbar

class Navbar {
public:
    void draw();

    void setAIcon(const display::Bitmap* icon, std::string hint);
    void setXIcon(const display::Bitmap* icon, std::string hint);
    void setBIcon(const display::Bitmap* icon, std::string hint);
private:
    display::Bitmap* aIcon_ = const_cast<display::Bitmap *>(&MISSING_TEXTURE);
    display::Bitmap* xIcon_ = const_cast<display::Bitmap *>(&MISSING_TEXTURE);
    display::Bitmap* bIcon_ = const_cast<display::Bitmap *>(&MISSING_TEXTURE);

    std::string aHint_;
    std::string xHint_;
    std::string bHint_;

    const int height_ = 30;
};

}