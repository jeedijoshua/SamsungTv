# KantOS visual and motion system

## Frozen Liquid Glass material · 27 December 2026

`GlassSurface.qml` is the single lightweight material component. `ThemeTokens.qml` supplies neutral foundations (`#151C26`), ivory text (`#F7F4EF`), champagne focus (`#F3C995`) and warm specular edges. Its predefined Morning, Day, Evening, Night and Rain density values update only with the existing environment state. Three vertical color stops and a one-pixel reflection approximate optical depth; no live blur, framebuffer sampling, shader or extra video decoder is used. The root Control Centre scrim now fades with the overlay in both directions.

Premium uses the three-stop material on every glass surface. Balanced limits it to prominent, modal and focused surfaces. Eco uses a translucent foundation and fine border without the gradient or reflection. All modes retain the approved geometry, artwork, font and seven-card dock. Shared color transitions use the persisted graphics mode and reduced-motion preference; focus transitions use the existing motion tokens. This is the visual freeze; later changes should address integration, accessibility, compatibility or defects.

Final [Home, Settings and Control Centre captures](screenshots/glass-freeze/) were inspected at 1280 × 720 and 1920 × 1080. Morning, Day, Evening, Night, Rain and a long-date stress capture were inspected at 720p; Day and Rain also at 1080p. The status date truncates inside its allotted region for an unusually long locale string.

## Previous material checkpoint · 27 December 2026

`GlassSurface.qml` is the shared neutral material for the navigation capsule, active tab, status group, Home hero, application dock, circular icon wells, quick tools, recent footer, Settings rows, Control Centre, dialog and notification. The checkpoint established a three-stop vertical gradient and a one-pixel top reflection without blur, framebuffer capture or a shader. Modal panels use a denser neutral gradient to keep controls readable over the wallpaper. The existing application art and icon colors are unchanged. The frozen palette and profile rules are specified above.

Eco disables the material gradient and top reflection, while Balanced and Premium retain a static reflection with different opacity. Focus and press motion still use the existing interruptible duration tokens; reduced motion applies to the material color and border transitions. The approved layout, seven-column dock, wallpaper and service boundaries are unchanged.

The shell uses the original cottage landscape, Twilight Glass surfaces, and bundled Inter typography. A single root-owned `GlobalHeader` remains mounted on normal shell routes. Home has a selected-app hero, seven-card dock, six quick tools, and compact footer; the 12-app library retains the configurable six-column arrangement. tvOS informs spacing and remote interaction; no Apple assets, fonts, or code are bundled. `ThemeTokens.qml` supplies shared colors and geometry, `MotionTokens.qml` supplies motion timing, and `IconRegistry.qml` maps semantic icons to local SVGs.

Home's fixed dock exposes six named applications and an Apps library entry. Library tiles use the original local nameplates. `FocusSurface`, `ApplicationTile`, `SystemIcon`, `ToggleControl`, `VolumeSlider`, `NotificationOverlay`, and `SystemDialog` provide repeated behavior. The Control Centre is modal and does not change route history; Back restores the underlying focus.

Focus transitions target 175 ms, press 120 ms, page 250 ms, panel 300 ms, notification 200 ms, and app launch 310 ms. Animations are interruptible through the current state and do not run while idle. Reduced motion and graphics quality are persisted in `UserPreferences`. Eco uses a static wallpaper, Balanced uses lightweight layered motion, and Premium requests the bundled video with an automatic fallback. These modes are software policy choices, not proof of target hardware support.

Wallpaper variants Dusk and Nocturne are bundled SVGs. All pictograms and application art are local SVGs sized to limit texture use. There is no dynamic blur or shader effect. The UI scales from a 1280 × 720 logical canvas and uses safe margins. Qt Quick software rendering remains a test target; actual ARM32 pacing and memory must be measured on a device before optimization claims.

Accessibility relies on strong focus contrast, keyboard/remote operation, large labels, reversible motion, and reduced motion. Branding/artwork may be replaced only after verifying redistribution rights and trademark presentation. See [asset manifest](ASSET_LICENSES.md).
