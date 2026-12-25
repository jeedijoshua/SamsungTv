# Remaining work before frontend v1.0

1. Complete individual visual inspection and boundary checks for every route at 1920 × 1080 and 1280 × 720. Capture all screens and short transition recordings.
2. Run at least 15 minutes of navigation, wallpaper, profile and environment stress testing; inspect memory growth and rendering artifacts.
3. Measure startup, idle CPU, RSS, frame timing, navigation latency and all three profiles on macOS. Repeat relevant tests on target hardware before making hardware claims.
4. Implement an opt-in weather provider with location consent, attribution, bounded HTTPS responses, cache and error handling. Weather rain is currently manual only.
5. Implement authenticated local phone pairing, expiration, disconnect and revocation before displaying a QR code or enabling browser control.
6. Integrate and verify real app runtimes, HDMI/tuner/storage/audio/network services and physical remote input. DRM services require licensed, compatible runtimes.
7. Audit QML lint warnings, failure states, missing assets, interruption behavior and low-end GPU fallback.

Release design freeze, the `Release: KiranLillyMinnu frontend v1.0` commit and `frontend-v1.0` tag are deferred until the criteria above pass.
