/*
    ShopMenu.cpp
    based off InventoryMenu.cpp
*/

#include "ShopMenu.h"

#include "../../bitmaps/ui/icons/AppleIcon.h"
#include "../../bitmaps/ui/icons/SmallBoxIcon.h"

namespace ui {

void ShopMenu::findActualIndex() {
    actualIndex_ = -1;
    for (uint8_t i = 0; i < item::itemCount; i++) {
        // filter for items which are for sale
        bool searchDone = false;
        item::Item item = item::itemList[i];
        while (!searchDone) {
             if (item.forSale) {
                searchDone = true;
                actualIndex_++;
             } else {
                i++;
                if (i >= item::itemCount) return;
                item = item::itemList[i];
             }
        }
        if (actualIndex_ == selectedItem_) {
            actualIndex_ = i;
            return;
        }
    }
}

void ShopMenu::update(input::Button b, bool wasBPressed) {
    if (navbar.currentMenu == 13) {
        canBuyLastFrame = false;
        // check ElRocker (trademark) first
        if (dev::buttons.wasPressed(input::Button::Up)) {
            selectedItem_--;
            // wrap the selection around
            if (selectedItem_ < 0) {
                selectedItem_ = item::shopItems - 1;
            }
            findActualIndex();
        } else if (dev::buttons.wasPressed(input::Button::Down)) {
            selectedItem_++;
            // wrap the selection around
            if (selectedItem_ >= item::shopItems) {
                selectedItem_ = 0;
            }
            findActualIndex();
        }
    } else if (navbar.currentMenu == 132 && wasBPressed) { // if we are on the confirm buy menu
        item::Item itemToBuy = item::itemList[actualIndex_];
        // if the user doesnt have enough money to buy the item, immediately cancel it  
        if (itemToBuy.price > player::player.money) {
            navbar.setMenu(13);
            canBuyLastFrame = false;
        }

        if (wasBPressed && canBuyLastFrame) { // if a button was pressed and we were able to buy last frame
            // check confirm button
            if (b == input::Button::A) {
                // we have already checked the user has enough money
                player::player.money -= itemToBuy.price; // subtract cost of item from players wallet
                player::player.inventory.push_back(itemToBuy.id); // append the item to their inventory
                canBuyLastFrame = false; // i think this might be unneccessary. Too bad!
            }
            // in any case, go back to regular shoplington
            navbar.setMenu(13);
        } else {
            canBuyLastFrame = true;
        }
    }
    
}

void ShopMenu::draw(int navbarHeight) {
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
    dev::display.print("shop  $");
    dev::display.print(player::player.money);

    dev::display.setTextSize(2);
    int y = 40;
    dev::display.drawFastHLine(5, y - 2, dev::display.width() - 10, display::BLACK);
    int actualI = -1;

    float itemPrice = 0;

    for (uint8_t i = 0; i < item::itemCount; i++) {
        // filter for items which are for sale
        bool searchDone = false;
        item::Item item = item::itemList[i];
        while (!searchDone) {
             if (item.forSale) {
                searchDone = true;
                actualI++;
             } else {
                i++;
                if (i >= item::itemCount) return;
                item = item::itemList[i];
             }
        }

        if ((selectedItem_) == actualI) {
            dev::display.fillRect(5, y - 1, dev::display.width() - 10, 19, display::GREEN);
            itemPrice = item.price;
        };

        if (item.edible) {
            dev::display.drawBitmap(6, y, APPLE_ICON);
        } else {
            dev::display.drawBitmap(6, y, SMALL_BOX_ICON);
        }

        dev::display.setTextColor(display::WHITE);
        dev::display.setCursor(24, y); // 24 to give room for icon and border
        dev::display.print(item.name.c_str()); // print ElDisplayName (trademark)
        
        // show the price in red if we don't have enough money to buy it
        if (item.price > player::player.money) dev::display.setTextColor(display::RED);

        dev::display.setCursor(170, y); // go to end to print price

        dev::display.print("$"); // lol
        dev::display.print(item.price); // print ElPrice (trademark x2)
        dev::display.drawFastHLine(5, y + 18, dev::display.width() - 10, display::BLACK);
        y += 20; // move down by roughly how tall the font is
    }
    if (navbar.currentMenu == 132) {
        std::string cost = std::to_string(itemPrice);
        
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

        cost = "buy for $" + cost + "?";
        navbar.drawHint(&cost, display::WHITE);
    }
}

}