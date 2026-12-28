# Architecture

## Startup

`Setup.cpp::main()` initializes shared subsystems in order: debug, display,
input, clock, battery, IMU, audio, internal storage, and cartridge storage.
A failed `begin()` returns failure for that startup stage.

After startup, the welcome flow waits for A/B/X release, then calls
`ml::mainLoop()`.

## Shared ownership

`Instances.h/.cpp` creates and exposes shared objects through namespaces:

- `dev::` — devices and platform services
- `pet::` — pet state
- `ui::` — navigation/UI state
- `player::` — player state

These are process-wide objects rather than dependency-injected services. Keep
new tightly coupled dependencies explicit and avoid expanding global ownership
without a clear need.

## Frame loop

`MainLoop.cpp` performs approximately 16 ms frame updates. A frame updates
input, the pet, and then renders player/behind-items, pet, player/in-front-
items, HUD text, navbar, and presents the display. Exact ordering is in
`MainLoop.cpp` and should be kept synchronized with this overview.

## Platform boundary

`drivers/Platform.h` maps `PLATFORM_PC` or `PLATFORM_ESP32` to concrete aliases
used through `platform::*`. Platform implementations live under
`drivers/*/<platform>/`. A compile-time platform define is required.

The PC backend is the functional target. ESP32 aliases are incomplete and
unresolved RTC names are intentional placeholders, not supported interfaces.

## Main subsystems

- `pet/`: pet state, update/draw behavior, behavior-tree structures
- `ui/`: navbar/menu state and menu implementations
- `items/`: item definitions and item placement behavior
- `player/`: player state and persistence-facing concepts
- `ui/plaza/`: the plaza world, including cobblestone tiling and player
  movement/animation plus building/decorative scene objects
- `drivers/`: display, input, time, battery, IMU, audio, storage, debug, and
  general platform services

## Dependency cautions

`Instances.h` includes `Pet.h` and `Navbar.h`, and `Instances.cpp` creates
those global objects. Header/namespace cycles or incomplete forward
declarations around these files should be handled carefully. Pet code is
currently a large and tightly coupled area; prefer narrow edits over broad
refactoring unless behavior and tests are already covered.

