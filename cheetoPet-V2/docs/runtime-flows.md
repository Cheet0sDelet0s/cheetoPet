# Runtime flows

## Entry point

Start at `Setup.cpp`. `main()` initializes shared services and storage, renders
the welcome state, waits for A/B/X release, and enters `ml::mainLoop()`.
Startup failures print a debug message and return `1`.

The display initialization error currently names “audio” in its debug message;
preserve or correct this only as part of a focused startup diagnostic change.

## Welcome flow

The welcome screen is rendered near the end of `Setup.cpp`. Button state is
polled; the flow continues after A, B, or X is released. Button-specific
selection behavior should be traced in `Setup.cpp` and the welcome bitmap/menu
code before changing it.

## Main loop

`MainLoop.cpp::mainLoop()`:

1. updates input
2. initializes frame timing
3. selects navbar menu 0
4. processes display events
5. on approximately 16 ms intervals, updates buttons and pet
6. clears/renders world and UI
7. presents a frame

Input edge and held-state semantics belong to `drivers/input/`; do not infer
them solely from call sites.

## Task starting points

- Welcome/button behavior: `Setup.cpp`, `drivers/input/`, welcome bitmaps
- World frame/render order: `MainLoop.cpp`
- Shared objects: `Instances.h/.cpp`
- Pet state or behavior: `pet/Pet.h`, `pet/Pet.cpp`, `pet/BehaviorTree.*`
- Navbar/menu: `ui/navbar/`, `ui/general/`; plaza/menu 2 is owned by
  `ui/plaza/` and uses the navbar rocker for vertical world scrolling. The
  plaza's left/right navbar buttons enter the nearest building with a linked
  menu; decorative objects use no linked menu. Building entry first animates
  the player from the normal screen center to the object's entry position,
  offset by that object's entry offsets, then opens the linked menu. Patterned
  tile maps draw over the cobblestone and scroll with the rest of the world.
- Storage: `drivers/storage/` and [storage.md](storage.md)
- Platform/backend: `drivers/Platform.h` and `drivers/*/<platform>/`
- Graphics: [assets.md](assets.md)

