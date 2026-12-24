# Architecture

`frontend/` contains the QML window and reusable focus tile/row components. A single screen model maps all 14 views to cards or rows; screens are evaluated only when visible. `core/Navigation` owns route history and per-screen focus indices. `platform/RemoteInput` maps desktop keys to abstract remote actions. `platform/Backend` is the narrow QObject adapter exposed to QML. `services/ServiceInterfaces.h` defines ten pure C++ service contracts. `MockServices` supplies the Phase 1 demo implementation. `applications/` and `assets/` are reserved for later trusted applications and bounded artwork; neither is required by the lightweight preview. `cmake/` is reserved for future toolchain files.

The dependency direction is QML → Backend/Navigation → service interfaces → selected platform implementations. A Linux port can inject adapters implementing the same interfaces. It must add process isolation and permissions before launching third-party apps. The current application list is a static mock; selecting it opens built-in screens only.

The event filter turns arrow, selection, back, Home, mute and volume keys into actions. QML handles actions in one place. Navigation clamps indices and remembers focus by route. Unknown routes and mock input names are rejected. The UI never runs commands or spawns processes.

Qt resource files bundle QML without external asset paths. Rectangles, gradients and text avoid image textures and blur. The app creates one window and no background worker. The current demo services perform only small synchronous in-memory operations; future I/O adapters must use asynchronous calls and return results to the UI thread.
