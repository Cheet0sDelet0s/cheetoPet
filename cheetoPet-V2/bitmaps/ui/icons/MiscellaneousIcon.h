#pragma once
#include <stdint.h>
#include "../../../drivers/display/Display.h" // IWYU pragma: keep

constexpr uint8_t MISCELLANEOUS_ICON_DATA[] = {
    0xA7, 0x00, 0x13, 0x31, 0x02, 0x20, 0x25, 0x00, 0x73, 0xC6, 0x08, 0x80,
    0x94, 0x00, 0xCC, 0x09,
};

constexpr display::Bitmap MISCELLANEOUS_ICON = {
    10,
    6,
    MISCELLANEOUS_ICON_DATA,
    16,
    true,
    0
};
