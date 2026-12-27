# LAN remote protocol foundation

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
