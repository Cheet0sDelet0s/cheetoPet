#include "PetStatus.h"

#include "../../bitmaps/ui/icons/HungerIcon.h"
#include "../../bitmaps/ui/icons/FunIcon.h"
#include "../../bitmaps/ui/icons/SleepIcon.h"

namespace ui {

void PetStatus::draw() {
    const int originX = 2;
    const int originY = 2;
    const int width = 30;
    const int height = 37;
    const int radius = 4;
     
    // draw box
    dev::display.fillRoundRect(originX, originY, width, height, radius, 24); // todo magic color
    dev::display.drawThiccRoundRect(originX, originY, width, height, radius, 3, display::BLACK);

    // draw icons
    dev::display.drawBitmap(originX + 4, originY + 4, HUNGER_ICON);
    dev::display.drawBitmap(originX + 4, originY + 14, FUN_ICON);
    dev::display.drawBitmap(originX + 4, originY + 24, SLEEP_ICON);

    // draw text
    dev::display.setTextSize(1);
    dev::display.setTextColor(display::BLACK);

    dev::display.setCursor(originX + 14, originY + 5);
    dev::display.print(pet::pet.petHunger);
    dev::display.setCursor(originX + 14, originY + 15);
    dev::display.print(pet::pet.petFun);
    dev::display.setCursor(originX + 14, originY + 25);
    dev::display.print(pet::pet.petSleep);
}
   
}