#pragma once
#include <stdint.h>
#include "../../../drivers/display/Display.h" // IWYU pragma: keep

constexpr uint8_t MOUSEHOLE_DATA[] = {
    0x00, 0x1B, 0x83, 0x00, 0x00, 0x1B, 0x97, 0x00,
};

constexpr display::Bitmap MOUSEHOLE = {
    6,
    5,
    MOUSEHOLE_DATA,
    8,
    true,
    27
};
