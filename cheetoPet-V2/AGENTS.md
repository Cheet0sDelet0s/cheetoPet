# cheetoPet-V2 agent instructions

## Layout and working directory

- Run software commands from this directory. PC save paths are relative to the
  process working directory (for example `saves/internal.eeprom`).
- `Setup.cpp` is the startup entry point and `MainLoop.cpp` contains the main
  frame loop for both PC and ESP32.
- `Instances.h/.cpp` owns and exposes shared device, pet, UI, and player
  objects.
- `drivers/Platform.h` selects the platform backend through `PLATFORM_PC` or
  `PLATFORM_ESP32`.
- `disabled/` is not included by the normal build.

## Build

The authoritative PC build is C++20:

```sh
cd cheetoPet-V2
./build.sh
```

Use `./build.sh --check` for a build-only validation that does not run the
application. GNU Make, `g++`, SDL2 development tools (`sdl2-config`), and the
corresponding SDL2 libraries are required.

Always report whether validation was run and its result. The PC build can open
a window and may require display/audio/device availability.

## Code conventions

- Include what a source file uses; avoid relying only on transitive headers.
- Match existing namespace and capitalization conventions. Public interfaces
  and concrete platform implementations are commonly grouped by subsystem.
- Keep frame updates and rendering conventions consistent with nearby code.
- Fixed-width types are used in several hardware-facing and state structures;
  do not change an ABI/layout assumption casually.
- ESP32 support is incomplete (including RTC placeholder names). Do not invent
  or replace unresolved hardware interfaces unless the task is specifically for
  ESP32.
- Assume all code except PC-specific driver code will be running on an ESP32 S3,
  with 512KB of RAM and 8MB of flash.

## Dirty worktree policy

The repository may contain unrelated dirty or untracked files. Inspect status
before editing, avoid unrelated files, and do not revert user changes.
Generated headers under `bitmaps/` and source assets under `sprites/` are
coupled: modify both or regenerate only when explicitly in scope.

## Architecture and documentation

- Update `docs/architecture.md` for ownership, startup, or cross-subsystem
  dependency changes.
- Update `docs/runtime-flows.md` for entry-point or frame-loop changes.
- Update `docs/storage.md` for save format or storage ownership changes.
- Update `docs/assets.md` for the asset pipeline or generated-header policy.

