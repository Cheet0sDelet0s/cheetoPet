#pragma once

#include "../../drivers/display/Display.h"
#include "../../drivers/input/Input.h"

// buildings
#include "../../bitmaps/misc/buildings/HouseRed.h"
#include "../../bitmaps/misc/buildings/HouseBlue.h"
#include "../../bitmaps/misc/buildings/ShopBlue.h"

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
    int entryOffsetX;
    int entryOffsetY;
};

inline PlazaObject plazaObjects[] = {
    {10, 0, &HOUSE_BLUE, PlazaObjectType::Building, 20, 0, 30},
    {10, -100, &HOUSE_RED, PlazaObjectType::Building, 21, 20, 30},
    {140, -180, &HOUSE_BLUE, PlazaObjectType::Building, 22, 0, 30},
    {-10, -200, &SHOP_BLUE, PlazaObjectType::Building, 23, 40, 30}
};

class Plaza {
public:
    void update(input::Button button, bool wasButtonPressed);
    void draw();

private:
    int scrollOffset_ = 0;
    unsigned int walkFrame_ = 0;
    bool facingDown_ = false;
    bool enteringBuilding_ = false;
    int enteringPlayerX_ = 0;
    int enteringPlayerY_ = 0;
    int entryTargetX_ = 0;
    int entryTargetY_ = 0;
    int entryLinkedMenu_ = -1;

    void enterNearestBuilding(input::Button direction);
};

} // namespace ui
