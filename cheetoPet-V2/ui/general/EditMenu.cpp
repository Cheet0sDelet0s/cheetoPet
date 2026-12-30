#include "EditMenu.h"

namespace ui {

void unfuckOurselves() { // top 3 function names i think
    // if there are no placed items, immediately exit to stop le crash
    if (player::player.houseItems.size() < 1) {
        navbar.setMenu(1);
    }
}

void EditMenu::update(input::Button b, bool wasBPressed) {
    unfuckOurselves();

    // up and down buttons
    if (dev::buttons.wasPressed(input::Button::Up)) {
        if (selectedIndex < 1) selectedIndex = player::player.houseItems.size() - 1;
        else selectedIndex--; 
    } else if (dev::buttons.wasPressed(input::Button::Down)) {
        selectedIndex++;
        if (selectedIndex > player::player.houseItems.size() - 1) selectedIndex = 0;
    }
    
    // pick up selected item if X was pressed
    if (wasBPressed && b == input::Button::X) { 
        item::PlacedItem itemToGo = player::player.houseItems[selectedIndex];
        // remove item from house
        player::player.houseItems.erase(player::player.houseItems.begin() + selectedIndex);
        // add item to inventory
        player::player.inventory.push_back(itemToGo.id);
        // stop le crash
        selectedIndex = general::constrain(selectedIndex, 0, player::player.houseItems.size() - 1);
        unfuckOurselves(); // because there now might be zero items placed,
                           // which would cause draw() to crash everything
    }
}

void EditMenu::draw() { // what a beautiful sight! a 4 line draw function!
    item::PlacedItem pItem = player::player.houseItems[selectedIndex];
    item::Item item = item::getItemFromID(pItem.id);
    if (item.edible) dev::display.drawRoundRect(pItem.x - 2, pItem.y - 2, item.bmp->width + 4, item.bmp->height + 4, 3, display::CYAN);
    else dev::display.drawRoundRect(pItem.x - 2, pItem.y - 2, item.bmp->width * 2 + 4, item.bmp->height * 2 + 4, 3, display::CYAN);
}

}