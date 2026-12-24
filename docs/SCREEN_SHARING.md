# Screen sharing investigation and status

**Implemented:** `ScreenSharingService` state machine, protocol adapter contract, desktop mock, receiver name validation, discoverability toggle, required authorization, rejection, connection, disconnect and error recovery. The UI clearly labels the demo. There is no network discovery or media transport; no actual sender can connect. Receiver name is held in memory. The demo's incoming device button is a local test action.

The Phase 1.2 screen shows receiver identity, protocol availability, discoverability, authorization, pairing, privacy, connected device state, and a modal incoming-request prompt. The prompt starts with Cancel focused and can be dismissed with Back. The Control Centre links to this screen without activating a network listener. See [the visual capture](screenshots/screen-sharing.jpg) and [authorization capture](screenshots/authorization-dialog.jpg).

**AirPlay:** [UxPlay](https://github.com/FDH2/UxPlay/blob/master/README.txt) is a GPLv3 AirPlay mirroring/audio receiver candidate. It uses GStreamer and commonly libplist/OpenSSL; its README discusses mDNS, GStreamer plugins and both software and hardware decoding. Raspberry Pi ARM experience does not validate the Novatek ARM32 target. A usable decoder, display sink, audio pipeline, CPU budget and license review are still needed. AirPlay protected content and DRM are outside scope.

**Miracast:** [MiracleCast](https://github.com/albfan/miraclecast/blob/master/README.md) is a Linux Wi-Fi Display candidate; its [license](https://github.com/albfan/miraclecast/blob/master/COPYING) is LGPL 2.1 or later. Its Wi-Fi Direct requirements need driver and chipset verification. No matching adapter is available on the desktop mock.

**DLNA:** [ReadyMedia](https://sourceforge.net/projects/minidlna/) is an open-source DLNA server candidate, primarily for serving media, not a complete screen mirroring receiver. It is not integrated. Protocol direction and licensing of a chosen receiver must be reviewed.

**Google Cast:** Google's [receiver registration documentation](https://developers.google.com/cast/docs/registration) requires receiver registration and device setup for the official ecosystem. Compatibility, certification, terms and cost must be evaluated before promising support. No Cast receiver is integrated.

Before claiming a protocol works, test actual Mac/iPhone/iPad and other sender-to-receiver sessions, authorization rejection, reconnect, disconnect, software decode on ARM32, latency, CPU, RAM, network isolation and DRM boundaries. No dependency or paid service was installed for this investigation.
