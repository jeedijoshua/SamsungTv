# Native service status

| Service | Implemented now | Constraint |
|---|---|---|
| Service registry | One owner, explicit development mocks and production unavailable adapters | No target adapter selected |
| Capability model | Typed availability and reason for host and unverified device services | Target status changes require physical verification |
| System information | OS, architecture/model/cores, RAM, process resident memory, root storage, uptime, versions | macOS and generic Linux host facts; not TV specifications |
| Network | Active interface and address snapshots; IPv4/IPv6; Qt 6 change notification when available; user-requested asynchronous HTTPS reachability check | Link state does not prove Internet access; Wi-Fi controls unsupported |
| Storage | Root capacity and mounted volumes; read-only incremental home browser | USB/media roots, global sorting, removable events pending |
| Audio | CoreAudio default-output query and capability-gated volume/mute | Managed host exposed no usable output; Linux ALSA/vendor adapter pending |
| Input | Existing keyboard path with normalized allowlist, repeat and duplicate suppression | No Samsung IR, evdev or Bluetooth adapter yet |
| Pairing authority | Random single-use 60 s token, on-TV approval state, 30 min sessions, revocation, 20 commands/s | Not wired to QML or enabled |
| LAN transport | Private-address binding, strict Host/Origin, bounded JSON requests, authenticated command route | Loopback bind blocked in managed sandbox; plaintext HTTP; disabled by default |
| Local media | On-demand Qt Multimedia audio/video player and local image viewing, restricted to readable user-home files; decoder unloaded until file selection | Interactive decoder, codec and fullscreen output tests pending; no target acceleration claim |
| Display, HDMI, tuner, power | Explicit unavailable states or labeled development mocks | Hardware interfaces unverified |
| Weather | Existing asynchronous HTTPS and cache | Live requests need network-enabled host verification |

`HostSystemInfo` uses native macOS sysctl/Mach and Linux procfs/sysinfo, with `QStorageInfo` for capacity. No subprocess is spawned. Linux process memory uses `/proc/self/statm`; values return unavailable when the host denies access.
