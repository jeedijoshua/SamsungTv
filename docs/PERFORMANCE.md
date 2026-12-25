# Performance evidence

Target: Samsung UA32M5570, ARM32 Novatek and older Mali graphics. The desired one-fifth Tizen base-system resource footprint is an engineering goal and has not been measured. No television CPU, RAM, GPU, startup or frame timing data exists.

The 25 December macOS Release offscreen route smoke visited 17 screens in 1.74 seconds elapsed, with 0.47 seconds user CPU and 0.06 seconds system CPU reported by `/usr/bin/time -l`. Frame swap intervals: 108 samples, median 15 ms, p95 18 ms, maximum 20 ms. The command exited 1 only because this managed environment blocked `sysctl kern.clockrate` in `/usr/bin/time`; the application reported all routes visited. These figures are development-host smoke data, not sustained idle measurements. Per-profile CPU/RAM comparisons, navigation latency, startup and 15-minute memory growth have not been measured.

Eco disables video and continuous atmosphere animation. Balanced runs the bounded atmosphere layer. Premium requests local silent video when Qt Multimedia is present; a failed or absent decoder falls back to the layered environment. This fallback has not been tested on the target television.
