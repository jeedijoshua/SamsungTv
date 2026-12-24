# Build and verification

## macOS

Install only missing prerequisites: CMake, Ninja, Apple Command Line Tools, and Qt 6 modules Core, Gui, Qml, Quick, QuickControls2 and Test. This machine already had those tools. Configure, build, test, and launch:

```sh
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug -DCMAKE_PREFIX_PATH=/opt/homebrew/opt/qt
cmake --build build -j 4
ctest --test-dir build --output-on-failure
./build/kantos.app/Contents/MacOS/kantos
```

For a different Qt prefix, set `CMAKE_PREFIX_PATH` accordingly. Release builds can use `-DCMAKE_BUILD_TYPE=Release`. CMake has a Qt 5.15 resource path and QML uses QtQuick 2.15 imports, but Qt 5.15 was not installed or tested here.

## Manual checks

Enter from splash. Visit Home, Applications, Inputs, Media, Quick Settings, Settings, Network, Display & Picture, Sound, Storage, System Information, Security & Privacy and Power. Use arrows and Enter on cards/rows. Use Escape or Backspace and verify the previous card remains focused. Press Home from a nested screen. Press M and + / − and verify demo feedback. Click a tile with the mouse during development. Switch screens repeatedly and confirm no blank view or crash.

The automated core tests cover routes, focus restoration, directional bounds, history clearing, mock validation, and simulated actions. Hardware functions, ARM performance, and Qt 5.15 compatibility remain untested.
