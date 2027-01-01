# Historical v0.3.1-alpha — Precompiled firmware

Use [v0.3.2-alpha](../compiled-v0.3.2-alpha/) for regional Japanese aliases.

Choose your exact MCU board and the application:
- **WiredRemote** — fixed controller; prints the button name once per press.
- **InfraredRemote** — IR docking base; prints the correct physical name.
- **TwoRemotes** — wired on first default input, IR on second; prints press/held/release events.
- **AllFunctions** — IR profile with high-level state and RAW demonstration.
- **NEC2Decoder / LexusRemoteDecoder** — original low-level diagnostic tools. For the latter, send `i` for IR or `w` for wired.

Pico/Pico 2/Zero: load the board-specific UF2 in BOOTSEL mode. AVR: prefer uploading the corresponding Arduino example. Open Serial Monitor at 115200 baud. 36 current builds (six examples on six boards) passed; all ten examples compiled in v0.3.0-alpha.

ESP32 family: fresh v0.3.1-alpha builds pending; use updated sketch source and board core. [Prior v0.3.0-alpha](../compiled-v0.3.0-alpha/) · [Prior v0.2.1-alpha](../compiled-v0.2.1-alpha/) and [v0.2.0-alpha](../compiled/) binaries are preserved for historical reference only.

[v0.3.1-alpha build report](https://github.com/anyzunstudios/Arduino-LexusXE10NavigationRemoteLibrary/blob/a5f921f3b8e41d2e27021f4cac642a941e9d6786/extras/BUILD_RESULTS.txt) · [v0.3.1-alpha SHA-256 manifest](https://github.com/anyzunstudios/Arduino-LexusXE10NavigationRemoteLibrary/blob/a5f921f3b8e41d2e27021f4cac642a941e9d6786/extras/FIRMWARE_SHA256SUMS.txt) · [Wiki](https://github.com/anyzunstudios/Arduino-LexusXE10NavigationRemoteLibrary/wiki)
