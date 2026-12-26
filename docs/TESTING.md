# Testing record

## 26 December frontend completion

Debug and Release core CTest pass. Weather tests inject a deterministic network manager, clock, settings file and timeout to cover rain/dry responses, timeout, cached offline rain, expiry, invalid responses and persistence. `--interaction-smoke` checks clock/Control Centre focus restoration, input and settings focus transfer, 560 directional actions over 14 routes, and modal isolation. `--animation-smoke` verifies profile and reduced-motion gates plus interrupted Control Centre opening with precise timers; observed partial opacity 0.705, closed 0, reduced-motion open 1. The 18-route smoke visited all listed routes with 114 frame intervals (median 15 ms, p95 19 ms, maximum 28 ms).

`cmake/audit-captures.sh` produced 38 Qt captures for 19 routes at 1280 × 720 and 1920 × 1080 in `docs/screenshots/release/`. Routes were inspected for text, margins, focus and glass edges. The heading wrap and Home hero corner were fixed. The 15-minute stability run completed; see PERFORMANCE.md. `qmllint` exits 0 with remaining dynamic context-property/delegate warnings. Native macOS display recording failed (`could not create image from display`), so no video recording was captured. Live weather DNS and desktop video decoding await external verification.

Wallpaper asset preparation on 26 December 2026 used FFmpeg 9.1. The original source was verified as 1280 × 720, 24 FPS, 240 frames with AAC audio. A direct endpoint differs strongly; a 0.5-second blend produced visible double geometry. The chosen forward-and-reverse derivative has 478 frames, 19.917 seconds, H.264 yuv420p, constant 24 FPS, no audio, and fast-start metadata. The first and last frames were inspected offline; their 160 × 90 RGB mean absolute difference was 1.27 versus 15.88 for the original endpoint. Full-frame decoding reported no errors. These are asset checks only; Qt desktop video playback and 10 visible loop boundaries still need manual acceptance.

After packaging, the Release rebuild passed, `ctest --preset mac-release --output-on-failure` passed (1 suite), and the full offscreen `--wallpaper-regression --dev` exited 0 with `Normal wallpaper policy regression: passed backendAvailable false`. FFmpeg decoded ten consecutive repetitions without errors; `blackdetect` reported no black intervals in the asset. This does not test Qt loop timing. The exact normal desktop launch aborted before Qt playback, exit -6, with macOS PasteBoard and `com.apple.hiservices-xpcservice` connection errors. Desktop video playback was therefore not observed here.

Master refinement regression: Debug and Release builds and CTest passed with deterministic time/date formatting, midnight rollover, timezone switching and persisted clock preferences. The offscreen `--interaction-smoke` passed the combined clock/date focus, Control Centre activation and Back restoration, hero-content persistence, environmental shade bindings, and 560 directional actions. The final extended `--animation-smoke` passed interrupted Control Centre animation (opening opacity 0.768758, closed 0), reduced motion (open 1), and shade transition (intermediate 0.288, settled 0.48). The full `--wallpaper-regression` passed. `qmllint` exits 0 for the changed components; the new ClockDateHeader has no lint warnings. Existing dynamic context-property warnings remain in Main and WallpaperSurface. Twenty-two refinement screenshots cover Home, clock focus, a long date stress case, Control Centre, System information, Date & time and five environmental modes at 720p/1080p; the affected layout and header focus were visually inspected. The exact normal GUI command still aborts at AppKit startup in this session, so live video playback and ten visible loop boundaries remain unverified.

## 25 December 2026 checkpoint

Debug and Release builds and core CTest passed after adding configurable environment boundaries and Remote & Devices. Offscreen interaction smoke passed the clock → Control Centre → Back focus path. Release route smoke visited 17 screens; frame swap intervals were median 15 ms, p95 18 ms, max 20 ms across 108 samples. The application completed; `/usr/bin/time -l` returned 1 because `sysctl kern.clockrate` was blocked by the managed host. A 1920 × 1080 Remote & Devices Qt capture succeeded and was visually inspected. `qmllint` found no syntax errors but still reports dynamic context property warnings. The full two-resolution audit, sustained run and recordings are incomplete; see [remaining work](REMAINING_WORK.md).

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

## Phase 1.2 verification · 24 December 2026

Debug and Release builds completed with AppleClang 21, Qt 6.12.1, CMake and Ninja. `ctest --preset mac-debug` and `ctest --preset mac-release` each passed the `kantos_core` suite (10 Qt Test functions). The new cases cover overlay focus persistence and rapid toggling, and graphics quality/wallpaper persistence plus invalid values. `--smoke` visited 15 routes without a QML runtime warning. `--interaction-smoke` exercises launch, overlay input, rapid overlay toggles, Back focus restoration and Home while transitions are active. The software-rendering smoke run also visited 15 routes.

On the Mac Release smoke run, `/usr/bin/time -l` reported **221,691,904 bytes maximum resident set size** (211.4 MiB), 1.89 seconds elapsed, 0.41 seconds user CPU and 0.17 seconds system CPU. Qt `frameSwapped` intervals across 78 samples were 16 ms median, 20 ms p95 and 82 ms maximum. The software-rendering run reported 74 samples, 16 ms median, 19 ms p95 and 100 ms maximum. These are short route-switch smoke measurements on macOS; they are not sustained frame-rate, render-duration, or ARM32 measurements. The embedded 60 FPS and under-100 MiB goals remain unverified.

Qt window captures were inspected for Full HD Home, windowed Home, focused tile, floating Control Centre, Settings, Screen Sharing, compact notification, authorization and power dialogs, launch and return transition frames, and fullscreen. Files are under [`docs/screenshots/`](screenshots/home-full-hd.jpg). The app's Qt capture path succeeded; macOS display capture was unavailable. `qmllint` exited 0 with no syntax errors but produced numerous unqualified-access warnings from context properties and delegate scope. These warnings remain open. `clang-format` and `clang-tidy` are not installed on this host. No ARM32 device, actual sender, or streaming playback was tested.
