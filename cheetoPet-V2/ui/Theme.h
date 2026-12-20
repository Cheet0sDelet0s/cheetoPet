#pragma once

#include "../drivers/display/Display.h"

namespace ui {

struct Theme
{
    uint8_t background;

    uint8_t primary;
    uint8_t focused;
    uint8_t text;
    uint8_t disabled;

    uint8_t border;
    uint8_t focusedBorder;

    uint8_t cornerRadius;
};

}