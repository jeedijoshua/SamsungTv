# Performance evidence

Phase 3 remote: the listener stays closed until explicit enablement; media state messages are coalesced to a 250 ms minimum interval. One Apple Silicon macOS offscreen Release Eco sample with remote disabled (`--measure --profile=0`) measured first frame 185 ms, resident 95,289,344 bytes, user CPU 0.239925 s and system CPU 0.07275 s over 30.156 s (about 1.04% of one core). Eleven frame intervals had median 15 ms and p95 16 ms; that small sample is not a rendering benchmark. This managed host denies socket binding, so enabled-idle, one-client, multi-client and continuous-command CPU/RSS measurements are unavailable. No Samsung performance claim is made. Measure connected cases in a usable desktop session and on target hardware.

## Phase 2 native backend increment · Apple Silicon macOS offscreen

Release Eco Home, 1280 × 720, sequential 30-second samples using `--measure --profile=0`. Before backend changes: first frame 230 ms, resident 90,128,384 bytes, 0.370460 process CPU seconds over 30.649 seconds (1.21% of one core). The final build including the dormant local media service: first frame 163 ms, resident 94,797,824 bytes, 0.361268 process CPU seconds over 30.425 seconds (1.19%). The observed incremental resident difference was **4,669,440 bytes (4.45 MiB)** and CPU difference about **−0.02 percentage points**. Single runs do not establish a stable performance delta. The samples used development mocks for controls but initialized native read-only services and CoreAudio detection; no media decode or LAN listener was active. This is macOS host evidence, not a Samsung measurement or proof of the 15–25 MiB target.

A post-backend 900.023-second Qt offscreen navigation run completed **8,999 actions**, with Eco → Balanced → Premium fallback switches at five-minute intervals and exit 0. A shell `caffeinate` session kept the Mac awake. No crash or focus failure was reported. Current resident memory was 122,028,032 bytes at minute 1, 115,146,752 at minute 5, 142,901,248 at minute 10, 142,966,784 at minute 11, and 116,080,640 at minute 15. Peak RSS was **143,310,848 bytes** (136.7 MiB). Memory did not grow monotonically; scene content was released during navigation. Cumulative process CPU was 386 seconds user plus 25 seconds system, approximately **45.7% of one core** across the active navigation workload, not idle usage. The last minute had 3,779 frame-swap intervals, median 15 ms and p95 21 ms. Some early parts of the run overlapped builds and screen capture, so this is stability evidence rather than an isolated benchmark. The local media service was added after this run; it is dormant during the measured Home trace. Premium used the layered offscreen fallback with no video decoder; no Samsung performance is inferred.

## Final Liquid Glass samples · macOS Qt offscreen · 27 December 2026

Release Home, 1280 × 720, sequential 30-second samples. No build or capture ran during these samples. First-frame time excludes the normal splash. CPU is process user plus system time divided by elapsed time, normalized to one core. Premium selected the layered fallback because Qt offscreen cannot decode the macOS video wallpaper; these numbers contain no video decode cost.

| Profile | First frame | Resident bytes | Process CPU / elapsed | One-core CPU | Frame intervals |
|---|---:|---:|---:|---:|---|
| Eco | 184 ms | 92,553,216 | 0.355 s / 29.948 s | 1.19% | 21 sparse intervals; median 15 ms, p95 201 ms |
| Balanced, simplified material | 153 ms | 93,880,320 | 15.077 s / 29.773 s | 50.64% | 1,852 intervals; median 15 ms, p95 18 ms |
| Premium fallback | 151 ms | 94,273,536 | 16.193 s / 29.925 s | 54.12% | 1,862 intervals; median 15 ms, p95 18 ms |

An earlier Balanced sample with gradients on all cards was 54.42% of one core and 94,240,768 resident bytes over 29.929 seconds. Simplifying Balanced material was followed by a 50.64% sample, but single runs do not establish a causal savings. The prior pre-glass Balanced observation of 35.25% was measured under different conditions, so it cannot be used as a strict baseline; increased offscreen CPU remains a performance watch item. Eco stops continuous decorative rendering. The sparse Eco p95 is an inter-frame gap, not a dropped-frame measurement. Frame-swap intervals do not measure GPU render time or actual navigation input-to-photon latency. No physical TV result is inferred.

A 900.025-second Qt offscreen navigation run completed 9,000 actions at 10 actions/s with Eco → Balanced → Premium fallback switching at five-minute intervals. The initial attempt was interrupted by host suspension and reached only 7,105 actions; this completed retry used `caffeinate` to keep the Mac awake. No crash, freeze, or focus failure was reported. Resident memory was 121,176,064 bytes at minute 1, 125,239,296 at minute 5, 152,223,744 at minute 6 after Balanced loaded, 153,174,016 at minute 10, and 153,223,168 at minute 15. Peak RSS was 153,223,168 bytes (about 146.1 MiB). The final nine minutes changed by about 1.0 MB, with the last five minutes nearly flat; this trace does not show unbounded growth. Total process CPU time was 350 s user + 22 s system, about 41.3% of one core averaged across the navigation workload. The final minute had 3,805 frame-swap intervals, median 15 ms and p95 21 ms. A brief final-build check for the reduced-motion color binding followed the run's start; that binding changes transition duration, not material layers. The sustained run used the same glass geometry and profile rules as the final build. These remain macOS offscreen figures with no video decoder or Samsung hardware.

## Clock and adaptive shading refinement: macOS offscreen

Release, 1280 × 720, 30-second Home samples on 26 December 2026, with the minute-aligned clock and feathered right-edge shade. Samples ran sequentially; screenshot capture and some builds overlapped the first two, so these are development observations rather than isolated benchmarks. CPU is process user plus system time divided by elapsed time on one core. Premium used the layered fallback because the managed offscreen host cannot construct macOS video playback.

| Profile | Resident bytes | CPU time / elapsed | Average core CPU | Frame swap intervals |
|---|---:|---:|---:|---|
| Eco | 89,030,656 | 0.243 s / 30.375 s | 0.80% | 12 samples; median 15 ms, p95 16 ms; no continuous decorative frames |
| Balanced | 89,014,272 | 11.549 s / 29.943 s | 38.57% | 1,863 samples; median 15 ms, p95 18 ms |
| Premium fallback | 88,997,888 | 11.714 s / 29.944 s | 39.12% | 1,861 samples; median 15 ms, p95 18 ms |

These measurements do not include video decoding, a normal desktop compositor, or the Samsung target. The prior 15-minute stability result below remains the sustained evidence; it was not repeated for this focused refinement.

After restricting the feathered shade to the rightmost 35% of the scene, a separate Balanced offscreen 30-second run reported 90,079,232 resident bytes, 10.798 seconds process CPU over 30.628 seconds elapsed (35.25% of one core), and 1,908 frame intervals (median 16 ms, p95 18 ms). The earlier Balanced sample above overlapped capture work, so the difference is not a controlled causal benchmark. The bounded geometry renders fewer pixels while preserving the same horizontal alpha ramp.

## Completion sprint: macOS offscreen measurements

Release, 1280 × 720, Qt offscreen rendering, 30-second Home samples. First frame is measured after explicitly navigating Home; the normal 15-second splash delay is excluded. CPU percentages are process CPU time / elapsed time, normalized to one CPU core. Builds, captures and the separate stability process ran concurrently, so these are development observations rather than isolated benchmarks.

| Profile | First frame | Resident bytes | CPU time / elapsed | Average core CPU | Frame intervals |
|---|---:|---:|---:|---:|---|
| Eco | 137 ms | 86,917,120 | 0.229754 s / 30.558 s | 0.75% | 12 frames; median 14 ms, p95 17 ms during startup; no continuous decorative rendering |
| Balanced | 137 ms | 88,211,456 | 5.890405 s / 29.960 s | 19.66% | 1,866 intervals; median 16 ms, p95 18 ms |
| Premium fallback | 140 ms | 88,113,152 | 5.624547 s / 29.947 s | 18.78% | 1,865 intervals; median 15 ms, p95 18 ms |

Premium used the layered fallback: macOS AVFoundation aborts while creating its display link under the offscreen platform. The frontend now avoids constructing that backend in a headless macOS session. Actual video-decoding resource measurements require a desktop session. No target-device or GPU performance is inferred from these values.

The navigation smoke dispatched 560 directional actions in 12,525 microseconds in one sample (about 22 microseconds/action). This measures synchronous handler execution, not input-to-photon latency. `ps` was denied by the environment; resident memory was obtained with `mach_task_self()` and CPU/max-RSS with `getrusage()`.

The sustained Qt offscreen run completed 900.052 seconds and 9,000 normalized actions at 10 actions/s. Profiles switched Eco → Balanced → Premium fallback every 300 seconds. It exercised Home, clock, Control Centre, inputs, app launch/return and repeated navigation. No crash or freeze was observed. Current resident memory was 127,090,688 bytes at minute 1, 137,347,072 at minute 5, 138,248,192 at minute 10 and 138,952,704 at minute 15; peak RSS was 148,684,800 bytes. After the Balanced switch, current memory stayed between roughly 135 and 139 MB for the remainder, so the trace does not show continuing growth. Cumulative CPU time at 15 minutes was 376 s user and 20 s system, about 44% of one core averaged over the navigation workload. Minute 15 frame intervals: 3,820 samples, median 15 ms, p95 19 ms. These are macOS offscreen development measurements and include input churn, not launcher idle or television results.

Target: Samsung UA32M5570, ARM32 Novatek and older Mali graphics. The desired one-fifth Tizen base-system resource footprint is an engineering goal and has not been measured. No television CPU, RAM, GPU, startup or frame timing data exists.

The 25 December macOS Release offscreen route smoke visited 17 screens in 1.74 seconds elapsed, with 0.47 seconds user CPU and 0.06 seconds system CPU reported by `/usr/bin/time -l`. Frame swap intervals: 108 samples, median 15 ms, p95 18 ms, maximum 20 ms. The command exited 1 only because this managed environment blocked `sysctl kern.clockrate` in `/usr/bin/time`; the application reported all routes visited. These figures are development-host smoke data, not sustained idle measurements. Per-profile CPU/RAM comparisons, navigation latency, startup and 15-minute memory growth have not been measured.

Eco disables video and continuous atmosphere animation. Balanced runs the bounded atmosphere layer. Premium requests local silent video when Qt Multimedia is present; a failed or absent decoder falls back to the layered environment. This fallback has not been tested on the target television.
