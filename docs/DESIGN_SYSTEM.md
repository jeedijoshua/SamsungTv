# KantOS visual and motion system

## Final glass material refinement · 27 December 2026

`GlassSurface.qml` is the shared neutral material for the navigation capsule, active tab, status group, Home hero, application dock, circular icon wells, quick tools, recent footer, Settings rows, Control Centre, dialog and notification. The `ThemeTokens` palette now uses a dark `#101820` foundation, white and warm specular edges, and a champagne focus border. The material uses one three-stop vertical gradient and a one-pixel top reflection; it does not use blur, framebuffer capture or a shader. Modal panels use a denser neutral gradient to keep controls readable over the wallpaper. The existing application art and icon colors are unchanged.

Eco disables the material gradient and top reflection, while Balanced and Premium retain a static reflection with different opacity. Focus and press motion still use the existing interruptible duration tokens; reduced motion applies to the material color and border transitions. Morning and Day use a slightly denser neutral foundation than darker environments through shared tokens, with a 320 ms color transition. The approved layout, seven-column dock, wallpaper and service boundaries are unchanged.

The shell uses the original cottage landscape, Twilight Glass surfaces, and bundled Inter typography. A single root-owned `GlobalHeader` remains mounted on normal shell routes. Home has a selected-app hero, seven-card dock, six quick tools, and compact footer; the 12-app library retains the configurable six-column arrangement. tvOS informs spacing and remote interaction; no Apple assets, fonts, or code are bundled. `ThemeTokens.qml` supplies shared colors and geometry, `MotionTokens.qml` supplies motion timing, and `IconRegistry.qml` maps semantic icons to local SVGs.

Home's fixed dock exposes six named applications and an Apps library entry. Library tiles use the original local nameplates. `FocusSurface`, `ApplicationTile`, `SystemIcon`, `ToggleControl`, `VolumeSlider`, `NotificationOverlay`, and `SystemDialog` provide repeated behavior. The Control Centre is modal and does not change route history; Back restores the underlying focus.

Focus transitions target 175 ms, press 120 ms, page 250 ms, panel 300 ms, notification 200 ms, and app launch 310 ms. Animations are interruptible through the current state and do not run while idle. Reduced motion and graphics quality are persisted in `UserPreferences`. Eco uses a static wallpaper, Balanced uses lightweight layered motion, and Premium requests the bundled video with an automatic fallback. These modes are software policy choices, not proof of target hardware support.

Wallpaper variants Dusk and Nocturne are bundled SVGs. All pictograms and application art are local SVGs sized to limit texture use. There is no dynamic blur or shader effect. The UI scales from a 1280 × 720 logical canvas and uses safe margins. Qt Quick software rendering remains a test target; actual ARM32 pacing and memory must be measured on a device before optimization claims.

Accessibility relies on strong focus contrast, keyboard/remote operation, large labels, reversible motion, and reduced motion. Branding/artwork may be replaced only after verifying redistribution rights and trademark presentation. See [asset manifest](ASSET_LICENSES.md).
