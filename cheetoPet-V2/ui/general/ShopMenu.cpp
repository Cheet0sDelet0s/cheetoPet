/*
    ShopMenu.cpp
    based off InventoryMenu.cpp
*/

#include "ShopMenu.h"

#include "../../bitmaps/ui/icons/AppleIcon.h"
#include "../../bitmaps/ui/icons/SmallBoxIcon.h"

namespace ui {

namespace {

bool isShopItem(const item::Item& candidate, item::ItemCategory shopCategory) {
    if (!candidate.forSale) return false;
    if (shopCategory == item::FOOD) {
        return candidate.category == item::MANUFACFOOD
            || candidate.category == item::NATURALFOOD;
    }
    return candidate.category == shopCategory;
}

}

void ShopMenu::findActualIndex() {
    actualIndex_ = -1;
    int matchingItemIndex = 0;
    for (size_t i = 0; i < item::itemCount; i++) {
        if (!isShopItem(item::itemList[i], previousShopType)) continue;
        if (matchingItemIndex == selectedItem_) {
            actualIndex_ = static_cast<int>(i);
            return;
        }
        matchingItemIndex++;
    }
}

void ShopMenu::update(input::Button b, bool wasBPressed, item::ItemCategory shopCategory) {
    if (previousShopType != shopCategory) {
        shopCategoryItems = 0;
        for (item::Item i : item::itemList) {
            if (isShopItem(i, shopCategory)) shopCategoryItems++;
        }
        previousShopType = shopCategory;
        selectedItem_ = 0;
        scrollOffset_ = 0;
        findActualIndex();
    }

    if (navbar.currentMenu >= 20 && navbar.currentMenu <= 29) {
        baseMenu_ = navbar.currentMenu;
        canBuyLastFrame = false;
        // check ElRocker (trademark) first
        if (shopCategoryItems > 0 && dev::buttons.wasPressed(input::Button::Up)) {
            selectedItem_--;
            // wrap the selection around
            if (selectedItem_ < 0) {
                selectedItem_ = shopCategoryItems - 1;
            }
            findActualIndex();
        } else if (shopCategoryItems > 0 && dev::buttons.wasPressed(input::Button::Down)) {
            selectedItem_++;
            // wrap the selection around
            if (selectedItem_ >= shopCategoryItems) {
                selectedItem_ = 0;
            }
            findActualIndex();
        }
    } else if (ui::navbar.currentMenu >= 200 && ui::navbar.currentMenu <= 299 && wasBPressed) { // if we are on the confirm buy menu
        if (actualIndex_ < 0 || actualIndex_ >= static_cast<int>(item::itemCount)) {
            navbar.setMenu(baseMenu_);
            canBuyLastFrame = false;
            return;
        }
        item::Item itemToBuy = item::itemList[actualIndex_];
        // if the user doesnt have enough money to buy the item, immediately cancel it  
        if (itemToBuy.price > player::player.money) {
            navbar.setMenu(baseMenu_);
            canBuyLastFrame = false;
            return;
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
            navbar.setMenu(baseMenu_);
        } else {
            canBuyLastFrame = true;
        }
    }
    
}

void ShopMenu::draw(int navbarHeight, item::ItemCategory shopCategory) {
    const int panelX = 2;
    const int panelY = 2;
    const int panelWidth = dev::display.width() - 4;
    const int panelHeight = dev::display.height() - navbarHeight - 2;

    dev::display.fillRoundRect(panelX, panelY, panelWidth, panelHeight, 5, display::CHARCOAL);
    dev::display.drawThickRoundRect(panelX, panelY, panelWidth, panelHeight, 5, 2, display::BLACK);

    dev::display.fillRect(panelX + 2, panelY + 2, panelWidth - 4, 38, display::OLIVE_GREEN);
    dev::display.setTextColor(display::WHITE);
    dev::display.setTextSize(2);
    dev::display.setCursor(8, 9);
    dev::display.print("SHOP");

    dev::display.setTextSize(1);
    dev::display.setCursor(8, 28);
    dev::display.print("$");
    dev::display.print(player::player.money);

    dev::display.drawFastHLine(panelX + 6, 42, panelWidth - 12, display::SKY_BLUE);

    const int listX = 7;
    const int listY = 49;
    const int listWidth = dev::display.width() - 14;
    const int rowHeight = 24;
    const int visibleRows = 7;

    if (selectedItem_ < scrollOffset_) scrollOffset_ = selectedItem_;
    if (selectedItem_ >= scrollOffset_ + visibleRows) {
        scrollOffset_ = selectedItem_ - visibleRows + 1;
    }
    const int maxScroll = shopCategoryItems > visibleRows ? shopCategoryItems - visibleRows : 0;
    if (scrollOffset_ > maxScroll) scrollOffset_ = maxScroll;
    if (scrollOffset_ < 0) scrollOffset_ = 0;

    float itemPrice = 0;
    int saleIndex = 0;

    for (uint8_t i = 0; i < item::itemCount; i++) {
        item::Item shopItem = item::itemList[i];
        if (!isShopItem(shopItem, shopCategory)) continue;

        if (saleIndex == selectedItem_) itemPrice = shopItem.price;

        if (saleIndex >= scrollOffset_ && saleIndex < scrollOffset_ + visibleRows) {
            const int y = listY + (saleIndex - scrollOffset_) * rowHeight;
            const bool selected = saleIndex == selectedItem_;

            dev::display.drawRoundRect(listX, y, listWidth, rowHeight - 3, 3,
                selected ? display::SKY_BLUE : display::GREY);
            if (selected) {
                dev::display.fillRect(listX + 2, y + 2, 4, rowHeight - 7, display::SKY_BLUE);
            }

            dev::display.drawBitmap(listX + 8, y + 3, shopItem.edible ? APPLE_ICON : SMALL_BOX_ICON);

            dev::display.setTextSize(2);
            dev::display.setTextColor(selected ? display::SKY_BLUE : display::WHITE);
            dev::display.setCursor(listX + 27, y + 3);
            dev::display.print(shopItem.name.c_str());

            dev::display.setTextSize(1);
            dev::display.setTextColor(shopItem.price > player::player.money ? display::RED : display::LIGHT_GREY);
            dev::display.setCursor(dev::display.width() - 48, y + 8);
            dev::display.print("$");
            dev::display.print(shopItem.price);
        }

        saleIndex++;
    }

    if (shopCategoryItems > visibleRows) {
        dev::display.setTextSize(1);
        dev::display.setTextColor(display::LIGHT_GREY);
        dev::display.setCursor(dev::display.width() - 29, 235);
        dev::display.print(scrollOffset_ + 1);
        dev::display.print("-");
        dev::display.print(scrollOffset_ + visibleRows);
        dev::display.print("/");
        dev::display.print(shopCategoryItems);
    }

    if (navbar.currentMenu >= 200 && navbar.currentMenu <= 299) { // check if on buy confirm menu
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