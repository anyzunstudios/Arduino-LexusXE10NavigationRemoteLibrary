# v0.3.2-alpha — Precompiled firmware

Choose your exact MCU board and the application:
- **JapaneseAliases** — Japanese-labelled button example, wired profile by default. Compile the sketch with RemoteTypeIR for a Japanese IR handset.
- **WiredRemote** / **InfraredRemote** — physical profile, canonical button output once per press.
- **TwoRemotes** — wired first input and IR second; independent press/held/release events.
- **AllFunctions** — IR profile with high-level state, Japanese aliases and RAW demonstration.
- **NEC2Decoder / LexusRemoteDecoder** — original low-level diagnostic tools. For the latter, send `i` for IR or `w` for wired.

Pico/Pico 2/Zero: load the board-specific UF2 in BOOTSEL mode. AVR: prefer uploading the corresponding Arduino example. Open Serial Monitor at 115200 baud. Other examples remain available as source. Fresh ESP32/C3/S3 builds are pending; compile the current source for your board.

[Build report](../BUILD_RESULTS.txt) · [SHA-256 manifest](../FIRMWARE_SHA256SUMS.txt) · [Wiki](https://github.com/anyzunstudios/Arduino-LexusXE10NavigationRemoteLibrary/wiki)
