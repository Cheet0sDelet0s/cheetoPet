# Development and build guide

## Authoritative build

Run from `cheetoPet-V2/`:

```sh
./build.sh
```

The script compiles C++20 sources with `-Wall -Wextra -pedantic`, defines
`PLATFORM_PC`, includes sources except `disabled/*`, and links SDL2. It then
runs the executable.

For build-only validation:

```sh
./build.sh --check
# equivalent
./build.sh --build-only
```

The script is shell-based rather than a manifest-generated build. `build.sh`
should be updated if compile/link requirements change.

## Dependencies

On Debian/Ubuntu-like systems, typical packages include a C++ compiler, SDL2
development packages, and Python/Pillow. Package names vary by distribution.
Confirm `g++`, `sdl2-config`, and `python3` are available before diagnosing
project code.

## Working directory

Save files and relative source includes assume the project directory is the
process working directory. Run `./build.sh` from `cheetoPet-V2/` rather than
calling the executable from another directory if saves or assets are involved.

## PC display

`Display.h` defines native 240×320 dimensions. The README and other docs
should use this unless code or product requirements change.

## VS Code

Workspace settings define `PLATFORM_PC` and C++20 IntelliSense. If
SDL2/compiler includes are not discovered, verify system include setup and the
VS Code compiler/include configuration rather than adding machine-specific
absolute paths to shared settings.

## ESP32

ESP32 is not a supported PC build target yet. `Platform.h` contains unresolved
RTC names and potentially incomplete backend interfaces. Resolve the
ESP32 interface/target and its toolchain before documenting exact firmware
commands.

