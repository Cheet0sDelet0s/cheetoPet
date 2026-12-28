#pragma once

#include "../../drivers/display/Display.h"
#include "../../drivers/input/Input.h"
#include "../../bitmaps/misc/buildings/HouseRed.h"

namespace ui {

enum class PlazaObjectType {
    Building,
    Decorative
};

struct PlazaObject {
    int x;
    int y;
    const display::Bitmap* bitmap;
    PlazaObjectType type;
    int linkedMenu;
};

inline PlazaObject plazaObjects[] = {
    {10, 0, &HOUSE_RED, PlazaObjectType::Building, 20},
    {10, 160, &HOUSE_RED, PlazaObjectType::Building, 20},
    {10, 320, &HOUSE_RED, PlazaObjectType::Building, 20}
};

class Plaza {
public:
    void update(input::Button button, bool wasButtonPressed);
    void draw();

private:
    int scrollOffset_ = 0;
    unsigned int walkFrame_ = 0;
    bool facingDown_ = false;

    void enterNearestBuilding(input::Button direction);
};

} // namespace ui
