# cheetoPet-V2

cheetoPet-V2 is a C++20 virtual-pet application with a PC/SDL2 backend and
placeholder/partial ESP32 backends.

## Quick start

The supported working directory is this project directory:

```sh
cd /path/to/cheetoPet/cheetoPet-V2
./build.sh
```

The script uses Make to compile `.cpp` files in parallel and link
`cheetoPet-V2`, then runs the executable. Incremental builds reuse unchanged
object files. By default the script uses the available CPU count; set
`BUILD_JOBS` to override it:

```sh
BUILD_JOBS=4 ./build.sh --check
```

Use build-only validation without starting the program:

```sh
./build.sh --check
```

Run `./build.sh --help` for options.

## Prerequisites

- GNU Make
- A C++20 compiler (the build script uses `g++`)
- SDL2 development tools and libraries discoverable by `sdl2-config`
- Python 3 and Pillow for the bitmap asset generator

## Platform status

`PLATFORM_PC` is the maintained build target. `PLATFORM_ESP32` is not currently
complete: unresolved RTC names and incomplete driver surface prevent relying on
it as a supported build.

Platform selection is in `drivers/Platform.h`. The display reports a native
240×320 logical surface; documentation should not claim 240×280 unless an
implementation or product decision is changed.

## Repository map

- `Setup.cpp`, `MainLoop.cpp`: startup and frame loop
- `Instances.h/.cpp`: shared object ownership and global namespaces
- `pet/`: pet state and behavior-tree code
- `ui/`: navbar and menus
- `items/`, `player/`: items and player state
- `drivers/`: platform interfaces and PC/ESP32 implementations
- `sprites/`, `bitmaps/`: source assets and generated C++ headers
- `docs/`: architecture and task-oriented development guides

## Documentation

- [Architecture](docs/architecture.md)
- [Runtime flows](docs/runtime-flows.md)
- [Development and build guide](docs/development.md)
- [Subsystem/task guide](docs/task-guide.md)
- [Storage](docs/storage.md)
- [Assets](docs/assets.md)
- [Contributing](docs/contributing.md)

