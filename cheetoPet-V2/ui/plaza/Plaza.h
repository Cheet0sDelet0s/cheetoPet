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
#include "../../bitmaps/misc/tiles/Road.h"
#include "../../bitmaps/misc/tiles/RoadLined.h"

// deco
#include "../../bitmaps/misc/decoration/Bush1.h"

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

inline constexpr uint8_t PAVEMENTL_PATH_ROWS[] = {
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

inline constexpr uint8_t PAVEMENTR_PATH_ROWS[] = {
    0b1000,
    0b1000,
    0b1000,
    0b1000,
    0b1000,
    0b1000,
    0b1000,
    0b1000,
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

inline constexpr uint8_t ROAD1[] = {
    0b1,
    0b0,
    0b1,
    0b0,
    0b1,
    0b0,
    0b1,
    0b0,
    0b1
};

inline constexpr uint8_t ROAD2[] = {
    0b0,
    0b1,
    0b0,
    0b1,
    0b0,
    0b1,
    0b0,
    0b1,
    0b0
};

inline constexpr PlazaTileMap plazaTileMaps[] = {
    // {10, 2, &GRASS_8X8, 6, 7, GRASS_REG_PLOT},
    // {10, 2, &GRASS2_8X8, 6, 7, GRASS2_REG_PLOT},
    {54, -12, &PAVEMENT, 4, 9, PAVEMENTL_PATH_ROWS},
    {54, -124, &PAVEMENT, 4, 9, PAVEMENTL_PATH_ROWS},
    {54, -246, &PAVEMENT, 4, 9, PAVEMENTL_PATH_ROWS},
    {128, -124, &PAVEMENT, 4, 9, PAVEMENTR_PATH_ROWS},
    {128, -246, &PAVEMENT, 4, 9, PAVEMENTR_PATH_ROWS},
    {128, -12, &PAVEMENT, 4, 9, PAVEMENTR_PATH_ROWS},
    {112, -176, &ROAD_LINED, 1, 9, ROAD2},
    {112, -176, &ROAD, 1, 9, ROAD1},
    {112, -48, &ROAD_LINED, 1, 9, ROAD1},
    {112, -48, &ROAD, 1, 9, ROAD2},
    
};

inline PlazaObject plazaObjects[] = { // for x and y positions, stick to even numbers
    {80, -220, &BUSH1, PlazaObjectType::Decorative, 0, 0, 0},
    {12, 0, &HOUSE_BLUE, PlazaObjectType::Building, 20, 0, 40},
    {12, -234, &HOUSE_RED, PlazaObjectType::Building, 0, 20, 40},
    {142, -234, &HOUSE_BLUE, PlazaObjectType::Building, 20, 0, 40},
    {-26, -116, &SHOP_BLUE, PlazaObjectType::Building, 21, 40, 40},
    {142, -110, &FOOD_STALL, PlazaObjectType::Building, 20, 0, 50},
};

class Plaza {
public:
    void update(input::Button button, bool wasButtonPressed);
    void draw();

private:
    int scrollOffset_ = 300;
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
