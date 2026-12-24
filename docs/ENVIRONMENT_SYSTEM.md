# Environmental foundation (in progress)

EnvironmentalStateManager chooses Morning, Day, Evening or Night from the local clock with a one-minute update cadence. The current fixed boundaries are 05:30, 08:00, 17:30 and 19:30. Appearance settings allow persisted Automatic or manual Morning/Day/Evening/Night/Rain selection. Values are bounded. Boundary and midnight tests cover the schedule.

The local cottage JPEG was extracted at three seconds from the user-supplied video using Apple's installed AVFoundation framework. The original video is unchanged. The image is bundled in Qt resources at 1280 × 720. Atmospheric overlays are color grading of the original twilight scene, not independently generated daytime imagery. Rain currently provides only muted grading, without rainfall animation or real weather data.

This checkpoint is incomplete: configurable schedules, video decoding, animation layers, weather provider integration, performance-based mode selection, full profile controls, and comprehensive final measurements remain outstanding. No hardware decoding or target-device compatibility is claimed.
