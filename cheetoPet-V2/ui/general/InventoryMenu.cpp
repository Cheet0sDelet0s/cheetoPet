/*
    InventoryMenu.cpp
    relies on the navbar to work
*/

#include "InventoryMenu.h"

#include "../../bitmaps/ui/icons/AppleIcon.h"
#include "../../bitmaps/ui/icons/SmallBoxIcon.h"

namespace ui {

void InventoryMenu::update(input::Button b, bool wasBPressed) { // this function is an absolute mess. Too bad!
    if (gridHintTimer > 0) gridHintTimer--;
    int inventoryItems = player::player.inventory.size();
    // b = the face button that was pressed this frame. wasBPressed = whether there was a button pressed
    // this is to distinguish from pressing the input and holding it to get the hint
    if (inventoryItems > 0) { // make sure there are items in inventory, otherwise we are screwed
        if (requestedSell_ && wasBPressed) {
            if (b == input::Button::A) { // confirm button
                player::player.money += round((item::getItemFromID(player::player.inventory[selectedItem_]).price) * 75) / 100; // give money
                player::player.inventory.erase(player::player.inventory.begin() + selectedItem_); // clear from inventory
                if (selectedItem_ >= (int)player::player.inventory.size() && !player::player.inventory.empty()) {
                    selectedItem_ = player::player.inventory.size() - 1;
                } else if (player::player.inventory.empty()) {
                    selectedItem_ = 0;
                    scrollOffset_ = 0;
                }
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
                selectedItem_ = general::constrain(selectedItem_, 0, player::player.inventory.size() - 1); // stop le crash
                placingX_ = dev::display.width() / 2 - 32; // should get the centre of the objects

            } else if (b == input::Button::B && wasBPressed) {
                placingX_ = general::constrain(placingX_ + gridSize_, 0, dev::display.width());
            }
            if (dev::buttons.wasPressed(input::Button::Up)) {
                placingY_ = general::constrain(placingY_ - gridSize_, 65, dev::display.height());
            } else if (dev::buttons.wasPressed(input::Button::Down)) {
                placingY_ = general::constrain(placingY_ + gridSize_, 65, dev::display.height());
            } else if (dev::buttons.wasReleased(input::Button::Select)) {
                gridSize_ = gridSize_ / 2;
                if (gridSize_ < 1) gridSize_ = 16;
                gridHintTimer = 30;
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
    } else { // if there are 0 items in inventory
        if (ui::navbar.currentMenu == 122) { // if we tryna place an item that doesnt exist
            ui::navbar.setMenu(12); // go back to inventory, because its quite hard to place
                                    // items that, as before mentioned, don't exist.
        }
    }
}

void InventoryMenu::draw(int navbarHeight) { // this function also sucks. Too bad!
    if (navbar.currentMenu == 122) {
        if (gridHintTimer > 0) {
            std::string text = "grid size: " + std::to_string(gridSize_);
            navbar.drawHint(&text, display::WHITE);
        }
    } else { // don't draw the window if we are trying to place an item
        const int panelX = 2;
        const int panelY = 2;
        const int panelWidth = dev::display.width() - 4;
        const int panelHeight = dev::display.height() - navbarHeight - 2;

        dev::display.fillRoundRect(panelX, panelY, panelWidth, panelHeight, 5, display::CHARCOAL);
        dev::display.drawThiccRoundRect(panelX, panelY, panelWidth, panelHeight, 5, 2, display::BLACK);

        // Header with a strong inventory title and item count.
        dev::display.fillRect(panelX + 2, panelY + 2, panelWidth - 4, 38, display::OLIVE_GREEN);
        dev::display.setTextColor(display::WHITE);
        dev::display.setTextSize(2);
        dev::display.setCursor(8, 9);
        dev::display.print("INVENTORY");

        dev::display.setTextSize(1);
        dev::display.setCursor(8, 28);
        dev::display.print(player::player.inventory.size());
        dev::display.print(" items");

        dev::display.drawFastHLine(panelX + 6, 42, panelWidth - 12, display::SKY_BLUE);

        const int listX = 7;
        const int listY = 49;
        const int listWidth = dev::display.width() - 14;
        const int rowHeight = 24;
        const int visibleRows = 7;
        const int inventorySize = (int)player::player.inventory.size();

        if (inventorySize == 0) {
            dev::display.setTextSize(2);
            dev::display.setTextColor(display::LIGHT_GREY);
            dev::display.setCursor(37, 109);
            dev::display.print("empty");
        } else {
            if (selectedItem_ < scrollOffset_) scrollOffset_ = selectedItem_;
            if (selectedItem_ >= scrollOffset_ + visibleRows) {
                scrollOffset_ = selectedItem_ - visibleRows + 1;
            }
            const int maxScroll = inventorySize > visibleRows ? inventorySize - visibleRows : 0;
            if (scrollOffset_ > maxScroll) scrollOffset_ = maxScroll;
            if (scrollOffset_ < 0) scrollOffset_ = 0;

            for (int row = 0; row < visibleRows; row++) {
                const int inventoryIndex = scrollOffset_ + row;
                if (inventoryIndex >= inventorySize) break;

                const int y = listY + row * rowHeight;
                const bool selected = inventoryIndex == selectedItem_;

                dev::display.drawRoundRect(listX, y, listWidth, rowHeight - 3, 3,
                    selected ? display::SKY_BLUE : display::GREY);
                if (selected) {
                    dev::display.fillRect(listX + 2, y + 2, 4, rowHeight - 7, display::SKY_BLUE);
                }

                item::Item found = item::getItemFromID(player::player.inventory[inventoryIndex]);
                dev::display.drawBitmap(listX + 8, y + 3, found.edible ? APPLE_ICON : SMALL_BOX_ICON);

                dev::display.setTextSize(2);
                dev::display.setTextColor(selected ? display::SKY_BLUE : display::WHITE);
                dev::display.setCursor(listX + 27, y + 3);
                dev::display.print(found.name.c_str());
            }

            if (inventorySize > visibleRows) {
                dev::display.setTextSize(1);
                dev::display.setTextColor(display::LIGHT_GREY);
                dev::display.setCursor(dev::display.width() - 29, 235);
                dev::display.print(scrollOffset_ + 1);
                dev::display.print("-");
                dev::display.print(scrollOffset_ + visibleRows);
                dev::display.print("/");
                dev::display.print(inventorySize);
            }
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