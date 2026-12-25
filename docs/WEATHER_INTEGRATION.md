# Weather integration checkpoint

Open-Meteo current rain and showers drive the existing Rain environment when Automatic is selected. Manual environments retain precedence. Settings → Display & picture → Environment schedule → Weather exposes opt-in and coordinates; Left/Right changes each coordinate by 0.1 degrees. Enabled requests share these coordinates with Open-Meteo. Location changes are debounced for one second.

The Qt Network client uses default certificate verification, HTTPS, no redirects, a 15-second timeout and a 16 KiB response limit. Successful results persist for the current location. Refresh is hourly; failed requests retain cached rain for at most two hours, then use the scheduled environment. Cache expiry is checked each minute. Location changes invalidate cached observations and in-flight results. No weather-driven rendering component is added.

Provider documentation: https://open-meteo.com/en/docs . Data attribution: Open-Meteo, CC BY 4.0. The public endpoint is intended for the current noncommercial development use; review provider terms before commercial distribution.

Parser tests cover wet/dry, missing fields, negative precipitation and oversized payloads. Task 1 is still awaiting deterministic network timeout/cache/persistence integration tests and a live HTTPS verification. Tasks 2–7, including the 15-minute run, have not been performed in this sprint. Do not create a release tag from this checkpoint.

Latest Debug and Release rebuilds and CTest passed. Live endpoint verification failed at host DNS resolution: `curl: (6) Could not resolve host: api.open-meteo.com`. This is not evidence that a production HTTPS request succeeded. Resume with Task 1 network/cache/persistence tests and live verification on a network-enabled host, then proceed to Task 2.
