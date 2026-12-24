# Frontend completion ledger

Checkpoint after 4517ca3. This is NOT final acceptance. No final integration commit is authorized by completion status yet.

| Requirement | Status / source | Verification and actual result | Remaining work |
|---|---|---|---|
| 1 Preserve baseline | Preserved branding, clock navigation, services, environment | Baseline and updated Release CTest passed | Rerun final GUI navigation after all changes |
| 2 Video wallpaper | VideoWallpaper.qml, optional Qt6 Multimedia, silent local MP4 | Mac playback state Playing; multiple position resets over 23 seconds | Record and visually inspect loop edges; test missing/corrupt media and obscured/standby transitions; measure decoding capability rather than infer hardware acceleration |
| 3 Layered alternative | AtmosphereLayer.qml: bounded lighting pulse and 24 rain streaks | Source implemented, not visually accepted | Verify animation, reduced motion, idle suspension; no clean water/cloud source layers available |
| 4 Environment | Existing automatic/manual grading and midnight tests preserved | Existing boundary tests pass | Persist configurable schedule; test timezone/system-clock changes and restart |
| 5 Weather | Provider terms researched only | Open-Meteo free API permits noncommercial use; commercial distribution needs different terms | Implement provider interface, Qt Network async HTTPS, location controls, bounded JSON/cache/timeouts/retries, rain mapping and deterministic tests |
| 6 Glass system | Existing shared translucent tokens preserved | Not re-audited | Consolidate glass primitives, intensity control, full readability audit |
| 7 Control Centre | Existing clock path preserved | Prior interaction test passed; not repeated in this checkpoint | Tune separate open/close timings; verify interruptions and unavailable-control explanations |
| 8 Motion | Existing transitions plus wallpaper grading preserved | No complete motion audit | Audit hero, volume, inputs, sharing, hidden animations and reduced motion |
| 9 Profiles | Eco static, Balanced layered, Premium video; selection persisted via graphicsQuality | Video playback verified on Mac | Verify all profile changes, fallback, compare CPU/RSS/frame pacing; hardware decoding is unverified |
| 10 Appearance settings | Animated toggle and profile are connected; environment/manual selection retained | Preference baseline tests pass | Schedule, weather location/enabled, independent quality and glass intensity controls; add persistence/invalid-value tests |
| 11 Artwork/home | Existing original fallback artwork retained | Existing provenance manifest | No rights-cleared official artwork acquired; inspect geometry at both sizes |
| 12 UI audit | Prior settings heading fix preserved | No fresh comprehensive screenshots | Capture 720p/1080p all screens, long strings, missing assets, Unicode, focus and transitions |
| 13 Embedded constraints | No packages installed; optional Multimedia; Qt5 static/layered fallback | Mac builds only | ARM32, GPU, decoder and 30/60 FPS unverified; no Tizen comparison claim |
| 14 Verification | Release CTest passed; playback measured | 23.82s elapsed, 1.74s user + 0.79s system, 179798016 bytes max RSS | Final Debug/Release tests, lint, recordings, startup/navigation latency, memory stability and profile comparison |
| 15 Checklist/checkpoint | This ledger | Actual results only | Continue remaining rows to acceptance |
| 16 Delivery | In progress | No remote push, no TV changes | Update architecture/design/security/performance docs, final captures and integration commit only after acceptance |

## Exact resumption order

1. Finish the pending Debug build; rebuild Release after the explicit signal-parameter fix. Run CTest for both.
2. Run `--video-smoke` again; confirm QML warning fixes and fallback connections. Video is silent by construction: export composition included only the original video track. Original source remains untouched.
3. Implement configurable schedule and persisted rendering/weather settings with tests before adding UI controls.
4. Implement WeatherProvider using Qt Network with noncommercial Open-Meteo attribution/terms, opt-in requests, bounded response size, timeout and hourly cache expiry. Inject test replies; do not fake production weather.
5. Complete appearance UI and glass/motion audit, then verify all failure/profile/remote paths.
6. Capture recordings/screenshots and measure each profile. Complete acceptance ledger, then create the exact requested final integration commit.

Open-Meteo terms: https://open-meteo.com/en/terms . Qt MediaPlayer contract: https://doc.qt.io/qt-6/qml-qtmultimedia-mediaplayer.html . No weather request has been added to the application at this checkpoint.

Update: final checkpoint Debug and Release builds completed; both CTest suites passed. The rebuilt video smoke started Playing without the two previous QML warnings. Full 23-second rerun result is recorded in the task conversation.
