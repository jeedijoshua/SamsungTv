# KantOS · Phase 1

KantOS is a native C++17 and Qt Quick smart TV frontend. This repository is a **macOS desktop preview** with simulated hardware services. It does not touch a TV, firmware, bootloader, or physical input.

## Run on macOS

Prerequisites: Qt 6 with Quick and Quick Controls 2, CMake, Ninja, and Apple Command Line Tools. The development machine used Qt 6.12.1.

```sh
cmake -S . -B build -G Ninja -DCMAKE_PREFIX_PATH=/opt/homebrew/opt/qt
cmake --build build
./build/kantos.app/Contents/MacOS/kantos
```

Use arrow keys to move, Enter to select, Escape or Backspace to go back, Home for launcher, M for mute, and + / − for volume. Mouse clicks are available for development. All input, network, media, display, audio, storage, and power information is labeled as demo or unavailable where appropriate.

```sh
ctest --test-dir build --output-on-failure
```

See [build instructions](docs/BUILD.md), [architecture](docs/ARCHITECTURE.md), [security](docs/SECURITY.md), and [roadmap](docs/ROADMAP.md).
