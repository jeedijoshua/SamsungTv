# Frontend acceptance status — 26 December 2026

The frontend acceptance boundary covers the native Qt shell, local appearance and environment settings, weather logic, navigation, and accurate unavailable-service states. Physical television integration is a separate OS milestone.

This is a verified checkpoint, not a v1.0 freeze. The requested frontend criterion to inspect actual Premium video playback and loop edges remains unverified in the headless macOS host. No release tag is justified yet.

Implemented: exact KiranLillyMinnu♡ user-facing branding; remote-first launcher, clock and Control Centre path; persistent appearance and reduced-motion settings; Eco static, Balanced layered, Premium video with layered fallback; local cottage artwork; automatic time-of-day grading and editable persisted schedule; demo input, media and sharing routes; truthful unsupported app indicators. Remote & Devices now exposes the phone pairing service contract and its unavailable state. No listener or QR code is provided.

Implemented and verified: deterministic weather timeout, cache, persistence, rain and dry recovery tests; Eco, Balanced and Premium fallback rendering gates; reduced motion and interrupted Control Centre animation checks; directional navigation on settings routes, clock focus restoration, and modal isolation; Debug and Release tests; 18-route runtime smoke; and a 900-second navigation run with 9,000 actions. The 38 route captures were reviewed at both requested resolutions. The Environment schedule heading wrap and Home hero corner geometry were corrected.

Implemented but awaiting external verification: live Open-Meteo HTTPS on a network-enabled host and actual Premium video playback and loop quality in a macOS desktop session. AVFoundation aborts in this headless macOS environment; the frontend now selects the layered fallback before constructing the player. macOS display recording is unavailable in this session (`could not create image from display`); precise-timer animation assertions were used instead.

Unresolved frontend defect: none found in the tested offscreen configuration. Premium video remains an unverified frontend acceptance item. QML lint still reports context-property and delegate-scope warnings but exits successfully. Samsung IR, HDMI, graphics/audio/video drivers, authenticated phone remote, screen-sharing receiver, and certified app runtimes remain future OS work. No physical TV claims are made.

Final route captures: [720p and 1080p](screenshots/release/). Exact launch command from repository root: `./build/release/kantos.app/Contents/MacOS/kantos --dev`.
