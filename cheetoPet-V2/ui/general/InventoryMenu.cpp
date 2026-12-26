/*
    InventoryMenu.cpp
    relies on the navbar to work
*/

#include "InventoryMenu.h"

#include "../../bitmaps/ui/icons/AppleIcon.h"
#include "../../bitmaps/ui/icons/SmallBoxIcon.h"

namespace ui {

void InventoryMenu::update(input::Button b, bool wasBPressed) { // this function is an absolute mess. Too bad!
    int inventoryItems = player::player.inventory.size();
    // b = the face button that was pressed this frame. wasBPressed = whether there was a button pressed
    // this is to distinguish from pressing the input and holding it to get the hint
    if (inventoryItems > 0) { // make sure there are items in inventory, otherwise we are screwed
        if (requestedSell_ && wasBPressed) {
            if (b == input::Button::A) { // confirm button
                player::player.money += round((item::getItemFromID(player::player.inventory[selectedItem_]).price) * 75) / 100; // give money
                player::player.inventory.erase(player::player.inventory.begin() + selectedItem_); // clear from inventory
            }
            requestedSell_ = false; // clear the status
            wasEditingLastFrame_ = false;
        } else if (navbar.currentMenu == 122) { // if we are currently placing an item
            // setup the item    this is probably really stupid to be doing each frame. Too bad!
            item::PlacedItem itemToPlace;
            itemToPlace.id = player::player.inventory[selectedItem_];
            itemToPlace.x = placingX_;
            itemToPlace.y = placingY_;

            // handle moving and placing item
            if (b == input::Button::A && wasBPressed) {
                placingX_ = general::constrain(placingX_ - gridSize_, 0, dev::display.width());
            } else if (b == input::Button::X && wasBPressed && wasEditingLastFrame_) {
                // ACTUALLY place item
                player::player.houseItems.push_back(itemToPlace); // put the item in our lovely little array
                navbar.setMenu(12); // go back to inventory

                if (item::getItemFromID(itemToPlace.id).edible) {
                    player::player.foodPresent = true;
                }

                player::player.inventory.erase(player::player.inventory.begin() + selectedItem_); // clear from inventory
                placingX_ = dev::display.width() / 2 - 32; // should get the centre of the objects

            } else if (b == input::Button::B && wasBPressed) {
                placingX_ = general::constrain(placingX_ + gridSize_, 0, dev::display.width());
            }
            if (dev::buttons.wasPressed(input::Button::Up)) {
                placingY_ = general::constrain(placingY_ - gridSize_, 65, dev::display.height());
            } else if (dev::buttons.wasPressed(input::Button::Down)) {
                placingY_ = general::constrain(placingY_ + gridSize_, 65, dev::display.height());
            }

            if (item::getItemFromID(itemToPlace.id).edible) {
                itemToPlace.drawItem(1);
                // draw a bounding box type thing around the item we are placing
                int w = item::getItemFromID(itemToPlace.id).bmp->width;
                int h = item::getItemFromID(itemToPlace.id).bmp->height;
                dev::display.drawRect(itemToPlace.x - 2, itemToPlace.y - 2, w + 4, h + 4, 19); // make it bloo
            }
            else {
                itemToPlace.drawItem(2);
                // draw a bounding box type thing around the item we are placing
                int w = item::getItemFromID(itemToPlace.id).bmp->width * 2;
                int h = item::getItemFromID(itemToPlace.id).bmp->height * 2;
                dev::display.drawRect(itemToPlace.x - 4, itemToPlace.y - 4, w + 8, h + 8, 19); // make it bloo
            }

            // allow placing the item next frame
            wasEditingLastFrame_ = true;
        } else {
            wasEditingLastFrame_ = false;
            if (b == input::Button::X) { // place button
                // shouldnt need to do anything here (currently on menu 12, navbar will take us to 122 anyway)
            } else if (b == input::Button::B) { // sell button     sells item with 25% tax because capitalism
                // user has not confirmed the sell yet
                ui::navbar.setMenu(123);
                requestedSell_ = true;
            }
            // check ElRocker (trademark)
            if (dev::buttons.wasPressed(input::Button::Up)) { // this assumes dev::buttons.update() 
                selectedItem_--;                              // was called beforehand. if not, Too bad!
                if (selectedItem_ < 0) { // wrap the selection around to the bottom
                    selectedItem_ = inventoryItems - 1;
                }
            } else if (dev::buttons.wasPressed(input::Button::Down)) {
                selectedItem_++; // YOOO HE SAID THE THING
                if (selectedItem_ >= inventoryItems) {
                    selectedItem_ = 0;
                }
            }
        }
    }
}

void InventoryMenu::draw(int navbarHeight) { // this function also sucks. Too bad!
    // there are a lot of magic numbers in ts so comments are to make up for that

    if (navbar.currentMenu != 122) { // don't draw the window if we are trying to place an item
        dev::display.fillRoundRect( // draw rounded rectangle for inventory popup
            2, // x0 (give a little spacing)    --- this is ATROCIOUS. Too bad!
            2, // y0 (also give spacing)
            dev::display.width() - 4, // width (-4 for spacing)
            dev::display.height() - navbarHeight - 2, // height (-2 for spacing)
            5, // border radius, 5 is standard
            display::DARK_GREY // dark grey cuz yes
        );

        dev::display.drawThickRoundRect( // give it a lil outline boiiii
            2, // not doing all the comments again lololol
            2,
            dev::display.width() - 4,
            dev::display.height() - navbarHeight - 2,
            5,
            3, // however i will comment on this - this is the thickness of DayOutline
            display::BLACK
        );

        dev::display.setTextColor(display::WHITE); // set our text specs

        // yummy little title
        dev::display.setTextSize(3);
        dev::display.setCursor(7, 7);
        dev::display.print("inventory"); 

        dev::display.setTextSize(2);
        int y = 40;
        dev::display.drawFastHLine(5, y - 2, dev::display.width() - 10, display::BLACK);
        // draw the little icon in front of the name saying whether its an object or food
        for (uint8_t i = 0; i < player::player.inventory.size(); i++) {
            int item = player::player.inventory[i];

            if ((selectedItem_) == i) {
                dev::display.fillRect(5, y - 1, dev::display.width() - 10, 19, display::GREEN);
            }

            item::Item found = item::getItemFromID(item);
            if (found.edible) {
                dev::display.drawBitmap(6, y, APPLE_ICON);
            } else {
                dev::display.drawBitmap(6, y, SMALL_BOX_ICON);
            }

            dev::display.setCursor(24, y); // 24 to give room for icon and border
            dev::display.print(found.name.c_str()); // print ElDisplayName (trademark)
            dev::display.drawFastHLine(5, y + 18, dev::display.width() - 10, display::BLACK);
            y += 20; // move down by roughly how tall the font is
        }
    }
    if (navbar.currentMenu == 123) {
        std::string cost = std::to_string(round((item::getItemFromID(player::player.inventory[selectedItem_]).price) * 75) / 100);
        
        // format cost to two dp
        size_t decimalPoint = cost.find('.');
        if (decimalPoint == std::string::npos) {
            cost += ".00";
        } else {
            size_t decimalPlaces = cost.size() - decimalPoint - 1;
            if (decimalPlaces > 2) {
                cost.erase(decimalPoint + 3);
            } else if (decimalPlaces == 1) {
                cost += '0';
            }
        }

        cost = "sell for $" + cost + "?";
        navbar.drawHint(&cost, display::WHITE);
    }
}

}