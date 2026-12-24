# Application compatibility

The registry orders the primary apps exactly as requested, followed by secondary apps. The colored monograms are original placeholders. Names identify intended destinations; there are no official app binaries or proprietary icons in this repository.

| Application | Runtime class | Current launch status | Blocking requirement |
| --- | --- | --- | --- |
| Netflix | Web | Unsupported | Certified browser, DRM and playback validation |
| YouTube | Web | Unsupported | Compatible web runtime and playback validation |
| JioHotstar | Web | Unsupported | DRM, browser and playback validation |
| Prime Video | Web | Unsupported | DRM, browser and playback validation |
| Google Chrome / Web Browser | Web | Unsupported | Sandboxed browser runtime |
| Google Photos | Web | Unsupported | Compatible runtime and account integration |
| Screen Sharing | System | Demo UI | Real receiver and sender test |
| Live TV | Native | Unsupported | Tuner and driver |
| HDMI Inputs | System | Demo UI | Hardware input adapter |
| Media Player | System | Demo UI | Media filesystem and decoder |
| File Manager | Native | Unsupported | Sandboxed file access |
| Settings | System | Available | Hardware settings still simulated |

No external process strategy is enabled. A future runtime must validate IDs against the registry and enforce an explicit permission manifest before launch. The lifecycle manager records only launched built-in routes as recent. Unsupported tiles return a clear reason and do not alter recent history.
