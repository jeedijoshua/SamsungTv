# KantOS

KantOS is a native C++17 and Qt Quick television shell. The macOS build is a development environment for a future ARM32 Linux target. It does not touch a TV or firmware. The Phase 1.2 shell has a cinematic wallpaper, original application artwork, six-column launcher, floating Control Centre, recent use, configurable order, graphics quality modes, reduced motion and a local screen sharing demo. Streaming services remain unavailable until their runtimes and playback are verified.

## Run on macOS

Prerequisites: Qt 6 with Quick and Quick Controls 2, CMake, Ninja, and Apple Command Line Tools. The development machine used Qt 6.12.1.

```sh
cmake -S . -B build -G Ninja -DCMAKE_PREFIX_PATH=/opt/homebrew/opt/qt
cmake --build build
./build/kantos.app/Contents/MacOS/kantos
```

Use arrow keys to move, Enter to select, Escape or Backspace to go back, Home for launcher, C for Control Centre, O to arrange apps, F for fullscreen, M for mute, and + / − for demo volume. Mouse clicks are available for development. `--dev` shows keyboard hints; production mode hides them. Hardware operations are labeled demo or unavailable.

```sh
ctest --test-dir build --output-on-failure
```

See [build instructions](docs/BUILD.md), [architecture](docs/ARCHITECTURE.md), [screen sharing](docs/SCREEN_SHARING.md), [application compatibility](docs/APPLICATION_COMPATIBILITY.md), [testing](docs/TESTING.md), [security](docs/SECURITY.md), and [roadmap](docs/ROADMAP.md).

The [design system](docs/DESIGN_SYSTEM.md), [asset manifest](docs/ASSET_LICENSES.md), and [visual captures](docs/screenshots/home-full-hd.jpg) document the new shell. Application artwork is original and brand-agnostic; application names identify intended integrations and do not indicate official availability.
