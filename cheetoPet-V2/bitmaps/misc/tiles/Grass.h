#pragma once
#include <stdint.h>
#include "../../../drivers/display/Display.h" // IWYU pragma: keep

constexpr uint8_t GRASS_8X8_DATA[] = {
    0xBF, 0x0A,
};

constexpr display::Bitmap GRASS_8X8 = {
    8,
    8,
    GRASS_8X8_DATA,
    2,
    false,
    0
};
