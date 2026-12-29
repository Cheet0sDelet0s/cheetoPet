#pragma once

#include "../../drivers/display/Display.h"
#include "../../drivers/input/Input.h"

// buildings
#include "../../bitmaps/misc/buildings/HouseRed.h"
#include "../../bitmaps/misc/buildings/HouseBlue.h"
#include "../../bitmaps/misc/buildings/ShopBlue.h"
#include "../../bitmaps/misc/buildings/FoodStall.h"

// tiles
#include "../../bitmaps/misc/tiles/Pavement.h"
#include "../../bitmaps/misc/tiles/Grass.h"
#include "../../bitmaps/misc/tiles/Grass2.h"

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

struct PlazaTileMap {
    int x;
    int y;
    const display::Bitmap* bitmap;
    uint8_t width;
    uint8_t height;
    const uint8_t* rows;
};

inline constexpr uint8_t PAVEMENT_PATH_ROWS[] = {
    0b0001,
    0b0001,
    0b0001,
    0b0001,
    0b0001,
    0b0001,
    0b0001,
    0b0001,
    0b1111
};

inline constexpr uint8_t GRASS_REG_PLOT[] = {
    0b101010,
    0b010101,
    0b101010,
    0b010101,
    0b101010,
    0b010101,
    0b101010,
};

inline constexpr uint8_t GRASS2_REG_PLOT[] = {
    0b010101,
    0b101010,
    0b010101,
    0b101010,
    0b010101,
    0b101010,
    0b010101,
};

inline constexpr PlazaTileMap plazaTileMaps[] = {
    {6, 2, &GRASS_8X8, 6, 7, GRASS_REG_PLOT},
    {6, 2, &GRASS2_8X8, 6, 7, GRASS2_REG_PLOT},
    {50, -12, &PAVEMENT, 4, 9, PAVEMENT_PATH_ROWS},
    {50, -124, &PAVEMENT, 4, 9, PAVEMENT_PATH_ROWS},
    {50, -246, &PAVEMENT, 4, 9, PAVEMENT_PATH_ROWS},

    
};

inline PlazaObject plazaObjects[] = { // for x and y positions, stick to even numbers
    {10, 0, &HOUSE_BLUE, PlazaObjectType::Building, 20, 0, 40},
    {10, -116, &HOUSE_RED, PlazaObjectType::Building, 21, 20, 40},
    {-10, -234, &SHOP_BLUE, PlazaObjectType::Building, 21, 40, 40},
    {130, -70, &FOOD_STALL, PlazaObjectType::Building, 20, 0, 50},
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
