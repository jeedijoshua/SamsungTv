# Remaining work before frontend v1.0

The frontend visual design is frozen as a release candidate. The new neutral glass material needs no paid dependency or runtime blur. A controlled macOS offscreen sample showed higher Balanced/Premium CPU than an older non-comparable pre-glass observation; recheck and tune on a physical target before claiming an embedded performance goal. The mandatory visible Premium video loop acceptance gate below is still open. The requested visual-freeze commit is pending because this managed checkout cannot write the Git index; the working tree and [patch checkpoint](checkpoints/glass-freeze.patch) are recoverable. Future visual changes should be limited to integration, accessibility, compatibility and bug fixes.

The final icon pass uses original referential vector marks, not downloaded official logo assets. Confirm each trademark owner's distribution terms before publicly bundling official marks. The requested visual reference image was unavailable in this session; compare the saved final screenshots against it when provided. Premium video playback and visible loop boundaries remain a separate manual desktop acceptance gate.

Cinematic Home layout checkpoint: visual comparison to the user's reference image remains pending because that image was not attached in this session. The weather service exposes rain state but no validated temperature, so the header omits temperature. Network status is explicitly labeled demo until a physical network adapter exists. The status header does not present inferred values as measurements.

Twilight polish external assets: obtain the official Plus Jakarta Sans regular/medium/semibold font data and OFL license from the Google Fonts source in a network-enabled session, then replace the bundled Inter font and rerun the representative visual captures. Official entertainment logos require affirmative redistribution permission; until then the UI uses original nameplates, not copied marks.

1. Verify live Open-Meteo HTTPS and actual weather accuracy on a network-enabled host. Deterministic weather tests are complete.
2. Verify Premium video decoding and at least ten 19.917-second loop boundaries in a desktop session with a usable display. Inspect the halfway direction reversal and navigation during playback. This remains the frontend release gate. Headless macOS uses a tested layered fallback; offline FFmpeg decoding is not a substitute for Qt playback.
3. Measure target ARM32 and physical-display performance before making hardware resource or latency claims.
5. Implement authenticated local phone pairing, expiration, disconnect and revocation before displaying a QR code or enabling browser control.
6. Integrate and verify real app runtimes, HDMI/tuner/storage/audio/network services and physical remote input. DRM services require licensed, compatible runtimes.
7. Continue addressing QML context-property and delegate-scope lint warnings if the architecture is later migrated; current QML lint exits 0.

The macOS offscreen acceptance run and visual captures are documented in FRONTEND_RELEASE.md and PERFORMANCE.md. Create the exact v1.0 release commit and local tag only after the Premium video gate passes. Physical services remain independent milestones.
