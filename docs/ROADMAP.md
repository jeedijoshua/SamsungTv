# Roadmap

## Phase 1 · desktop frontend

Native Qt window, 14 navigable screens, keyboard remote abstraction, focus restoration, simulated service contracts, unit tests, and documentation. No physical TV integration.

## Phase 2 · desktop shell architecture

Application registry and guarded launch lifecycle, original app grid, recent use, ordering, Control Centre, sharing state machine and desktop mock, and reduced motion preference. Real network receivers and streaming app runtimes are still absent.

## Later phases · separate approval and evidence required

1. Verify actual hardware and legal access paths; measure memory, frame pacing and graphics support on a non-production development device.
2. Build an ARMv7 toolchain and Qt 5.15 or suitable Qt runtime; test software rendering and display output.
3. Replace mocks one service at a time with asynchronous, least-privilege Linux adapters and contract tests.
4. Add sandboxed application lifecycle, permission enforcement, media indexing, and signed update infrastructure.
5. Evaluate deployment and recovery only after a separate hardware safety review.

The 60 FPS and under-100 MiB goals are unmeasured targets, not claims.

## Phase 1.2 · premium shell

Implemented the local visual design system, original wallpaper and icon family, OFL Inter typography, focus and route motion, floating modal Control Centre, sharing and settings redesign, graphics quality modes, and visual capture workflow. ARM memory and frame pacing remain unmeasured; the desktop measurements are recorded in [testing](TESTING.md). Next design work should reduce Mac memory and validate the low-quality path on target-class hardware before treating it as production-ready.
