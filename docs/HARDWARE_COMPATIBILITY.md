# Hardware compatibility

## Read-only firmware evidence reviewed during Phase 2

Local `hardware.dts` names `Novatek NT72172` and `novatek,nt72172`. Its four `cpu@0..3` nodes declare `arm,cortex-a7`; this is evidence for a quad Cortex-A7 device-tree configuration, **not** a measured runtime core count. The `uImage` file header identifies Linux 4.1.10, Linux/ARM, with a 6,409,384-byte uncompressed kernel image. Boot arguments contain `maxcpus=4`, `mem=772M@48M`, `mem=424M@2048M`, and `root=/dev/mmcblk0p18`, while a string also says `kants-1.5G`; these do not establish usable application RAM. The tree includes `nvt,hsmmc`, `nvt,synopsys-mac` Ethernet, USB controller nodes, Mali GP/PP interrupt names, audio-related interrupts, tuner descriptions, and `samsung,tztv-hdmi-sw` cable entries for HDMI 1–3. Those entries show vendor interfaces exist in firmware but provide no tested Linux userspace ABI or working driver for KantOS.

The DTS also describes `nvt,auth`, secure OS memory, boot-mode and micom nodes. Bootloader access, signature enforcement, recovery, target graphics/audio/video APIs, remote receiver mapping, Wi-Fi chip, Bluetooth, usable RAM and panel control remain unknown. No register addresses from the DTS are used by the backend. The artifacts were read only and remain outside version control.

The macOS build is a development preview. Samsung UA32M5570, ARM32 Novatek, Mali graphics, IR key codes, HDMI switching, tuner, audio output, Wi-Fi/Ethernet, secure media playback and hardware video decoding have not been tested. There is no firmware image or flashing procedure in this repository.

The keyboard adapter normalizes arrows, select, back, home, volume, mute, media keys and an input shortcut. Samsung IR and LAN phone adapters must translate into these actions after target hardware and authentication testing. The phone pairing interface is unavailable until a local authenticated service is implemented.
