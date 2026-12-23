#pragma once

#include "../drivers/display/Display.h"

struct Item {
    int id;
    const display::Bitmap* bmp;
    int x, y;
};