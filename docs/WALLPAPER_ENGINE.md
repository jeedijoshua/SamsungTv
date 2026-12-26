# Wallpaper rendering implementation

WallpaperSurface composes a static 1280x720 JPEG, optional VideoWallpaper Loader, bounded AtmosphereLayer, environmental grading and readability overlay. Premium uses the installed Qt6 Multimedia plugin; builds without it use the static image. The video component is loaded only while enabled, visible, not reduced-motion, and not failed. Loader destruction releases its sole player. Minimized/hidden windows suspend the loader and layered effects. There is no audio output and the derivative MP4 contains only a video track.

A bounded 350ms opacity taper at each end blends the video into the static foundation to conceal decoder restart. This is not a mathematically seamless source loop. Its visual quality still needs desktop acceptance. The player has no audio output. Decode errors latch a layered fallback for that session. Balanced uses only a subtle lighting pulse and at most 24 rain streaks; Eco is static. No source pixels are geometrically distorted and no water/cloud layer extraction is claimed.

The source video is user-supplied. AVFoundation exported a local silent derivative without changing the source; no dependency was installed. Qt5 builds intentionally do not load the Qt6-specific media component. Actual ARM decoder availability remains unknown. See FRONTEND_COMPLETION_CHECKLIST.md for remaining verification.
