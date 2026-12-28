# Task guide

- **Change startup:** `Setup.cpp`, `Instances.*`, `drivers/`
- **Change a frame/render effect:** `MainLoop.cpp`, `pet/Pet.*`, `player/`,
  `ui/navbar/`
- **Change a button action:** `drivers/input/`, `Setup.cpp`, and the relevant
  navbar/menu implementation
- **Add a pet behavior:** `pet/Pet.*`, `pet/BehaviorTree.*`, and relevant item
  interactions
- **Add/change menus:** `ui/navbar/`, `ui/general/`
- **Change storage:** `drivers/storage/`, `Instances.*`, and
  [storage.md](storage.md)
- **Change/add graphics:** `sprites/`, `png_to_bitmap.py`, `bitmaps/`, and
  [assets.md](assets.md)
- **Add a hardware backend:** `drivers/Platform.h`, interfaces under
  `drivers/<subsystem>/`, and matching PC/ESP32 implementations
- **Change hardware:** repository `pcb/` and relevant firmware/driver files

