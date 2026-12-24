# KantOS

KantOS is a native C++17 and Qt Quick television shell. The macOS build is a development environment for a future ARM32 Linux target. It does not touch a TV or firmware. The current shell has an original app grid, Control Centre, recent use, configurable order, reduced motion and a local screen sharing demo. Streaming services remain unavailable until their runtimes and playback are verified.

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
