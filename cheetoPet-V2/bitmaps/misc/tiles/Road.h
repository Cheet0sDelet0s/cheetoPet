#pragma once
#include <stdint.h>
#include "../../../drivers/display/Display.h" // IWYU pragma: keep

constexpr uint8_t ROAD_DATA[] = {
    0xBF, 0x01,
};

constexpr display::Bitmap ROAD = {
    8,
    8,
    ROAD_DATA,
    2,
    false,
    0
};
