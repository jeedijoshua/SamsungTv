# ADR 0002: Tokenized television shell and modal Control Centre

Status: accepted for the macOS Phase 1.2 frontend.

The prior full-page Control Centre and repeated card styling made the shell appear like a dashboard and changed navigation history for transient controls. The new shell uses QML singleton design tokens and reusable visual components. A small `OverlayController` tracks modal visibility and focus separately from `Navigation`; QML continues to route actions centrally in `Main.qml`. This keeps service access and application lifecycle at their existing boundaries.

The overlay preserves the current route, intercepts remote input while open, and restores the route's remembered focus on close. A modal authorization/power dialog has higher priority than the overlay. Screen transitions and tile launch motion use geometry and opacity; no live blur or GPU-specific shader is required. Wallpaper and artwork are local SVG assets. Low graphics quality uses a flat wallpaper and shorter motion.

Trade-offs: `Main.qml` still owns a moderate amount of route-to-row presentation mapping, and `qmllint` reports unqualified context-property warnings. This phase preserves those working interfaces. The launch veil is a visual cue over built-in routes, not an application runtime. Platform-specific frame pacing and memory behavior remain unverified.
