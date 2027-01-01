# Historical v0.3.0-alpha — Precompiled firmware

Use [v0.3.1-alpha](../compiled-v0.3.1-alpha/) for the confirmed 14-button IR profile.

Choose your exact MCU board and the application:
- **WiredRemote** — fixed controller; prints the button name once per press.
- **InfraredRemote** — IR docking base; prints the correct physical name.
- **TwoRemotes** — wired on first default input, IR on second; prints press/held/release events.
- **AllFunctions** — IR profile with high-level state and RAW demonstration.
- **NEC2Decoder / LexusRemoteDecoder** — original low-level diagnostic tools. For the latter, send `i` for IR or `w` for wired.

Pico/Pico 2/Zero: load the board-specific UF2 in BOOTSEL mode. AVR: prefer uploading the corresponding Arduino example. Open Serial Monitor at 115200 baud. Other examples are available as source and all ten examples compiled on all six listed boards.

ESP32 family: fresh v0.3.0-alpha builds pending; use updated sketch source and board core. [Prior v0.2.1-alpha](../compiled-v0.2.1-alpha/) and [v0.2.0-alpha](../compiled/) binaries are preserved for historical reference only.

[Build report](https://github.com/anyzunstudios/Arduino-LexusXE10NavigationRemoteLibrary/blob/aa51f0a62c667887575a23433316c4478790ebb9/extras/BUILD_RESULTS.txt) · [SHA-256 manifest](https://github.com/anyzunstudios/Arduino-LexusXE10NavigationRemoteLibrary/blob/aa51f0a62c667887575a23433316c4478790ebb9/extras/FIRMWARE_SHA256SUMS.txt) · [Wiki](https://github.com/anyzunstudios/Arduino-LexusXE10NavigationRemoteLibrary/wiki)
