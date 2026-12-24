# KantOS engineering rules

- Maintain C++17, CMake/Ninja, native Qt Quick and QML, and a modular frontend/core/services/platform split. Keep Qt 6 desktop support and avoid Qt 6-only QML features where Qt 5.15 compatibility is practical.
- Keep hardware access behind the ten service interfaces in `services/ServiceInterfaces.h`. UI code must never call a shell, access firmware, or directly control devices. All Phase 1 behavior is mock behavior and must be labeled as such.
- Do not run the frontend as root. Do not add network listeners, telemetry, secrets, arbitrary code execution, firmware flashing, bootloader changes, or secure boot bypass. Design later application services around explicit permissions and signed updates.
- Preserve remote-first directional navigation, visible focus, focus restoration, Home/Back behavior, and keyboard mappings. Mouse is for development.
- Optimize for ARMv7 and 1.5 GiB configured RAM: small assets, no blur, no continuous effects, lazy loading when needed, no blocking UI calls. Target under 100 MiB launcher memory and 60 FPS only after measuring on target hardware. Never claim ARM performance based on desktop results.
- Build and run tests after changes. Keep firmware, extracted binaries, build output, and secrets outside version control. Never modify a physical TV as part of this repository's Phase 1.
