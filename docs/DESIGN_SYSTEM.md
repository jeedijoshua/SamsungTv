# KantOS visual and motion system

The shell uses an original cinematic landscape, dark surfaces, Inter typography, and a six-column launcher at 1920 × 1080. tvOS informs spacing and remote interaction; no Apple assets, fonts, or code are bundled. `ThemeTokens.qml` is the source for colors, spacing, radii, text scale, tile dimensions, and television-safe margins. `MotionTokens.qml` defines focus, press, page, panel, notification, and launch timings. Components consume the tokens rather than maintaining their own palettes.

The home screen presents a compact status bar, a context shelf, 12 tiles, and recent apps. Application tiles share a 320:173 artwork ratio, focused scale of 1.075, outline, elevation, and a visible label. `FocusSurface`, `ApplicationTile`, `SystemIcon`, `ToggleControl`, `VolumeSlider`, `NotificationOverlay`, and `SystemDialog` provide repeated behavior. The floating Control Centre is a modal overlay with its own focus index; it does not change route history. Back restores the underlying screen's focus.

Focus transitions target 210 ms, press 120 ms, page 250 ms, panel 290 ms, notification 220 ms, and app launch 310 ms. Animations are interruptible through the current state and do not run while idle. Reduced motion and graphics quality are persisted in `UserPreferences`. Low quality shortens animations and replaces the wallpaper with a flat surface; Balanced uses transform and opacity effects; High permits the stronger focus shadow. These modes are software policy choices, not hardware detection.

Wallpaper variants Dusk and Nocturne are bundled SVGs. All pictograms and application art are local SVGs sized to limit texture use. There is no dynamic blur or shader effect. The UI scales from a 1280 × 720 logical canvas and uses safe margins. Qt Quick software rendering remains a test target; actual ARM32 pacing and memory must be measured on a device before optimization claims.

Accessibility relies on strong focus contrast, keyboard/remote operation, large labels, reversible motion, and reduced motion. Branding/artwork may be replaced only after verifying redistribution rights and trademark presentation. See [asset manifest](ASSET_LICENSES.md).
