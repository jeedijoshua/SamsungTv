# LAN remote protocol foundation

The transport class is disabled by default and is not connected to the current settings UI. When explicitly started by a future approved service, it binds only a specified private IPv4 address. Loopback is accepted for tests. It rejects wildcard/public binding, accepts at most four simultaneous connections, allows one HTTP/1.1 request per connection, caps headers at 2 KiB and total request at 4 KiB, enforces a 10-second timeout, and never accepts chunked transfer. POST bodies are JSON, at most 2 KiB. Host must exactly match the bound address and port; Origin, when present, must match the same HTTP origin. No CORS permission, UPnP, router forwarding, file access or shell command exists.

Protocol routes:

| Route | Input | Result |
|---|---|---|
| `POST /pair` | One-time pairing token, bounded device name | Random request ID for explicit TV approval |
| `POST /pair/status` | Request ID | Pending/expired or one-time authenticated session after approval |
| `POST /command` | Bearer session and allowlisted command | Dispatch signal after authorization and rate limit |
| `POST /revoke` | Bearer session | Session removed |

Pairing tokens and request IDs have 256 random bits from Qt's system RNG. A pairing token expires in 60 seconds and is consumed before approval. Sessions expire after 30 minutes, are capped at four, and allow at most 20 commands per second. Tokens remain in memory and are never logged or persisted. The service currently has no QML approval/enablement binding, QR code, or phone webpage. Transport testing was blocked by this host's loopback bind restriction; only the state-machine tests passed. **HTTP sends tokens and commands without encryption.** TLS, phone UI and on-TV enablement are prerequisites before claiming a production-ready phone remote.
