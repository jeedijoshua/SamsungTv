# Testing record

Baseline: `092672a`, clean working tree, core CTest passed before changes.

Core regression tests cover baseline navigation and mock validation, registry ordering and invalid IDs, supported/unsupported launch behavior, order and recent persistence, screen sharing authorization/rejection/connection/disconnect/error, and reduced-motion persistence. The GUI smoke mode visits all post-splash routes and reports QML load errors to stderr. GUI captures use `--capture`; output is `/private/tmp/kantos-home.png` and is excluded from Git.

Measured on the Apple Silicon macOS host with the Release binary before the legacy Quick Settings alias was added: `/usr/bin/time -l ... --smoke` reported **155,828,224 bytes maximum resident set size** (about 148.6 MiB) while visiting 14 routes. This is a desktop process measurement, not launcher-only memory on ARM32. `/usr/bin/time -l ... --capture` reported 189,677,568 bytes (about 180.9 MiB), including window capture. Frame rate and ARM memory were not measured. The captures of Home, Control Centre and Screen Sharing were visually inspected at the 1280 × 720 logical window size. macOS screen capture was unavailable; Qt window capture succeeded.

Release fullscreen capture succeeded at 3420 × 2148 physical pixels on the development display. Qt Quick software rendering completed the pre-alias 14-route smoke run. Static `qmllint` reports unqualified access warnings from dynamic context properties and nested QML delegates; these remain open and are distinct from runtime warnings. The GUI smoke run emitted no QML runtime warnings. `clang-format` and `clang-tidy` executables were unavailable on the host, so their configured checks were not run.

Run:

```sh
cmake --build build -j 4
ctest --test-dir build --output-on-failure
./build/kantos.app/Contents/MacOS/kantos --smoke
./build/kantos.app/Contents/MacOS/kantos --capture
```

Manual input checks: arrows, Enter, Escape, Backspace, Home, C (Control Centre), O (organize), F (fullscreen), M, + and −. Check focus after Back; unavailable app reasons; Control Centre status; demo sharing authorization and disconnect; window resize and fullscreen. Hardware behavior, real receiver streaming, DRM playback and ARM32 frame rate remain untested.
