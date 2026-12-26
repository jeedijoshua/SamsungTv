# Performance evidence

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
