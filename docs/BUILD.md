# Build and verification

## macOS

Install only missing prerequisites: CMake, Ninja, Apple Command Line Tools, and Qt 6 modules Core, Gui, Qml, Quick, QuickControls2 and Test. This machine already had those tools. Configure, build, test, and launch:

```sh
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug -DCMAKE_PREFIX_PATH=/opt/homebrew/opt/qt
cmake --build build -j 4
ctest --test-dir build --output-on-failure
./build/kantos.app/Contents/MacOS/kantos
```

For a different Qt prefix, set `CMAKE_PREFIX_PATH` accordingly. Presets are also available: `cmake --preset mac-debug -DCMAKE_PREFIX_PATH=/opt/homebrew/opt/qt`, `cmake --build --preset mac-debug`, and `ctest --preset mac-debug`. Use `mac-release` for Release. CMake has a Qt 5.15 resource path and QML uses QtQuick 2.15 imports, but Qt 5.15 was not installed or tested here. C++ compiles with `-Wall -Wextra -Wpedantic`. `.clang-format` and `.clang-tidy` are configured but the executables were not installed on this host; those checks were not run. No package was installed for this phase.

## Manual checks

Enter from splash. Visit Home, Applications, Inputs, Media, Quick Settings, Settings, Network, Display & Picture, Sound, Storage, System Information, Security & Privacy and Power. Use arrows and Enter on cards/rows. Use Escape or Backspace and verify the previous card remains focused. Press Home from a nested screen. Press M and + / − and verify demo feedback. Click a tile with the mouse during development. Switch screens repeatedly and confirm no blank view or crash.

The automated core tests cover routes, focus restoration, directional bounds, history clearing, overlay lifecycle, mock validation, registry ordering and lifecycle, sharing authorization and error recovery, and settings persistence. `--smoke` visits the post-splash routes and reports frame-swap intervals. `--capture` saves a rendered window to `/private/tmp/kantos-home.png`; `--capture-hd` captures a 1920 × 1080 logical preview. `cmake/capture-screens.sh` exports the documented visual states to `docs/screenshots/`. Hardware functions, ARM performance, real streaming, and Qt 5.15 compatibility remain untested.
