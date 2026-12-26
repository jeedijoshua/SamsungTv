# Weather integration checkpoint

Open-Meteo current rain and showers drive the existing Rain environment when Automatic is selected. Manual environments retain precedence. Settings → Display & picture → Environment schedule → Weather exposes opt-in and coordinates; Left/Right changes each coordinate by 0.1 degrees. Enabled requests share these coordinates with Open-Meteo. Location changes are debounced for one second.

The Qt Network client uses default certificate verification, HTTPS, no redirects, a 15-second timeout and a 16 KiB response limit. Successful results persist for the current location. Refresh is hourly; failed requests retain cached rain for at most two hours, then use the scheduled environment. Cache expiry is checked each minute. Location changes invalidate cached observations and in-flight results. No weather-driven rendering component is added.

Provider documentation: https://open-meteo.com/en/docs . Data attribution: Open-Meteo, CC BY 4.0. The public endpoint is intended for the current noncommercial development use; review provider terms before commercial distribution.

Parser tests cover wet/dry, missing fields, negative precipitation and oversized payloads. Deterministic transport tests now cover timeout, cache reuse and expiry, invalid responses, persistence, rain activation and return to scheduled mode. Production defaults retain the HTTPS transport and certificate verification; tests inject a network manager, clock, settings file and short timeout without exposing a production HTTP endpoint.

Debug and Release CTest passed. Live endpoint verification remains a separate manual check: `curl: (6) Could not resolve host: api.open-meteo.com`. This restriction does not block frontend acceptance tests. See FRONTEND_RELEASE.md for the current release status.
