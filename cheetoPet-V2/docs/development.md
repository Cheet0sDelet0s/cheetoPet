# Development and build guide

## Authoritative build

Run from `cheetoPet-V2/`:

```sh
./build.sh
```

The script uses the Makefile to compile C++20 sources in parallel with
`-Wall -Wextra -pedantic`, define `PLATFORM_PC`, exclude `disabled/*`, and
link SDL2. It then runs the executable. Incremental builds reuse unchanged
object files. The default job count is the available CPU count; override it
with `BUILD_JOBS`, for example `BUILD_JOBS=4 ./build.sh --check`.

For build-only validation:

```sh
./build.sh --check
# equivalent
./build.sh --build-only
```

`build.sh` is the project entry point and delegates compilation to `Makefile`.
Update `Makefile` if compile/link requirements change.

## Dependencies

On Debian/Ubuntu-like systems, typical packages include GNU Make, a C++ compiler,
SDL2 development packages, and Python/Pillow. Package names vary by distribution.
Confirm `make`, `g++`, `sdl2-config`, and `python3` are available before
diagnosing project code.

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

