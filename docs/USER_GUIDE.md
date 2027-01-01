# Arduino Lexus XE10 Navigation Remote Library — User Manual

**Version 0.4.0-alpha | AE&D — Anyzun Electronics & Development**

[GitHub Wiki](https://github.com/anyzunstudios/Arduino-LexusXE10NavigationRemoteLibrary/wiki) · [Repository](https://github.com/anyzunstudios/Arduino-LexusXE10NavigationRemoteLibrary)

This manual takes you from connecting your original Lexus navigation remote to building your own Arduino project. You do not need to know about NEC2, binary data or hexadecimal numbers to use the easy API. Physical testing with remote units from the US, European and Japanese markets has been reported; this is not a claim that every model-year combination has been tested.

## Contents
1. [What you need](#1-what-you-need)
2. [Identify and wire the remote](#2-identify-and-wire-the-remote)
3. [Install the library and run your first test](#3-install-the-library-and-run-your-first-test) · [Choose Complete or Lite](#choose-your-api-complete-or-lite)
4. [Button states and timing](#4-button-states-and-timing)
5. [Two remotes on one board](#5-two-remotes-on-one-board)
6. [Joystick and example projects](#6-joystick-and-example-projects)
7. [Raw data for advanced users](#7-raw-data-for-advanced-users)
8. [Complete API reference](#8-complete-api-reference)
9. [Troubleshooting and limitations](#9-troubleshooting-and-limitations)
10. [Protocol and button maps](#10-protocol-and-button-maps)

## 1. What you need

- A wired Lexus navigation controller (R15) or an IR navigation remote and its docking base (D45).
- An Arduino-compatible board: classic UNO/Nano/Mega, Raspberry Pi Pico/Pico 2/RP2040 Zero/RP2350 Zero or ESP32-family board.
- A regulated, fused/current-limited 12 V supply for the remote, separate MCU power (e.g. USB), jumper wires and a multimeter.
- For a 3.3 V MCU, suitable 5 V-to-3.3 V signal conditioning. A 1 kΩ + 2 kΩ resistor divider may be used for a controlled bench experiment, but an appropriate logic buffer or more divider margin is safer when the input limit is 3.3 V.
- Arduino IDE, a USB data cable and the board core for your board.

This is a receive-only library. It does not transmit vehicle-bus frames or replace a powered automotive interface. The original controller can be used for custom projects such as menus, navigation buttons, media controls, or a cursor. Vehicle installation and safety-critical control are outside this library's validation.

## 2. Identify and wire the remote

#### Remote variants by market

| Controller | Europe / US | Japan |
|---|---|---|
| **Wired (R15)** | <img src="remotes/Wired_EU_US.jpg" alt="Wired EU/US navigation controller" width="240"> | <img src="remotes/Wired_JP.jpg" alt="Wired Japanese navigation controller" width="240"> |
| **Wireless IR (D45)** | <img src="remotes/IR_EU_US.jpg" alt="Wireless IR EU/US navigation remote" width="240"> | <img src="remotes/IR_JP.jpg" alt="Wireless IR Japanese navigation remote" width="240"> |

**Photo notes:** The photographed EU/US wired controller has a 3D-printed joystick repair; the original `ENT` (ENTER) marking is therefore not visible. The centre button retains its ENTER function. The Japanese wired controller has a button marked TV in the position labelled OFF on the EU/US unit; bench testing confirmed it transmits the same `0x89` command. The new `Remote.TV` alias is equivalent to `Remote.OFF`. The Japanese IR handset uses Japanese labels for MENU, zoom, ENTER, POS and DISP. The photographs illustrate physical variants, not a guarantee of compatibility with every market/model-year combination.


### Wired remote (six positions, R15)

**Harness-side connector housing (Toyota OEM): [`90980-12012`](https://autoparts.toyota.com/products/product/housing-connector-female-9098012012)** — six-position female housing, two rows of three. The [Lexus IS300/IS200 European wiring manual EWD452E, connector part-number list](https://www.shoarmateam.nl/upload/Lexus/IS200%2BIS300/manual-is200/l_partno.pdf#page=4) names the wired navigation controller **R8**; R15 is the designation used for the wired connector reference on this page. The housing is documented in [Toyota RM1022E, page D–43](https://www.2jzgarage.com/wp-content/uploads/Supra/Workshop_Manual/Wire%20Harness%20Repair.pdf#page=118). Order the housing and suitable terminals or a matching pigtail; check keying and pin numbering before wiring.
![R15 connector reference](R15_Satnav_Controller.png)

| R15 — controller-side mating face (6 pins, two rows of three) | R15 — connected wiring harness (wire-entry side) |
|---|---|
| <img src="R15_Wired_Connector_Mating_Face.jpg" alt="Six-pin R15 socket on the wired navigation controller" width="300"> | <img src="R15_Wired_Connector_Connected_Harness.jpg" alt="R15 wiring harness plugged into the wired navigation controller" width="300"> |

Use the connector reference and pin numbers below to identify terminals. The two photographs show opposite sides of the connection; do not infer terminal numbering from wire colours alone.

| Pin | OEM colour | Function |
|---|---|---|
| 1 | Orange, shielded | RE / TX digital data |
| 2 | Green | ILL+ 12 V illumination |
| 3 | Grey | ACC switched 12 V |
| 4 | Shield / black | SGND signal return / shield |
| 5 | Green-white | ILL− illumination return |
| 6 | Brown | Common GND |

### IR remote docking base (five positions, D45)

**Harness-side connector housing (Toyota OEM): `90980-11909`**. This is the five-position female, non-waterproof housing identified by the maintainer for the IR receiver connector (D45/W in the Altezza reference used here; do not confuse it with the six-position wired R8 in EWD452E). Toyota's [Wire Harness Repair Manual RM1022E, page D–40](https://svkworks.com/resources/Toyota%20Connectors.pdf#page=115) documents the housing shape. This part number is for the housing, not the complete docking base or a pre-wired harness. Compare the latch/keying and terminal layout before ordering; connector designations and fitment vary by model year and market.

| D45 — docking base socket (5 pins, single row) | D45 — connected aftermarket pigtail (wire-entry side) |
|---|---|
| <img src="IR_D45_Docking_Base_Mating_Face.jpg" alt="Five-pin D45 socket on the IR docking base" width="300"> | <img src="IR_D45_Docking_Base_Connector.jpg" alt="D45 docking base with aftermarket pigtail connected" width="300"> |

Toyota 86825-53010 / CY-HS4851A. The base is powered by 12 V; the data line is NEC2, approximately 5 V idle preliminary. When the remote is docked, the downward IR emitter communicates with the base and the backlighting works. When removed, it uses the forward emitter and the original screen's upper-right IR receiver (viewed facing the screen).

| Pin | Aftermarket wire in photo | OEM colour | Function |
|---|---|---|---|
| 1 | Black | Brown | GND |
| 2 | Not populated | Signal return/shield | TX− / signal ground |
| 3 | White | Orange | TX+ NEC2 data |
| 4 | Green | Green | ILL+ 12 V |
| 5 | Red | Grey | ACC switched 12 V |

The connected-pigtail photo is viewed from the wire-entry side (latch up): left to right 5–1; mating face latch up: 1–5. Verify continuity with power removed. Aftermarket colours are not an electrical guarantee. The pictured short bench harness omits pin 2; whether signal return is needed in another installation must be checked. Do not blindly bridge TX− to GND.

Service reference: *Toyota Altezza 1998–2005: service and repair manual*, Legion-Avtodata (Moscow, 2006), [printed pages 273–274](https://altezza-book.ru/Altezza.pdf#page=272), [printed pages 298–299](https://altezza-book.ru/Altezza.pdf#page=297). The [README](https://github.com/anyzunstudios/Arduino-LexusXE10NavigationRemoteLibrary#service-manual-diagrams-and-terminal-checks-english) displays all four English wiring diagrams and terminal checks. The manual's 3 V test between TX+ and TX− is not proof of the waveform's peak voltage.

### Wiring a single remote

1. Switch off all power.
2. Connect supply negative to the controller's GND (R15 pin 6 or D45 pin 1).
3. Connect the MCU ground to the same GND. Leave illumination disconnected for the first test.
4. Connect fused ACC to 12 V (R15 pin 3 or D45 pin 5).
5. Verify DATA voltage before connecting it to the MCU (R15 pin 1 or D45 pin 3).
6. Power the MCU via USB, then power the remote. Do not drive its data into an unpowered MCU.

For a **verified 5 V AVR input**, use the verified 0–5 V logic signal and common ground. For **3.3 V boards**:
```text
DATA (~5 V) ---- 1 kΩ ----+---- MCU input
                          |
                        2 kΩ
                          |
GND ----------------------+---- MCU GND
```
At 5.02 V, the nominal output is 3.35 V. If the MCU requires a strict 3.3 V maximum, use 1.2 kΩ in series and 2 kΩ to ground (nominal 3.125 V at 5 V) or an appropriate logic buffer. Verify signal peaks and logic thresholds, including resistor tolerance. The divider is not protection against automotive transients. **Never connect ACC or ILL+ to a GPIO.**

| Board | Default first pin | Default second pin |
|---|---|---|
| UNO/Nano classic/Mega2560 | D2 | D3 |
| Pico/Pico 2 | GP4 (physical 6) | GP5 (physical 7) |
| RP2040 Zero | GP4 | GP5 |
| ESP32 family | GPIO4 | GPIO5 (check board pinout) |

Use pins with external interrupt capability. Pico ground can be physical pin 8 or 38. The MCU pin numbers are GPIO designations, not connector positions.

## 3. Install the library and run your first test

**Upgrading from an older release:** close Arduino IDE, move any previous `AEandD NEC2 Decoder` / `Arduino Lexus XE10 Navigation Remote Library` library folders out of the sketchbook's `libraries` directory (keep a backup), then install the current ZIP and reopen Arduino IDE. Do not retain duplicate copies of `AEandD_NEC2.h` or `LexusXE10NavigationRemote.h` in the active sketchbook. Otherwise a legacy sketch may silently compile against the old library and report `UNKNOWN` for IR DISP.

1. Install [Arduino IDE](https://www.arduino.cc/en/software).
2. In Boards Manager, install Arduino AVR Boards, Arduino-Pico (Earle Philhower) for Pico/RP2040/RP2350, or Espressif ESP32 for your specific board.
3. Get the [main ZIP](https://github.com/anyzunstudios/Arduino-LexusXE10NavigationRemoteLibrary/archive/refs/heads/main.zip).
4. Choose Sketch → Include Library → Add .ZIP Library. Select the ZIP. No external NEC library is necessary.
5. Choose File → Examples → Arduino Lexus XE10 Navigation Remote Library → **WiredRemote** or **InfraredRemote**.
6. Select Tools → Board and Port, then click Upload.
7. Open Serial Monitor at 115200 baud. Press buttons; the example prints one name per press, with the correct physical profile. ESP32-C3/S3 native USB may require USB CDC On Boot depending on the board.

For supported Pico boards, the [precompiled UF2 files](https://github.com/anyzunstudios/Arduino-LexusXE10NavigationRemoteLibrary/tree/main/extras/compiled-v0.4.0-alpha) let you skip compilation: hold BOOTSEL while connecting USB; release BOOTSEL and copy the matching UF2 to the boot drive. Reconnect or open the serial port that appears. Never flash the wrong board's file.

### Minimal custom sketch
```cpp
#include <LexusXE10NavigationRemote.h>
LexusRemote Remote;

void setup() {
  Serial.begin(115200);
  if (!Remote.begin(LexusRemoteDefaultPin, RemoteTypeWired))
    Serial.println("Invalid or unavailable input");
}
void loop() {
  Remote.update();
  if (Remote.AnyJustPressed) Serial.println(Remote.LastButtonName);
}
```
Change `RemoteTypeWired` to `RemoteTypeIR` for the IR base. Both use the same address; the library cannot reliably infer the physical controller. `Remote.begin(4, RemoteTypeIR)` uses GPIO 4 explicitly; change the pin for your board.

## Choose your API: Complete or Lite

**One library, two profiles.** Both use the same receive-only NEC2 engine, physical button maps, timers, joystick and raw frame support. No extra library, board settings or configuration files are required. The original Complete API remains the default.

```cpp
#include <LexusXE10NavigationRemote.h>

LexusRemote Remote;      // Complete: recommended for beginners
// LexusRemoteLite Remote; // Lite: choose this instead for a smaller firmware
```

| Feature | Complete (`LexusRemote`) | Lite (`LexusRemoteLite`) |
|---|---|---|
| Wired / IR maps and Japanese aliases | Yes | Yes |
| Two independent remotes (total, including mixed profiles) | Yes | Yes |
| Timing, raw data, joystick, any-button events | Yes | Yes |
| Typed button queries and getters | Yes | Yes |
| `Remote.MENU.Pressed` and other named state objects | Yes | No |
| `Remote.Button("MENU")`, text queries and `LastButtonName` | Yes | No |
| `case Remote.MENU:` in a switch | Use `RemoteButton::MENU` instead | Yes |

For existing sketches, no changes are needed. Lite stores one active button, its confirmed duration and compact independent event masks; it does not allocate per-button state objects, text lookup tables or name strings. The new Complete string lookup uses flash-resident literals on AVR; the legacy LastButtonName pointer retains its original RAM-string compatibility. Both profiles share two capture slots. A mixed installation can use `LexusRemote Wired;` and `LexusRemoteLite IR;` on separate input pins.

### Complete: simple, natural button queries

```cpp
Remote.update();
if (Remote.MENU.Pressed) { /* Menu is down */ }
if (Remote.isPressed(Remote.MENU)) { /* Same state */ }
if (Remote.isPressed("MENU")) { /* Same state by name */ }
if (Remote.isHeld(Remote.MAP)) { /* Long press is confirmed */ }
if (Remote.isReleased("MINUS")) { /* Released on this update */ }

if (Remote.Button("MINUS").Held) { /* Text lookup */ }
if (Remote.Button(Remote.MINUS).Held) { /* Named-state lookup */ }
```

Text names are case-sensitive (use the documented uppercase labels). An unknown or null name returns an inactive snapshot, not an error or another button. `Button(...)` returns a state snapshot by value; it is not a writable reference. The Complete profile also accepts `RemoteButton::MENU` in every query. `Button(Remote.MENU)` reads that local named snapshot; use the members of the same remote instance.

### Lite: compact identifiers and switch cases

```cpp
LexusRemoteLite Remote;

void setup() {
  Remote.begin(LexusRemoteDefaultPin, RemoteTypeWired);
  Remote.setTiming(0, 400, 180);
}

void loop() {
  Remote.update();

  switch (Remote.getJustPressed()) {
    case Remote.MENU: /* Open menu once */ break;
    case Remote.MAP:  /* Open map once */ break;
    default: break;
  }

  switch (Remote.getHeld()) {
    case Remote.MINUS: /* Zoom out at your own repeat cadence */ break;
    case Remote.PLUS:  /* Zoom in at your own repeat cadence */ break;
    default: break;
  }

  if (Remote.isReleased(Remote.MAP)) { /* Stop map action */ }
}
```

The short Lite labels are compile-time constants of the one-byte `RemoteButton` enum. No string comparison is needed. Complete's `Remote.MENU` is a state object, so use `case RemoteButton::MENU:` in Complete. The enum syntax works on both profiles. Explicit `RemoteButton::` is optional in Lite. For profile-independent zoom semantics, query `Remote.DETAIL` / `Remote.WIDE` (or `RemoteButton::DETAIL` / `RemoteButton::WIDE`); the IR and wired physical PLUS/MINUS codes are reversed.

### New functions shared by both profiles

| Method or property | Meaning |
|---|---|
| `getPressed()` | Current confirmed pressed button, including when held; otherwise NONE |
| `getHeld()` | Current confirmed held button; otherwise NONE |
| `getReleased()` | Most recent released button in this update; otherwise NONE |
| `getJustPressed()` | Most recent new press in this update; otherwise NONE |
| `getJustHeld()` | Most recent held transition in this update; otherwise NONE |
| `isPressed(button)` / `isHeld(button)` | Continuous state for the requested button |
| `isReleased(button)` | Release event for the requested button, one update only |
| `isJustPressed(button)` / `isJustHeld(button)` | New press / first confirmed hold, one update only |
| `Button(button)` | Snapshot: Pressed, Held, PressedMs, JustPressed, JustHeld, JustReleased |
| `LastButton` | Last valid mapped button ID, retained after release; reset by begin/end |

Getters return `RemoteButton::NONE` (also `Remote.NONE` in Lite) when no relevant state/event exists. Returned IDs use canonical names: MAP/POS and OFF/TV have the same IDs; DETAIL/WIDE resolve to the physical PLUS or MINUS of the selected profile when queried. These IDs are **not NEC command bytes**; use `RemoteCommandRaw` for the actual wire code.

`getHeld()` and `getPressed()` stay active between valid repeat frames, so a switch on either method runs on every loop iteration. Use one-update getters for single actions, or implement an application-specific repeat timer for volume/zoom. A release is inferred using the configured timeout; `isReleased()` is an event, not the inverse of `isPressed()`. Individual event masks preserve all distinct button events in a single update; getters return the most recent matching event only. Call `update()` frequently.

See [CompleteQueries](../examples/CompleteQueries/), [LiteSwitch](../examples/LiteSwitch/), [LiteTwoRemotes](../examples/LiteTwoRemotes/) and [MixedProfiles](../examples/MixedProfiles/).

## 4. Button states and timing

Use the friendly names instead of HEX. `Remote.MENU.Pressed` is true throughout an active MENU press. `Remote.MENU.Held` becomes true only when a valid frame confirms the requested duration. Events beginning with `Just` are true for one call to `update()` and cleared on the next call.

```cpp
void loop() {
  Remote.update();
  if (Remote.MENU.JustPressed) Serial.println("Open menu once");
  if (Remote.PLUS.JustHeld) Serial.println("Long PLUS action once");
  if (Remote.PLUS.Held) {
    // Continuous state: use your own output cadence, not every loop iteration.
  }
  if (Remote.PLUS.JustReleased) Serial.println("Stop PLUS action");
  if (Remote.MAP.PressedMs >= 500) {
    // Confirmed duration >= 500 ms; this is a continuous condition.
  }
}
```

If you only want a short or long action, choose on release using an application flag set by `JustHeld`, and reset it on the next `JustPressed`. This avoids firing a short action before knowing whether the press becomes long.

### Timing configuration
```cpp
const uint32_t msPressed=0;
const uint32_t msHold=400;
const uint32_t msReleased=180;

void setup() {
  Serial.begin(115200);
  if (!Remote.setTiming(msPressed, msHold, msReleased))
    Serial.println("Invalid thresholds");
  Remote.begin(LexusRemoteDefaultPin, RemoteTypeWired);
}
```
- **msPressed:** minimum confirmed duration before the input becomes Pressed. Default 0, first valid frame.
- **msHold:** minimum confirmed duration before Held. Default 400. Must not be less than msPressed. A valid frame must arrive at or beyond the threshold.
- **msReleased:** timeout since the last complete valid mapped frame. Default 180. Must be nonzero. Increasing to around 250 ms tolerates a missed 108 ms repeat but delays release.
- Thresholds are in milliseconds, configurable independently, 0–60000 for press/held and 1–60000 for release. Invalid settings return false and leave the previous configuration unchanged.

The actual signal repeats at about 108 ms (not UART). A short press can generate an initial frame plus repeats at 108, 216 and 324 ms. With the default 400 ms, none of those alone becomes Held; the next valid frame near 432 ms confirms Held. No release frame has been observed, so the library infers the release when valid mapped messages stop. A new mapped button releases the previous one immediately. Back-to-back presses of the same button without a sufficient gap are indistinguishable from a held button; no software can fully resolve that without an explicit physical release signal.

`PressedMs` is the duration confirmed by received frames, not a continuously advancing stopwatch. It resets to zero on release. The last button name stays available.

## 5. Two remotes on one board

```cpp
#include <LexusXE10NavigationRemote.h>
LexusRemote Remote[2];

void setup() {
  Serial.begin(115200);
  Remote[0].setTiming(0,400,180); // optional
  Remote[1].setTiming(0,500,240); // optional
  bool wiredOK=Remote[0].begin(LexusRemoteDefaultPin,RemoteTypeWired);
  bool irOK=Remote[1].begin(LexusRemoteSecondPin,RemoteTypeIR);
  if (!wiredOK || !irOK) Serial.println("Check input pins");
}
void loop() {
  Remote[0].update();
  Remote[1].update();
  if (Remote[0].PLUS.JustPressed) Serial.println("Wired PLUS");
  if (Remote[1].PLUS.JustPressed) Serial.println("IR PLUS");
}
```

You can also declare `LexusRemote Remote0, Remote1;` and call each object's `begin()` and `update()` separately. Connect distinct data pins with appropriate signal conditioning. Share common ground; do not connect the two data outputs together. Two simultaneous physical presses on different remotes are supported with independent queues and states. Duplicate inputs or a third active input return false. One physical remote typically transmits one command at a time.

## 6. Joystick and example projects

```cpp
Remote.update();
int x=Remote.Joystick.X;
int y=Remote.Joystick.Y;
if (Remote.ENTER.JustPressed) Serial.println("Select");
```

| Direction | X | Y |
|---|---:|---:|
| Up | 0 | +1 |
| Down | 0 | -1 |
| Right | +1 | 0 |
| Left | -1 | 0 |
| Up-right | +1 | +1 |
| Up-left | -1 | +1 |
| Down-right | +1 | -1 |
| Down-left | -1 | -1 |
| Idle / non-direction button | 0 | 0 |

For a GUI or cursor, update the local cursor at its own rate using these axes. The physical NEC2 frame cadence does not need to dictate display refresh.

### LED demonstration
Use a board with a simple built-in LED or an external LED with an appropriate series resistor. Open `ControlLED`. The LED indicates PLUS pressed and turns off when released. It is not a vehicle output or power driver.

### Full examples
Open them from Arduino IDE or browse the [examples directory](https://github.com/anyzunstudios/Arduino-LexusXE10NavigationRemoteLibrary/tree/main/examples):
- **WiredRemote / InfraredRemote:** named button output without programming knowledge.
- **TwoRemotes:** individual state, hold and release events.
- **ButtonTiming:** configure threshold values; one-shot events.
- **JoystickAxes:** direction values and centre button.
- **ControlLED:** basic output.
- **RawData:** professional inspection of address, command and full frame.
- **JapaneseAliases:** Japanese-labelled TV, current position, detail and wide-area states.
- **AllFunctions:** complete easy API demonstration, including raw data, aliases, timing, start/stop.
- **NEC2Decoder / LexusRemoteDecoder:** advanced original diagnostics, including invalid frames and all repeat types. Select the latter's profile by sending i or w in Serial Monitor.

## 7. Raw data for advanced users

```cpp
Remote.update();
if (Remote.RawAvailable) {
  Serial.print("ID=0x");  Serial.print(Remote.RemoteRawID, HEX);
  Serial.print(" CMD=0x"); Serial.print(Remote.RemoteCommandRaw, HEX);
  Serial.print(" RAW=0x"); Serial.println(Remote.RemoteDataRaw, HEX);
}
```

Example: IR DISP `ID=0x4480 CMD=0xCD RAW=0x32CD4480`. The full raw word is in NEC wire-byte order represented as a little-endian 32-bit integer: `80 44 CD 32`. The snapshot reports the last valid NEC frame (including a valid unknown/foreign command); those frames do not change button states or reset their release timer. `RawAvailable` is reset on the next update. If several frames arrive before an update, the snapshot contains the last one. Use the original `nec::read(frame)` API for detailed frame-by-frame tracing and invalid-frame diagnostics; do not mix the two capture APIs in the same sketch.

## 8. Complete API reference

### Japanese-market aliases

Use the same `RemoteTypeWired` or `RemoteTypeIR` for Japanese units. No regional protocol selector is needed. The canonical `LastButtonName` / low-level diagnostic output stays compatible (e.g. wired TV reports `OFF`). The following aliases expose the same button states and one-update events without extra NEC commands:

| API alias | Japanese marking / English meaning | Underlying wired state | Underlying IR state |
|---|---|---|---|
| `Remote.TV` | TV | OFF (89) | Inactive |
| `Remote.CURRENT_POSITION` | 現在地 — current position | MAP (CF) | POS (CF) |
| `Remote.CONFIRM` | 決定 — confirm | ENTER (C8) | ENTER (C8) |
| `Remote.RETURN` | 戻る — return | BACK (CC) | Inactive |
| `Remote.INFORMATION` | 情報 — information | INFO (94) | Inactive |
| `Remote.SCREEN` | 画面 — screen | DISP (D2) | DISP (CD) |
| `Remote.PICTURE_QUALITY_OFF` | 画質・消 — picture quality / off | DISP (D2) | DISP (CD) |
| `Remote.DETAIL` | 詳細 — detail / zoom in | PLUS (D0) | MINUS (D0) |
| `Remote.WIDE` | 広域 — wide area / zoom out | MINUS (D1) | PLUS (D1) |
| `Remote.DEST` / `Remote.DESTINATION` | 目的地設定 — set destination | DEST (CB) | Inactive |

`DETAIL` and `WIDE` are profile-aware read-only state snapshots refreshed on every `update()`; the other entries directly alias existing states. `CURRENT_POSITION` does not generate a separate voice action: the wired top button also bears the repeat-voice legend, but no distinct NEC command has been observed. The aliases only report button input, not automatically execute navigation, TV or picture functions.

```cpp
Remote.update();
if (Remote.TV.JustPressed) {
  // Japanese wired TV; same physical command as EU/US OFF.
}
if (Remote.DETAIL.Pressed) {
  // Zoom in / detail, automatically mapped for the connected controller.
}
if (Remote.WIDE.JustPressed) {
  // Wide-area view / zoom out.
}
```

See [JapaneseAliases](https://github.com/anyzunstudios/Arduino-LexusXE10NavigationRemoteLibrary/tree/main/examples/JapaneseAliases) for a complete sketch.


### Objects and methods
| API | Behaviour |
|---|---|
| `LexusRemote Remote;` | Create one remote. No dynamic allocation. Non-copyable. |
| `Remote.begin(pin,type,activeLow=true)` | Start; returns true if input/slot is available. Defaults: board first pin, wired, active LOW. |
| `Remote.end()` | Stop and detach, clear button and raw states, free the slot. |
| `Remote.update()` | Drain queued pulses; update all states and reset previous one-update events. Call frequently. |
| `Remote.setTiming(pressed,held,released)` | Validate per-instance thresholds. Returns true on success. |
| `Remote.takeDropped()` | Return and clear observed dropped-edge count. Overflow clears active state and resynchronises. |
| `RemoteTypeWired` / `RemoteTypeIR` | Select physical button map. |
| `LexusRemoteDefaultPin` / `LexusRemoteSecondPin` | Board-dependent suggested input pins. |

### Button members
`MENU`, `MAP` / `POS`, `DEST` / `DESTINATION`, `UP`, `DOWN`, `RIGHT`, `LEFT`, `UP_RIGHT`, `DOWN_RIGHT`, `UP_LEFT`, `DOWN_LEFT`, `ENTER`, `PLUS`, `MINUS`, `BACK`, `OFF`, `DISP` / `Display`, `INFO`. DEST is the wired-only physical label; DESTINATION is retained as a code alias. Uppercase `DISPLAY` conflicts with an Arduino core macro, so use `DISP` for both profiles. All state members are intended to be read only.

| Per-button property | Meaning |
|---|---|
| Pressed | Currently pressed |
| Held | Confirmed long press |
| PressedMs | Confirmed active duration; resets on release |
| JustPressed | First confirmed press during this update |
| JustHeld | First confirmed long press during this update |
| JustReleased | Button released during this update |

| Remote property | Meaning |
|---|---|
| AnyPressed | At least one button pressed |
| AnyHeld | At least one button held |
| AnyJustPressed / AnyJustHeld / AnyJustReleased | Any corresponding event during the current update |
| LastButtonName (Complete only) | Last mapped button name (POS for IR, MAP for wired; DISP for both) |
| LastButton (both profiles) | Last mapped one-byte button ID; use typed getters for current state |
| Joystick.X / Joystick.Y | Active direction, each −1, 0 or +1 |
| RawAvailable | New valid raw data during current update |
| RemoteRawID | Last valid NEC address (16-bit; extended address 0x4480 for these remotes) |
| RemoteCommandRaw | Last valid command byte |
| RemoteDataRaw | Full 32-bit raw frame |

Multiple transitions can occur within one update: individual button event flags remain set for that update. For exact ordered events, service the input frequently or use the advanced decoder. The library uses two independent interrupt capture slots. Call begin/update/end from the normal Arduino loop/setup context; do not call from an ISR or multiple concurrent tasks.

## 9. Troubleshooting and limitations

- **No output:** verify USB data cable, selected board/port, 115200 baud, ACC supply, common ground and exact input pin; press a button. Check signal with an oscilloscope or logic analyzer after appropriate level adaptation.
- **Wrong labels:** check wired versus IR profile. The shared NEC2 address cannot auto-detect hardware.
- **Long press fires too early:** increase msHold; never use the NEC repeat marker alone as evidence of a long physical press.
- **Release seems too slow or early:** adjust msReleased. A lower value improves responsiveness but a lost repeat may produce a false release; a higher value tolerates missing frames.
- **Dropped edges:** remove long delay(), blocking serial writes and slow callbacks. Run update() frequently (ideally every few milliseconds). Two inputs require timely servicing of both.
- **No output with IR handset removed:** the docking base receives only while docked; the separate OEM screen receiver is not connected by this library.
- **Board cannot start second remote:** choose two distinct, supported interrupt pins. On UNO/Nano D2 and D3 are the standard external interrupt pins. Use the physical pinout of your specific board.
- **Safety:** confirm the signal levels first; never put 12 V on GPIO. Automotive installation requires transient protection and validation. Bench software tests are not vehicle qualification.

## 10. Protocol and button maps

Common extended NEC2 address `0x4480`; active-low idle-high signal; nominal measured 8.923 ms header mark, 4.463 ms space, 558 µs bit marks, about 558 µs zero space and 1674 µs one space. Command inverse byte must complement the command. Typical full-frame repeats occur at roughly 108 ms. See [button evidence](https://github.com/anyzunstudios/Arduino-LexusXE10NavigationRemoteLibrary/blob/main/extras/BUTTON_MAP.md).

| Button name (EU/US) | Wired code | IR code | Wired JP label | IR JP label |
|---|---|---|---|---|
| MENU | `0xCE` | `0xCE` | メニュー | メニュー |
| UP | `0xC0` | `0xC0` | ↑ | ↑ |
| DOWN | `0xC1` | `0xC1` | ↓ | ↓ |
| RIGHT | `0xC2` | `0xC2` | → | → |
| LEFT | `0xC3` | `0xC3` | ← | ← |
| UP_RIGHT | `0xC4` | `0xC4` | ↗ | ↗ |
| DOWN_RIGHT | `0xC5` | `0xC5` | ↘ | ↘ |
| UP_LEFT | `0xC6` | `0xC6` | ↖ | ↖ |
| DOWN_LEFT | `0xC7` | `0xC7` | ↙ | ↙ |
| ENTER | `0xC8` | `0xC8` | 決定 | 決定 |
| PLUS | `0xD0` | `0xD1` | 詳細 | 広域 |
| MINUS | `0xD1` | `0xD0` | 広域 | 詳細 |
| MAP (wired) / POS (IR) | `0xCF` | `0xCF` | 現在地 / 再音声 | 現在地 |
| DISP | `0xD2` | `0xCD` | 画質・消 | 画面 |
| DEST | `0xCB` | — | 目的地設定 | — |
| BACK | `0xCC` | — | 戻る | — |
| OFF | `0x89` | — | TV | — |
| INFO | `0x94` | — | 情報 | — |

— = no physical button on that remote. The arrows represent joystick directions (diagonals are combined positions, not separate printed labels). The Japanese units use the same commands as their EU/US equivalents; the printed legends are different. The maintainer verified this in a physical test on 2027-01-01. Note that the JP IR detail/wide legends correspond to the IR physical minus/plus positions, respectively, whereas the JP wired layout is the reverse.

The wired remote has 18 physical controls. The IR handset has 14 confirmed controls: MENU, eight joystick directions, ENTER, PLUS, MINUS, POS, and DISP. DEST, BACK, OFF and INFO are not present on the IR handset. DISP is physically labelled DISP on both: D2 for wired and CD for IR. These wired-only button states will remain inactive in the IR profile. IR electrical levels must still be scoped. The manual and wiring references are in the [README](https://github.com/anyzunstudios/Arduino-LexusXE10NavigationRemoteLibrary). The old UART version is preserved on OLD-Version as historical reference. 
