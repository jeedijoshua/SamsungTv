# Phase 2 dependency manifest

| Dependency | Use | Distribution status |
|---|---|---|
| C++17 standard library | Native services and bounded in-memory state | Toolchain runtime |
| Qt Core, Gui, QML, Quick, Network, Test | Existing application, native host snapshots, HTTP transport class, tests | Existing Qt installation; Qt license obligations apply |
| Qt Multimedia | Existing optional wallpaper plus on-demand local audio/video player on Qt 6 | Already installed on the development host; optional at build time; target codec and license support unverified |
| macOS CoreAudio/CoreFoundation | Optional development-host output capability detection and controls | System frameworks, macOS only |
| Linux procfs/sysinfo | Read-only generic Linux system facts | Kernel interfaces; no package dependency |

No new package, paid API, browser engine, QR generator, GStreamer, ALSA library, firmware binary or external runtime was added. The LAN transport is compiled but remains dormant in normal launches. Review Qt distribution and codec terms before shipping a television image.
