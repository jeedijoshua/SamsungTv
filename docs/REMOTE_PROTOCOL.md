# LAN remote protocol foundation

## Touch remote and remembered devices · 2026-12-28

The application now uses stable HTTP port 46241. Enablement remains explicit after launch with `--dev --trusted-lan-remote`. Pairing issues a separate random device credential in a host-only HttpOnly, SameSite=Strict cookie. Only its SHA-256 digest is stored in `phone-devices.json` in the application configuration directory, using QSaveFile atomic replacement and owner-only permissions. Up to eight devices are remembered for 90 days; four 30-minute sessions are allowed. `/device/reauth` renews a session from the cookie; `/revoke` disconnects a session; `/device/forget` revokes authorization; `/device/rename` changes the displayed name. Server disablement clears sessions but retains remembered devices. These provisions supersede the earlier in-memory-only description below.

The phone uses a gesture surface, circular primary controls, volume rocker and secondary drawer. All assets, including gesture logic, are bundled. Reconnection uses one pending attempt, bounded exponential backoff with jitter and heartbeat checks; navigation commands are never queued for replay. A new QR scan is needed once when migrating from the old ephemeral port/session implementation. Cleared cookies, private browsing, an IP change, expiry or revocation can require pairing again. The service must be explicitly enabled after a KantOS restart. No stable hostname discovery or full PWA claim is made.

The transport is disabled by default. The Phase 3 preview requires `--dev --trusted-lan-remote` and explicit on-TV enablement in Remote & Devices. It binds one private IPv4 interface; loopback is accepted for tests. It rejects wildcard/public binding, accepts at most 12 simultaneous HTTP connections (two per peer), four authenticated WebSockets and two pending WebSocket authentications, caps headers at 2 KiB and total HTTP requests at 4 KiB, enforces bounded timeouts, and rejects chunked transfer. POST bodies are JSON, at most 2 KiB. Host must match the bound interface and port. GET navigation may omit Origin; POST and WebSocket handshakes require the matching Origin. No CORS permission, UPnP, router forwarding, file access or shell command exists.

The HTTP/1.1 parser waits for CRLF-CRLF and the complete declared body across TCP reads. It accepts valid unknown browser fields, repeated unused list fields and colons in values. It rejects malformed line endings, obsolete folding, invalid field names, duplicate control fields, ambiguous Content-Length, Transfer-Encoding, pipelining and request bodies on GET. The server sends one response and closes. Local GET assets are `/`, `/remote.css`, `/remote.js`, `/favicon.svg`, and `/config`; `/favicon.ico` returns 204. The QR URL fragment is not sent in the GET request; browser JavaScript submits it through `/pair`.

Protocol routes:

| Route | Input | Result |
|---|---|---|
| `POST /pair` | One-time pairing token, bounded device name | Random request ID for explicit TV approval |
| `POST /pair/status` | Request ID | Pending/expired or one-time authenticated session after approval |
| `POST /command` | Bearer session and allowlisted command | Dispatch signal after authorization and rate limit |
| `POST /revoke` | Bearer session | Session removed |

Pairing tokens and request IDs have 256 random bits from Qt's system RNG. A pairing token expires in 60 seconds and is consumed before approval; an approved request has a separate 30-second pickup window. Sessions expire after 30 minutes, are capped at four, and allow at most 20 commands per second. Tokens remain in memory and are never logged or persisted. The application serves a locally bundled browser page, an ephemeral WebSocket endpoint, an on-TV QR and approval/revocation interface. WebSocket commands use the same authority and input dispatcher as HTTP. State changes are coalesced to at most four per second. **HTTP/WS expose credentials to LAN observers.** This is a trusted-LAN development preview, not a production-secure remote. Trusted TLS/WSS, real-phone QR scanning and transport tests remain release gates. Phone text entry has no approved TV text context yet and is unavailable. Physical Samsung controls remain unavailable.


## Five-device and home-screen follow-up

Remembered capacity is five; disconnect retains authorization. Reconnect no longer lets an older disconnect callback clear a newer session. Opening a QR link first attempts remembered authentication, and the address is replaced with `/`. The exact cause of the reported iPhone credential loss is not confirmed by managed-host testing. Kant Remote includes a local manifest and 180/192/512 icons. Safari standalone storage may require separate one-time enrollment; this consumes a slot unless the old installation is revoked. HTTP remains an explicitly enabled unencrypted LAN preview. Real-device reconnect and home-screen acceptance remain required.
