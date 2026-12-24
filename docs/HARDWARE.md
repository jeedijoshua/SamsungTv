# Hardware inventory and confidence

## Information supplied for the target

The intended television is Samsung UA32M5570, KantS platform, with Novatek NT72172 SoC. The supplied firmware CPU configuration is quad-core ARM Cortex-A7 around 1 GHz, ARMv7/ARM32, 1.5 GiB configured RAM, 1196 MiB Linux allocation, 1920 × 1080 target, and Samsung Linux 4.1.10 kernel. These values are project inputs and **have not been independently verified by this repository**.

## Assumptions and unknowns

The GPU may be a Mali-400 MP4 class device; exact model and driver availability are unverified. Hardware acceleration, custom boot, proprietary Samsung APIs, input devices, audio/video pipelines, secure boot state, and usable graphics stack are unknown. No TV probe, extraction, flashing, or installation occurred.

The current host is an Apple Silicon MacBook Air M4 with 16 GB RAM and 256 GB SSD, per project input. Desktop build results cannot establish ARM compatibility, memory use, or frame rate. Before embedded work, collect lawful hardware documentation and test each service on a separate development target. Keep TV firmware untouched until a separately reviewed hardware plan exists.

The desktop build currently uses Qt 6.12.1. No custom boot, Mali acceleration, hardware video decoding, or proprietary Samsung driver is assumed. Full HD is a layout target; a desktop window or capture does not verify the TV display pipeline.
