# ADR 0001: Desktop shell and runtime boundaries

Status: Accepted for desktop development.

The shell presents all requested app names in a stable registry. Unsupported apps remain visible with a status indicator and explicit reason, but cannot launch. Built-in routes are the only available launch targets. The registry owns identifiers and metadata; the lifecycle manager owns order, recent use and launch decisions; QML owns layout and focus visuals. Settings use `QSettings` for local preference persistence. This avoids pretending that DRM or external runtimes work and leaves runtime implementations replaceable.

Screen sharing has a service state machine and protocol adapter contract. AirPlay, Miracast, DLNA and Cast adapters report unavailable. A desktop mock uses the same authorization transitions and never opens a listener. Authorization is mandatory. This is an integration seam, not a network receiver.

The shell uses text monograms and original colors instead of third-party artwork. Brand names identify intended apps and do not claim affiliation. A Qt Quick gradient wallpaper and short scale transition avoid image decoding and blur. Secondary views load through `Loader`; desktop runtime measurements do not establish embedded performance.
