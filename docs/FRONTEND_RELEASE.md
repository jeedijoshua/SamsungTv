# Frontend acceptance status — 26 December 2026

The frontend acceptance boundary covers the native Qt shell, local appearance and environment settings, weather logic, navigation, and accurate unavailable-service states. Physical television integration is a separate OS milestone.

This is a verified checkpoint, not a v1.0 freeze. The requested frontend criterion to inspect actual Premium video playback and loop edges remains unverified in the headless macOS host. No release tag is justified yet.

Implemented: exact KiranLillyMinnu♡ user-facing branding; remote-first launcher, clock and Control Centre path; persistent appearance and reduced-motion settings; Eco static, Balanced layered, Premium video with layered fallback; local cottage artwork; automatic time-of-day grading and editable persisted schedule; demo input, media and sharing routes; truthful unsupported app indicators. Remote & Devices now exposes the phone pairing service contract and its unavailable state. No listener or QR code is provided.

Implemented and verified: deterministic weather timeout, cache, persistence, rain and dry recovery tests; Eco, Balanced and Premium fallback rendering gates; reduced motion and interrupted Control Centre animation checks; directional navigation on settings routes, clock focus restoration, and modal isolation; Debug and Release tests; 18-route runtime smoke; and a 900-second navigation run with 9,000 actions. The 38 route captures were reviewed at both requested resolutions. The Environment schedule heading wrap and Home hero corner geometry were corrected.

Implemented but awaiting external verification: live Open-Meteo HTTPS on a network-enabled host and actual Premium video playback and loop quality in a macOS desktop session. AVFoundation aborts in this headless macOS environment; the frontend now selects the layered fallback before constructing the player. macOS display recording is unavailable in this session (`could not create image from display`); precise-timer animation assertions were used instead.

26 December focused verification: the normal desktop launch exited with code 134 during AppKit initialization (`PasteBoard` errors and `Connection invalid`), before a video frame could be observed. The offscreen `--video-smoke` fallback completed after 23 seconds with exit code 0; this is not evidence of actual video decoding. `--animation-smoke` passed, with intermediate Control Centre opacity 0.700628 and correct closed/reduced-motion states. Debug and Release CTest passed; `qmllint frontend/components/VideoWallpaper.qml` exited 0. A live weather request again failed at DNS resolution (`curl: (6) Could not resolve host: api.open-meteo.com`). No actual weather response was observed in this session.

Normal-launch wallpaper root cause: the Mac's saved profile was Eco (`visual.graphicsQuality=0`), whereas `--video-smoke` temporarily selected Premium. The Mac's saved profile is now Premium (`2`) with animated wallpaper enabled. The full QML `--wallpaper-regression` verifies the normal preference binding, bundled MP4, suspension and failure fallback; Debug/Release CTest pass. Desktop video frames and loop quality remain unverified in this execution environment, so the v1.0 tag remains withheld.

Latest wallpaper continuity checkpoint: Premium retains one media player while the window is minimized and pauses/resumes decoding; navigation and environment changes leave it alone. The earlier AVFoundation limitation is now bypassed for *offline asset preparation* by installed FFmpeg. The original 240-frame source pans across its entire 10 seconds; its direct endpoint has a large visual jump, while a 0.5-second crossfade visibly doubles the cottage and dock. `cmake/prepare-wallpaper.sh` now packages a 478-frame, 19.917-second forward-and-reverse H.264 loop with a first-frame-matched still image. The reversal of smoke, water and camera motion at the midpoint is a visual compromise that needs desktop review. Offline edge inspection and decode checks do not establish gapless playback by Qt Multimedia. Ten visible loop boundaries and real video CPU/RSS/frame measurements remain mandatory desktop acceptance work.

Unresolved frontend defect: none found in the tested offscreen configuration. Premium video remains an unverified frontend acceptance item. QML lint still reports context-property and delegate-scope warnings but exits successfully. Samsung IR, HDMI, graphics/audio/video drivers, authenticated phone remote, screen-sharing receiver, and certified app runtimes remain future OS work. No physical TV claims are made.

Final route captures: [720p and 1080p](screenshots/release/). Exact launch command from repository root: `./build/release/kantos.app/Contents/MacOS/kantos --dev`.

## Manual desktop release gate

Run these commands in a normal logged-in macOS Terminal, not a headless or remote shell:

```sh
cd /Users/joshua/Documents/Skills/KantOS
./build/release/kantos.app/Contents/MacOS/kantos --video-smoke --dev
```

The 23-second smoke run temporarily selects Premium and restores preferences before exit. Enter skips the splash. Watch at least three complete cottage loops on Home. Confirm motion is visible, the image fills 16:9 without distortion, loop boundaries do not show black frames/flicker/pauses, and no sound plays. While it is running, use arrows, Up from the top application row, Enter on the clock and Escape from Control Centre. Confirm focus returns to the clock. For longer inspection launch with `--dev`, choose Settings → Display & picture → Performance profile → Premium, ensure Animated wallpaper is On, and switch Eco/Balanced/Premium repeatedly. Minimize and restore the window, and watch memory in Activity Monitor for growth after repeated mode changes. A decoder failure should leave the cottage image and layered effects visible.

For live weather, in Settings → Display & picture → Environment schedule → Weather set latitude/longitude with Left/Right before enabling Weather environment, then enable it. Confirm the status changes to `Updated · Open-Meteo` on a working network; observe rain only for actual rain/showers and return to the scheduled environment after a dry response. Disconnect the network and verify cached rain is used for up to two hours before schedule fallback. This is manual acceptance; the deterministic weather lifecycle is already tested.

Record the observed video loop, playback state, weather status, date and host in this document. Create the exact release commit and local `frontend-v1.0` tag only after the Premium video gate passes. This execution session exited before GUI initialization with AppKit/pasteboard connection errors, so these observations cannot be supplied here.

For the new 19.917-second asset, launch the **normal** frontend with `./build/release/kantos.app/Contents/MacOS/kantos --dev`, confirm the diagnostics say `Wallpaper profile: Premium`, `requested: true`, `assetBundled: true`, `loaderActive: true`, then observe at least 10 full boundaries (200 seconds). Also inspect the direction change halfway through each cycle. Navigate Home, Settings and Control Centre during playback, and check that no video restart or black frame appears. If the motion reversal is unacceptable, a new genuinely loopable source is needed; the original moving source cannot meet both a static-camera seam and forward-only motion with a simple crossfade.
