# Asset attribution and rights

| Files | Source | Rights and use |
| --- | --- | --- |
| `assets/fonts/Inter-Variable.ttf` | [Inter project](https://github.com/rsms/inter), distributed through the [Google Fonts Inter source](https://github.com/google/fonts/tree/main/ofl/inter) | SIL Open Font License 1.1; license copy at `assets/fonts/OFL.txt`. SHA-256: `29160a80ff49ddcab2c97711247e08b1fab27a484a329ce8b813d820dc559031`. |
| `assets/wallpaper/*.svg` | Original KantOS artwork made for this repository | No third-party imagery. Project owner controls future outbound licensing. |
| `assets/system/*.svg` | Original KantOS line icon family made for this repository | No third-party icon pack. Project owner controls future outbound licensing. |
| `assets/icons/*.svg` | Original application nameplates and system line icons made for this repository | Brand names identify the intended apps; these are not official logos. Project owner controls future outbound licensing of the original artwork. |
| `assets/app-icons/*.svg` | Original compact vector artwork drawn for this repository | Referential application colors and simple icon geometry; no official asset files were copied. Brand trademark review is still required before distribution. |
| `assets/hero/*.svg` | Original abstract vector artwork drawn for this repository | Separate locally bundled hero backgrounds; no third-party imagery. |

The icon filenames and UI labels identify intended application integrations. They are not official logos and do not imply endorsement or working service playback. Netflix, YouTube, JioHotstar, Prime Video, and Google Photos remain subject to their owners' trademarks and distribution terms. The [Netflix brand terms](https://brand.netflix.com/en/terms/) and [Google brand guidance](https://about.google/brand-resource-center/guidance/) were reviewed; redistribution rights for official logos were not established, so KantOS bundles original alternatives. The browser nameplate says Web Browser because no Google Chrome runtime is installed. Do not replace these assets with official marks without a rights review.

All assets are local at runtime. No remote artwork service, paid icon pack, or proprietary Apple font is used.

Plus Jakarta Sans is available from the [official Google Fonts source](https://github.com/google/fonts/tree/main/ofl/plusjakartasans) under SIL Open Font License 1.1, but its font and license files could not be fetched in the managed development environment (`raw.githubusercontent.com` DNS resolution failed). The frontend still bundles and uses the existing Inter font. No unlicensed or unrelated font was substituted.

`assets/wallpaper/cottage.jpg` is a frame extracted from the user's supplied `gemini_generated_video_f070e906.mp4`. It is used with the user's authorization for this project. Third-party redistribution rights have not been independently established; preserve that provenance. The original video was not modified.

`assets/wallpaper/cottage-silent.mp4` is a 720p, 24 FPS, H.264 video-only FFmpeg derivative of the same user-supplied cottage source. Its interior frames run backward after the original forward pass to close the loop without blending the cottage or dock. The still image now matches its first frame. No audio track is included. The source is unchanged; the same provenance and redistribution limitations apply.
