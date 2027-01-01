# Arduino Lexus XE10 Navigation Remote Library

**v0.2.1-alpha · Arduino · AVR / ESP32 / Raspberry Pi Pico (RP2040 & RP2350)**

A passive, portable decoder for NEC and NEC2 digital remote-control signals, including the OEM wired navigation controller for the Lexus IS200 / IS300 and Toyota Altezza (XE10 family, approximately 1998–2005). Developed by **AE&D — Anyzun Electronics & Development**.

> **Protocol correction:** the previous release interpreted the wired controller as a 2400-baud UART. Direct waveform captures on the tested XE10 controller establish that its signal is extended **NEC2**, not UART. The historical implementation, including its original README and examples, is preserved without modification in [OLD-Version](https://github.com/anyzunstudios/Arduino-LexusXE10NavigationRemoteLibrary/tree/OLD-Version).

## Compatibility at a glance

| Controller / platform | Status |
|---|---|
| OEM wired Lexus XE10 navigation controller (R15) | **Verified on Pico 2** — 18 buttons, extended NEC2 |
| OEM wireless IR remote and docking base (D45) | **Bench-tested** — NEC2 confirmed; IR-specific mappings identified; complete electrical verification pending |
| AVR / ESP32 / RP2040 / RP2350 | v0.2.1-alpha rebuilt on six AVR/RPico targets; ESP32 rebuild pending; physical AVR/ESP32 testing pending |

[Quick start](#installation-and-first-test) · [Wired pinout (R15)](#r15-connector--wired-navigation-controller) · [IR docking base (D45)](#d45-connector--infrared-docking-base-toyota-86825-53010) · [API](#api-example) · [Button map](#button-map-verified-wired-controller)

## Features

- Generic standard/extended NEC and NEC2 decoding, including classic short repeats and NEC2 full-frame repeats.
- 18 verified button codes for the wired Lexus navigation controller, including all eight joystick directions, plus a selectable IR profile.
- Non-blocking, interrupt-driven capture; no external libraries or IRremote required.
- Two examples: `NEC2Decoder` (generic), `LexusRemoteDecoder` (named Lexus buttons).
- One input per sketch, selectable GPIO and polarity; raw frame, address, command, inverse byte, timing and validity exposed.
- Receive-only: no vehicle-bus transmission or automatic USB HID actions.

## Protocol: verified wired controller

The tested controller produces a unidirectional, idle-high, active-low digital signal (5.02 V at idle relative to common ground). Observed timing:

| Field | Measured / decoded |
|---|---|
| Header | ~8.923 ms LOW + ~4.463 ms HIGH |
| Bit mark | ~558 µs LOW |
| Logical 0 space | ~558 µs HIGH |
| Logical 1 space | ~1.674 ms HIGH |
| Frame | 32 bits, LSB first per byte |
| Extended address | `0x4480` (wire bytes `80 44`) |
| Integrity | command XOR inverse = `0xFF` |
| Held button | full frame repeated every ~107.646 ms (9.29 frames/s) |

Example: MENU transmits `80 44 CE 31` in wire order, represented as `0x31CE4480` by the decoder. A first full frame alone is indistinguishable from NEC; successive identical full frames establish NEC2 behaviour. Button changes produce a new command even when they occur without releasing the joystick. No distinct release frame was observed; release/long-press policy belongs to the consuming application.

### Wireless infrared remote and docking base (bench-tested)

The Lexus IS200/IS300/Toyota Altezza infrared navigation remote has now been tested with this library. It uses extended NEC2 at the same address (`0x4480`) as the wired version; most button commands match, with the differences below. Bench observations on the IR version establish the following:

- The docking base is powered by **12 V**, just like the fixed (wired) navigation controller.
- The base outputs a digital NEC2 signal; approximately **5 V at idle** is a preliminary observation. The actual high/low levels during transmission remain to be verified with an oscilloscope.
- Command reception through the base works only when the remote is seated in its docking cradle. The remote's backlighting also operates only while it is docked.
- When the remote is removed from its cradle, a separate IR receiver located at the upper-right corner of the original navigation screen (as viewed when facing the screen) receives its commands.
- The remote has two IR emitters: one pointing forwards towards the screen, and another pointing downwards towards the docking base.

**IR button differences (2027-01-01 bench test):**

| Command | Wired controller | IR controller |
|---|---|---|
| `0xCF` | MAP | POS |
| `0xD0` | PLUS | MINUS |
| `0xD1` | MINUS | PLUS |
| `0xCD` | Unknown | DISP |
| `0xD2` | DISPLAY | Unknown / not confirmed |

DISP sends `80 44 CD 32` (raw `0x32CD4480`): nine valid captured frames, including eight NEC2 full-frame repeats at 107.464–107.487 ms intervals. Other wired labels are shared provisionally in the IR profile. Select the correct profile manually because both units share the same NEC address. Full electrical verification and a complete per-button IR comparison remain pending.

#### D45 connector — infrared docking base (Toyota 86825-53010)

![IR docking base connector, rear wire-entry view](docs/IR_D45_Docking_Base_Connector.jpg)

The photograph shows the Toyota Altezza IR receiver/docking base (Toyota **86825-53010**, reference **CY-HS4851A**) with an aftermarket replacement pigtail. The five-position connector matches the D45/W connector documented for the early Altezza navigation system. The pin assignments below are taken from the wiring/service reference; the replacement pigtail colours are specific to the pictured harness and may differ on other assemblies.

| Pin | Replacement wire colour (pictured) | OEM wire colour | Function |
|---:|---|---|---|
| 1 | Black | Brown | GND — common ground / supply negative |
| 2 | Not populated | Not specified (signal return/shield) | TX− / signal ground — unused on the pictured short bench harness |
| 3 | White | Orange | TX+ — NEC2 data output (approximately 5 V at idle, preliminary) |
| 4 | Green | Green | ILL+ — +12 V illumination supply |
| 5 | Red | Grey | ACC — switched +12 V supply |

**Orientation:** the photograph is taken from the wire-entry side of the plugged-in pigtail, with the latch above the terminals. From left to right the positions are `5 4 3 2 1` (red, green, white, empty, black). Viewed from the mating face of the unplugged pigtail with the latch above, the order is `1 2 3 4 5`. Verify pin 1 by continuity to the base ground with power disconnected; do not rely on aftermarket wire colours alone.

For a short local connection to an RP2040/RP2350 or other MCU, the pictured harness leaves TX− disconnected and uses the common GND reference. Keep DATA and GND close together and verify the actual signal voltage. Use the level adaptation described below (D45 pin 3, not R15 pin 1) and a current-limited 12 V supply on ACC. Never connect ILL+ or ACC to a GPIO. For permanent automotive installation, use suitable transient protection and signal conditioning.

Reference: *Toyota Altezza 1998–2005: service and repair manual*, Legion-Avtodata (Moscow, 2006), [printed pages 273–274](https://altezza-book.ru/Altezza.pdf#page=272), [D45/W connector and early navigation wiring, printed pages 298–299](https://altezza-book.ru/Altezza.pdf#page=297). The pinout is manual-derived and the connector/pigtail matches the pictured unit; verify electrical operation on your own hardware before applying power. IR decoding is bench-tested; the complete per-button mapping remains to be verified.


#### Service manual diagrams and terminal checks (English)

The following extracts are English translations of the reference manual identified above. The original connector numbers, signal names, wiring and test values are retained. The second wiring diagram was already labelled in English.

**Navigation system wiring — IR receiver and connection to the display**

![Navigation system wiring and IR receiver (English translation)](docs/IR_D45_Navigation_Wiring_EN.png)

**Docking base — connection to the navigation display**

![Docking base and navigation display wiring](docs/IR_D45_Docking_Base_Wiring.png)

**Connector A — terminal checks, pins 1–3**

![Connector A terminal tests for GND, TX− and TX+ (English translation)](docs/IR_D45_Terminal_Test_Pins_1-3_EN.png)

**Connector A — terminal checks, pins 4–5**

![Connector A terminal tests for ILL+ and ACC (English translation)](docs/IR_D45_Terminal_Test_Pins_4-5_EN.png)

**Electrical reference:** the manual specifies continuity to ground for pins 1 and 2, approximately **3 V between TX+ and TX−** under its ACC test condition, and **10–16 V** for ILL+ and ACC under the relevant test conditions. The 3 V test reading is not a specification of the waveform's peak logic voltage; confirm the actual NEC2 signal levels and timing on the bench before connecting an MCU.



## R15 connector — wired navigation controller

![R15 connector reference](docs/R15_Satnav_Controller.png)

| Pin | OEM wire colour | Signal | Connection / function |
|---:|---|---|---|
| 1 | Orange (shielded) | RE / TX DATA | ~5 V logic, NEC2 output; condition for 3.3 V GPIO |
| 2 | Green | ILL+ | +12 V illumination supply (optional for bench decoding) |
| 3 | Grey | ACC | Switched +12 V supply to controller |
| 4 | Shield / black | SGND | Signal ground / shield; left unconnected in the tested setup |
| 5 | Green-white | ILL− | Illumination return; not a negative 12 V rail |
| 6 | Brown | GND | Common device ground; connect to power-supply negative and MCU GND |

Confirm the connector orientation, wire colours and pin numbers against your own vehicle/controller before applying power. The illustration is a connector reference, not a universal harness guarantee. ACC and ILL are automotive supply lines, **never GPIO inputs**. Do not treat ground as a negative voltage rail. For bench testing, use a fused/current-limited regulated 12 V supply. Power the MCU separately; share the common ground. Leave illumination and SGND unconnected for initial testing unless your harness documentation requires otherwise.

### Default MCU input pins

| Platform | Default input | Ground |
|---|---|---|
| Arduino UNO / Nano classic / Mega 2560 (AVR) | D2 | GND |
| ESP32 / ESP32-C3 / ESP32-S3 | GPIO4 | GND |
| Raspberry Pi Pico / Pico 2 | GP4 (physical pin 6) | physical pin 8 or 38 |
| RP2040 Zero | GP4 | GND (consult board pinout) |

For a **5 V AVR board**, a verified 0–5 V logic signal can be connected to D2 and common ground. Never connect ACC directly. For a 3.3 V board, use level adaptation even if a particular GPIO is specified as fault-tolerant. Choose a pin that supports edge interrupts; the pin is configurable in `nec::begin(pin, activeLow)`.

### 5 V → 3.3 V resistor divider (1 kΩ + 2 kΩ)

For an approximately 5 V logic output on a controlled bench, use **R1 = 1 kΩ in series from the controller and R2 = 2 kΩ from the input junction to ground** (not the other way round).

```text
R15 pin 1 (RE, ~5 V) ── R1 1 kΩ ──┬── MCU input (D2 / GPIO4 / GP4)
                                   │
                                 R2 2 kΩ
                                   │
R15 pin 6 (GND) ───────────────────┴── MCU GND / power-supply GND
```

`Vout = Vin × R2 / (R1 + R2)`; at 5.00 V the nominal output is 3.33 V (at the measured 5.02 V, ~3.35 V). Use 1% resistors and verify the actual input voltage, including resistor tolerance and signal peaks, against the selected MCU's datasheet. If the board requires a strict ≤3.3 V input, use more margin (e.g. **1.2 kΩ series + 2 kΩ to ground**, nominal 3.125 V at 5 V) or an appropriate 5 V-tolerant, 3.3 V-output logic buffer, checking VIH/VIL as well. A divider is not an automotive transient-protection circuit; use proper signal protection/conditioning for permanent installation. Never drive an unpowered MCU input. Connect common ground first with power off, verify voltage before connecting DATA, and apply power before signal.

## Installation and first test

1. Download the [main ZIP](https://github.com/anyzunstudios/Arduino-LexusXE10NavigationRemoteLibrary/archive/refs/heads/main.zip) or clone this repository. In Arduino IDE, choose **Sketch → Include Library → Add .ZIP Library**, or place the repository directory (containing `library.properties` and `src/`) under your Arduino `libraries` directory.
2. Install/select the appropriate board core: Arduino AVR Boards, Espressif ESP32, or Earle Philhower's Arduino-Pico core (for RP2040/RP2350). For ESP32-C3/S3 with native USB, enable USB CDC On Boot if required by the board.
3. Open **File → Examples → Arduino Lexus XE10 Navigation Remote Library → LexusRemoteDecoder** (or `NEC2Decoder` for any NEC/NEC2 source).
4. Select the correct board and port, compile, upload, open Serial Monitor at **115200 baud** (debug link only, not the controller protocol). Press a button. No arm command required; `?` prints the version/configuration. In `LexusRemoteDecoder`, send `i` for the IR controller or `w` for the wired controller. The default is wired; to boot in IR mode, uncomment `#define NEC_REMOTE_PROFILE nec::RemoteProfile::IR` in the example sketch.

Example serial output (illustrative values based on the real MENU capture):

```text
# Arduino Lexus XE10 Navigation Remote Library | Lexus buttons | WIRED (w) v0.2.1-alpha | GPIO/D4 | live | 115200 baud | ?=help
#1 t=100000 delta=0 NEC_FULL addr=0x4480 cmd=0xCE inv=0x31 raw=0x31CE4480 check=OK EXTENDED button=MENU
#2 t=207645 delta=107645 NEC2_FULL_REPEAT addr=0x4480 cmd=0xCE inv=0x31 raw=0x31CE4480 check=OK EXTENDED button=MENU
```

## API example

The canonical public header is `LexusXE10NavigationRemote.h`. Existing sketches using `#include <AEandD_NEC2.h>` remain supported through a compatibility header; the original API defaults to the wired profile. To decode the IR remote, select `nec::RemoteProfile::IR` in both `readLexus` and `buttonName`.

```cpp
#include <LexusXE10NavigationRemote.h>

constexpr auto profile = nec::RemoteProfile::Wired; // use IR for the wireless remote

void setup() {
  Serial.begin(115200);
  if (!nec::begin()) {
    Serial.println("Invalid interrupt pin");
  }
}

void loop() {
  nec::Frame f{};
  while (nec::readLexus(f, profile)) {
    Serial.print(nec::buttonName(f, profile));
    Serial.print(" 0x");
    Serial.print(f.command, HEX);
    Serial.println(nec::isRepeat(f) ? " HOLD" : " FIRST");
  }
  if (nec::takeDropped()) Serial.println("Capture overflow");
}
```

| Function | Behaviour |
|---|---|
| `nec::begin(pin, activeLow)` | Start capture; default pin depends on board, default active LOW |
| `nec::read(frame)` | Generic NEC/NEC2 input, including invalid/orphan frames |
| `nec::readLexus(frame, profile)` | Valid mapped Lexus frames at address `0x4480` only; default is Wired |
| `nec::buttonName(frame, profile)` | Return mapped button name for Wired (default) or IR |
| `nec::isRepeat(frame)` | Identify NEC short or NEC2 full-frame repeat |
| `nec::takeDropped()` | Get and clear dropped-edge count |
| `nec::end()` | Stop capture and reset decoder |

`read` and `readLexus` consume the same queue; use one of them. `Frame` contains `kind`, `start_us`, `delta_us`, `raw`, `address`, `command`, `inverse`, `extended`, `valid`. Calls belong in setup/loop, not ISR or concurrent tasks. A held button repeats on the wire; the library does not synthesise RELEASE events. If a direction changes, process the new valid command rather than relying solely on a repeat flag.

## Button map (verified wired controller)

All commands use extended address `0x4480`:

| Button | Command | Button | Command |
|---|---|---|---|
| UP | `C0` | DOWN | `C1` |
| RIGHT | `C2` | LEFT | `C3` |
| UP_RIGHT | `C4` | DOWN_RIGHT | `C5` |
| UP_LEFT | `C6` | DOWN_LEFT | `C7` |
| ENTER | `C8` | DESTINATION | `CB` |
| BACK | `CC` | MENU | `CE` |
| MAP | `CF` | PLUS | `D0` |
| MINUS | `D1` | DISPLAY | `D2` |
| OFF | `89` | INFO | `94` |

Holding MAP for ~9.26 s produced 87 identical `CF` frames; **no separate VOICE command observed**. A receiver may interpret a long press as Voice; this remains application behaviour, not a verified additional command. Full inverse bytes and sample-frame references are in [BUTTON_MAP.md](extras/BUTTON_MAP.md).

## Build and verification

- Original wired controller: all 18 physical button labels verified on Pico 2; IR bench testing confirms NEC2, address 0x4480 and the differences documented above.
- v0.2.1-alpha: 12/12 fresh example builds on six targets (UNO, Nano, Mega 2560, Pico, Pico 2, RP2040 Zero). All five host test executions passed, including wired/IR profile mapping, reconstructed DISP repeat timing, filtering and legacy header compatibility.
- ESP32, ESP32-C3 and ESP32-S3 source support is retained; new v0.2.1-alpha builds on these targets are pending. The previous v0.2.0-alpha passed all 18 builds across nine targets.
- Physical re-testing of the updated IR profile, full IR button-by-button/electrical verification, and AVR/ESP32 physical testing remain pending.

See [build results](extras/BUILD_RESULTS.txt), [test results](extras/TEST_RESULTS.txt), [changelog](CHANGELOG.md) and [tests](extras/tests). **Current v0.2.1-alpha firmware** is under [extras/compiled-v0.2.1-alpha](extras/compiled-v0.2.1-alpha/). The [legacy v0.2.0-alpha firmware](extras/compiled/) does not include the IR profile. For Pico, use the UF2 for your exact board; for AVR and ESP32, uploading the current example through Arduino IDE is recommended.

Example command:

```sh
arduino-cli compile --fqbn arduino:avr:uno --library . examples/LexusRemoteDecoder
```

Repeat the host-side tests (C++11):

```sh
for f in extras/tests/test_all_frames.cpp extras/tests/test_buttons.cpp extras/tests/test_nec.cpp; do
  c++ -std=c++11 -Wall -Wextra -Werror "$f" -o /tmp/aend-test && /tmp/aend-test || exit 1
done
c++ -std=c++11 -Wall -Wextra -Werror -DARDUINO_ARCH_AVR \
  -Iextras/tests/arduino_stub -Isrc extras/tests/test_library_api.cpp \
  src/LexusXE10NavigationRemote.cpp -o /tmp/aend-api && /tmp/aend-api
# Verify existing sketches using the legacy public header:
c++ -std=c++11 -Wall -Wextra -Werror -DARDUINO_ARCH_AVR \
  -DLEXUS_XE10_TEST_LEGACY_HEADER -Iextras/tests/arduino_stub -Isrc \
  extras/tests/test_library_api.cpp src/LexusXE10NavigationRemote.cpp -o /tmp/aend-api-legacy && /tmp/aend-api-legacy
```

## About AE&D

[Anyzun Electronics & Development](https://www.aend-tech.com) — independent automotive electronics and protocol research. This project is not affiliated with Toyota or Lexus. The original controller can be reused in custom projects without relying on the obsolete navigation system. The previous UART implementation is retained in the [OLD-Version](https://github.com/anyzunstudios/Arduino-LexusXE10NavigationRemoteLibrary/tree/OLD-Version) branch for historical reference.
