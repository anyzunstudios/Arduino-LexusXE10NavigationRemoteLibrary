# Arduino Lexus XE10 Navigation Remote Library

**v0.4.0-alpha · Lexus IS200 / IS300 · Toyota Altezza · Arduino AVR / ESP32 / Pico**

Reuse your original Lexus navigation controller in your own projects. You do not need to understand the NEC2 protocol or hexadecimal commands: connect the remote, select its type and use familiar button names in Arduino. Supports the wired controller and the wireless IR docking base, including two independent remotes on one microcontroller. The wired controller has 18 controls and the IR controller has 14. **Verified with remote units from the US, European and Japanese markets** (reported physical bench tests; exact model-year combinations are not yet catalogued).

Developed by **AE&D — Anyzun Electronics & Development**.

[GitHub Wiki — full user manual](https://github.com/anyzunstudios/Arduino-LexusXE10NavigationRemoteLibrary/wiki) · [Version-controlled manual](docs/USER_GUIDE.md) · [Examples](examples/) · [IR connector](#d45-connector--infrared-docking-base-toyota-86825-53010) · [Wired connector](#r15-connector--wired-navigation-controller)

## Quick start

### 1. Identify your remote
- **Wired navigation controller (R15):** fixed remote with six-position connector.
- **Wireless IR remote (D45):** removable remote with five-position docking base. The base receives commands while the remote is docked. See the [IR details and connector photo](#d45-connector--infrared-docking-base-toyota-86825-53010).

#### Remote variants by market

| Controller | Europe / US | Japan |
|---|---|---|
| **Wired (R15)** | <img src="docs/remotes/Wired_EU_US.jpg" alt="Wired EU/US navigation controller" width="240"> | <img src="docs/remotes/Wired_JP.jpg" alt="Wired Japanese navigation controller" width="240"> |
| **Wireless IR (D45)** | <img src="docs/remotes/IR_EU_US.jpg" alt="Wireless IR EU/US navigation remote" width="240"> | <img src="docs/remotes/IR_JP.jpg" alt="Wireless IR Japanese navigation remote" width="240"> |

**Photo notes:** The photographed EU/US wired controller has a 3D-printed joystick repair; the original `ENT` (ENTER) marking is therefore not visible. The centre button retains its ENTER function. The Japanese wired controller has a button marked TV in the position labelled OFF on the EU/US unit; bench testing confirmed it transmits the same `0x89` command. The new `Remote.TV` alias is equivalent to `Remote.OFF`. The Japanese IR handset uses Japanese labels for MENU, zoom, ENTER, POS and DISP. The photographs illustrate physical variants, not a guarantee of compatibility with every market/model-year combination.

### 2. Connect it safely
Use a fused/current-limited regulated 12 V supply for ACC and connect the remote and microcontroller grounds together. The controller's data line is approximately 5 V at idle; **never connect a 12 V supply wire to a GPIO.** For a 3.3 V board, use level adaptation and confirm actual voltage (see the [divider and pinout](#5-v--33-v-resistor-divider-1-kω--2-kω)). Do not drive an unpowered input.

| Board | First remote input | Optional second input |
|---|---|---|
| Arduino UNO / Nano classic / Mega | D2 | D3 |
| Raspberry Pi Pico / Pico 2 | GP4 (physical pin 6) | GP5 (physical pin 7) |
| RP2040 Zero / RP2350 Zero | GP4 | GP5 |
| ESP32 / C3 / S3 | GPIO4 | GPIO5 (verify your board exposes both) |

### 3. Install and test (no programming experience required)

**Upgrading from an older release:** close Arduino IDE, move any previous `AEandD NEC2 Decoder` / `Arduino Lexus XE10 Navigation Remote Library` library folders out of the sketchbook's `libraries` directory (keep a backup), then install the current ZIP and reopen Arduino IDE. Do not retain duplicate copies of `AEandD_NEC2.h` or `LexusXE10NavigationRemote.h` in the active sketchbook. Otherwise a legacy sketch may silently compile against the old library and report `UNKNOWN` for IR DISP.
1. Install [Arduino IDE](https://www.arduino.cc/en/software) and the board core for your exact microcontroller.
2. Download the [library ZIP](https://github.com/anyzunstudios/Arduino-LexusXE10NavigationRemoteLibrary/archive/refs/heads/main.zip). In Arduino IDE, choose **Sketch → Include Library → Add .ZIP Library**, then select the ZIP.
3. Choose **File → Examples → Arduino Lexus XE10 Navigation Remote Library → WiredRemote** or **InfraredRemote**.
4. Select your board and USB port, click **Upload**, and open the **Serial Monitor at 115200 baud**.
5. Press a button. The example prints the button name once per press, such as `MENU`, `PLUS`, `ENTER` or `DISP` (IR). No arm command or HEX decoding required.

For Pico/Pico 2/Zero, a precompiled UF2 can also be dragged to the RPI-RP2 or RP2350 drive after connecting the board in BOOTSEL mode; see [current firmware](extras/compiled-v0.4.0-alpha/). Use the file for your exact board and remote. Use Arduino IDE to upload if you have another MCU.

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

See [CompleteQueries](examples/CompleteQueries/), [LiteSwitch](examples/LiteSwitch/), [LiteTwoRemotes](examples/LiteTwoRemotes/) and [MixedProfiles](examples/MixedProfiles/).

## Easy API

```cpp
#include <LexusXE10NavigationRemote.h>

LexusRemote Remote;

void setup() {
  Serial.begin(115200);
  Remote.begin(LexusRemoteDefaultPin, RemoteTypeWired);
  // For the wireless remote: RemoteTypeIR
}

void loop() {
  Remote.update();

  if (Remote.MENU.JustPressed) {
    Serial.println("Menu pressed");
  }
  if (Remote.PLUS.Held) {
    // PLUS is being held (continuous state)
  }
}
```

| Property | Meaning |
|---|---|
| `Remote.MENU.Pressed` | Button currently pressed |
| `Remote.MENU.Held` | Confirmed long press |
| `Remote.MENU.PressedMs` | Last confirmed active duration in milliseconds |
| `Remote.MENU.JustPressed` | New press, one update only |
| `Remote.MENU.JustHeld` | First confirmed long press, one update only |
| `Remote.MENU.JustReleased` | Release inferred from silence or a different button, one update only |
| `Remote.AnyPressed` / `Remote.AnyHeld` | Any button currently pressed / held |
| `Remote.AnyJustPressed` / `Remote.AnyJustHeld` / `Remote.AnyJustReleased` | One-update any-button events |
| `Remote.LastButtonName` | Last valid mapped button name; retained after release |
| `Remote.Joystick.X`, `Remote.Joystick.Y` | Direction axes (-1, 0, +1; right and up are positive) |
| `Remote.RawAvailable` | A valid raw NEC frame was received during this update |
| `Remote.RemoteRawID` / `Remote.RemoteCommandRaw` / `Remote.RemoteDataRaw` | Last valid address, command byte, and full 32-bit frame |

All 18 wired and 14 IR physical button functions are accessible. Wired-only buttons remain inactive on the IR profile. `MAP` / `POS` and `DEST` / `DESTINATION` are aliases (DEST is the wired-only physical label); use `DISP` or `Display` on either remote (Arduino reserves uppercase `DISPLAY` as a macro). The name reported is `POS` for IR and `MAP` for wired; **DISP** is the physical label on both (wired D2, IR CD). Each instance selects the appropriate protocol map automatically from its explicit type.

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

### Two remotes on one board

```cpp
LexusRemote Remote[2];

void setup() {
  Serial.begin(115200);
  Remote[0].begin(LexusRemoteDefaultPin, RemoteTypeWired);
  Remote[1].begin(LexusRemoteSecondPin, RemoteTypeIR);
}

void loop() {
  Remote[0].update();
  Remote[1].update();
  if (Remote[0].PLUS.JustPressed) Serial.println("Wired PLUS");
  if (Remote[1].PLUS.JustPressed) Serial.println("IR PLUS");
}
```

Call `update()` frequently for both inputs (avoid blocking delays). Inputs, states, mappings and timing are independent; both controllers can be used at the same time. The physical remote sends only one command at a time. Both have the same NEC address, so the profile must be selected manually.

### Configure button timing (optional)

```cpp
const uint32_t msPressed  = 0;
const uint32_t msHold     = 400;
const uint32_t msReleased = 180;

// In setup():
Remote.setTiming(msPressed, msHold, msReleased);
```

The measured NEC2 repeats arrive about every 108 ms. A short physical press can produce several full frames. `Held` is confirmed by a valid frame at or beyond the configured threshold, not by a repeat flag or by elapsed idle time. With the default 400 ms threshold, held is normally confirmed on the repeat at about 432 ms. Release is inferred after the configured silence; lower settings increase the risk of false release on missing frames. Thresholds can be set independently for each remote.

### Example sketches
| Example | What it does |
|---|---|
| [WiredRemote](examples/WiredRemote/) | Print wired button names once per press |
| [InfraredRemote](examples/InfraredRemote/) | Print IR button names once per press |
| [TwoRemotes](examples/TwoRemotes/) | Both remotes simultaneously on separate inputs |
| [ButtonTiming](examples/ButtonTiming/) | Configure timings, detect press / held / release |
| [JoystickAxes](examples/JoystickAxes/) | Read all joystick directions as X/Y |
| [ControlLED](examples/ControlLED/) | Control an LED while PLUS is pressed |
| [RawData](examples/RawData/) | View address, command and full raw data |
| [JapaneseAliases](examples/JapaneseAliases/) | Japanese legends and profile-aware zoom aliases |
| [AllFunctions](examples/AllFunctions/) | Demonstrate the complete easy API |
| [CompleteQueries](examples/CompleteQueries/) | Named, text and enum queries; one-update events |
| [LiteSwitch](examples/LiteSwitch/) | Compact switch cases and typed state queries |
| [LiteTwoRemotes](examples/LiteTwoRemotes/) | Two compact remote instances |
| [MixedProfiles](examples/MixedProfiles/) | Complete and Lite on separate inputs |
| [NEC2Decoder](examples/NEC2Decoder/) / [LexusRemoteDecoder](examples/LexusRemoteDecoder/) | Original advanced diagnostic output |

## Compatibility at a glance

| Controller / platform | Status |
|---|---|
| OEM wired Lexus XE10 navigation controller (R15) | **Verified on Pico 2** — 18 buttons, extended NEC2 |
| OEM wireless IR remote and docking base (D45) | **Bench-tested** — all 14 physical controls and their mapping confirmed; electrical verification pending |
| AVR / ESP32 / RP2040 / RP2350 | Arduino AVR / RP2040 / RP2350; ESP32 source support retained, see build status |

[Quick start](#quick-start) · [Wired pinout (R15)](#r15-connector--wired-navigation-controller) · [IR docking base (D45)](#d45-connector--infrared-docking-base-toyota-86825-53010) · [API](#easy-api) · [Button map](#button-map-wired-and-ir-controllers)


## Hardware reference

## R15 connector — wired navigation controller

**Harness-side connector housing (Toyota OEM): [`90980-12012`](https://autoparts.toyota.com/products/product/housing-connector-female-9098012012)** — six-position female housing, two rows of three. The [Lexus IS300/IS200 European wiring manual EWD452E, connector part-number list](https://www.shoarmateam.nl/upload/Lexus/IS200%2BIS300/manual-is200/l_partno.pdf#page=4) names the wired navigation controller **R8**; R15 is the designation used for the wired connector reference on this page. The housing is documented in [Toyota RM1022E, page D–43](https://www.2jzgarage.com/wp-content/uploads/Supra/Workshop_Manual/Wire%20Harness%20Repair.pdf#page=118). Order the housing and suitable terminals or a matching pigtail; check keying and pin numbering before wiring.

![R15 connector reference](docs/R15_Satnav_Controller.png)

| R15 — controller-side mating face (6 pins, two rows of three) | R15 — connected wiring harness (wire-entry side) |
|---|---|
| <img src="docs/R15_Wired_Connector_Mating_Face.jpg" alt="Six-pin R15 socket on the wired navigation controller" width="300"> | <img src="docs/R15_Wired_Connector_Connected_Harness.jpg" alt="R15 wiring harness plugged into the wired navigation controller" width="300"> |

Use the connector reference and pin numbers below to identify terminals. The two photographs show opposite sides of the connection; do not infer terminal numbering from wire colours alone.

| Pin | OEM wire colour | Signal | Connection / function |
|---:|---|---|---|
| 1 | Orange (shielded) | RE / TX DATA | ~5 V logic, NEC2 output; condition for 3.3 V GPIO |
| 2 | Green | ILL+ | +12 V illumination supply (optional for bench decoding) |
| 3 | Grey | ACC | Switched +12 V supply to controller |
| 4 | Shield / black | SGND | Signal ground / shield; left unconnected in the tested setup |
| 5 | Green-white | ILL− | Illumination return; not a negative 12 V rail |
| 6 | Brown | GND | Common device ground; connect to power-supply negative and MCU GND |

Confirm the connector orientation, wire colours and pin numbers against your own vehicle/controller before applying power. The illustration is a connector reference, not a universal harness guarantee. ACC and ILL are automotive supply lines, **never GPIO inputs**. Do not treat ground as a negative voltage rail. For bench testing, use a fused/current-limited regulated 12 V supply. Power the MCU separately; share the common ground. Leave illumination and SGND unconnected for initial testing unless your harness documentation requires otherwise.

### Default MCU input pins (single input)

| Platform | Default input | Ground |
|---|---|---|
| Arduino UNO / Nano classic / Mega 2560 (AVR) | D2 | GND |
| ESP32 / ESP32-C3 / ESP32-S3 | GPIO4 | GND |
| Raspberry Pi Pico / Pico 2 | GP4 (physical pin 6) | physical pin 8 or 38 |
| RP2040 Zero / RP2350 Zero | GP4 | GND (consult board pinout) |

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


## Wireless infrared remote and docking base (bench-tested)

The Lexus IS200/IS300/Toyota Altezza infrared navigation remote has now been tested with this library. It uses extended NEC2 at the same address (`0x4480`) as the wired version; most button commands match, with the differences below. Bench observations on the IR version establish the following:

- The docking base is powered by **12 V**, just like the fixed (wired) navigation controller.
- The base outputs a digital NEC2 signal; approximately **5 V at idle** is a preliminary observation. The actual high/low levels during transmission remain to be verified with an oscilloscope.
- Command reception through the base works only when the remote is seated in its docking cradle. The remote's backlighting also operates only while it is docked.
- When the remote is removed from its cradle, a separate IR receiver located at the upper-right corner of the original navigation screen (as viewed when facing the screen) receives its commands.
- The remote has two IR emitters: one pointing forwards towards the screen, and another pointing downwards towards the docking base.

**See the [complete comparison by button name](#button-map-wired-and-ir-controllers) below.**

IR DISP sends `80 44 CD 32` (raw `0x32CD4480`): nine valid captured frames, including eight NEC2 full-frame repeats at 107.464–107.487 ms intervals. The 14 actual IR controls are MENU, all eight joystick directions, ENTER, PLUS, MINUS, POS and DISP. DEST, BACK, OFF and INFO are wired-only controls; their codes are not mapped by the IR profile. A second DISP capture (#189–196) confirmed seven full-frame repeats at 107.463–107.494 ms. Select the correct profile manually because both units share the same NEC address. The matching wired DISP button sends `0xD2`. Full electrical verification remains pending.

### D45 connector — infrared docking base (Toyota 86825-53010)

**Harness-side connector housing (Toyota OEM): `90980-11909`**. This is the five-position female, non-waterproof housing identified by the maintainer for the IR receiver connector (D45/W in the Altezza reference used here; do not confuse it with the six-position wired R8 in EWD452E). Toyota's [Wire Harness Repair Manual RM1022E, page D–40](https://svkworks.com/resources/Toyota%20Connectors.pdf#page=115) documents the housing shape. This part number is for the housing, not the complete docking base or a pre-wired harness. Compare the latch/keying and terminal layout before ordering; connector designations and fitment vary by model year and market.

| D45 — docking base socket (5 pins, single row) | D45 — connected aftermarket pigtail (wire-entry side) |
|---|---|
| <img src="docs/IR_D45_Docking_Base_Mating_Face.jpg" alt="Five-pin D45 socket on the IR docking base" width="300"> | <img src="docs/IR_D45_Docking_Base_Connector.jpg" alt="D45 docking base with aftermarket pigtail connected" width="300"> |

The connected-pigtail photograph shows the Toyota Altezza IR receiver/docking base (Toyota **86825-53010**, reference **CY-HS4851A**) with an aftermarket replacement pigtail. The five-position connector matches the D45/W connector documented for the early Altezza navigation system. The pin assignments below are taken from the wiring/service reference; the replacement pigtail colours are specific to the pictured harness and may differ on other assemblies.

| Pin | Replacement wire colour (pictured) | OEM wire colour | Function |
|---:|---|---|---|
| 1 | Black | Brown | GND — common ground / supply negative |
| 2 | Not populated | Not specified (signal return/shield) | TX− / signal ground — unused on the pictured short bench harness |
| 3 | White | Orange | TX+ — NEC2 data output (approximately 5 V at idle, preliminary) |
| 4 | Green | Green | ILL+ — +12 V illumination supply |
| 5 | Red | Grey | ACC — switched +12 V supply |

**Orientation:** the connected-pigtail photograph is taken from the wire-entry side of the plugged-in pigtail, with the latch above the terminals. From left to right the positions are `5 4 3 2 1` (red, green, white, empty, black). Viewed from the mating face of the unplugged pigtail with the latch above, the order is `1 2 3 4 5`. Verify pin 1 by continuity to the base ground with power disconnected; do not rely on aftermarket wire colours alone.

For a short local connection to an RP2040/RP2350 or other MCU, the pictured harness leaves TX− disconnected and uses the common GND reference. Keep DATA and GND close together and verify the actual signal voltage. Use the level adaptation described below (D45 pin 3, not R15 pin 1) and a current-limited 12 V supply on ACC. Never connect ILL+ or ACC to a GPIO. For permanent automotive installation, use suitable transient protection and signal conditioning.

Reference: *Toyota Altezza 1998–2005: service and repair manual*, Legion-Avtodata (Moscow, 2006), [printed pages 273–274](https://altezza-book.ru/Altezza.pdf#page=272), [D45/W connector and early navigation wiring, printed pages 298–299](https://altezza-book.ru/Altezza.pdf#page=297). The pinout is manual-derived and the connector/pigtail matches the pictured unit; verify electrical operation on your own hardware before applying power. IR decoding and the 14-control map are bench-tested; electrical verification remains pending.


### Service manual diagrams and terminal checks (English)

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

Example: MENU transmits `80 44 CE 31` in wire order, represented as `0x31CE4480` by the decoder. A first full frame alone is indistinguishable from NEC; successive identical full frames establish NEC2 behaviour. Button changes produce a new command even when they occur without releasing the joystick. No distinct release frame was observed; the easy API infers release and held states from valid frame timing. The low-level decoder continues to expose the raw frame type.


## Advanced NEC/NEC2 API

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

`read` and `readLexus` consume the same queue; use one of them. `Frame` contains `kind`, `start_us`, `delta_us`, `raw`, `address`, `command`, `inverse`, `extended`, `valid`. Calls belong in setup/loop, not ISR or concurrent tasks. The low-level API uses one input. Do not mix the low-level capture API and the two-instance easy API in one sketch. A held button repeats on the wire; the library does not synthesise RELEASE events. If a direction changes, process the new valid command rather than relying solely on a repeat flag.

## Button map (wired and IR controllers)

All commands use extended address `0x4480`. Wired: 18 controls; IR: 14 controls.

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

Holding MAP for ~9.26 s produced 87 identical `CF` frames; **no separate VOICE command observed**. A receiver may interpret a long press as Voice; this remains application behaviour, not a verified additional command. Full inverse bytes and sample-frame references are in [BUTTON_MAP.md](extras/BUTTON_MAP.md).


## Build and verification

- **95/95 builds passed** on seven targets: Arduino UNO, Nano, Mega 2560, Raspberry Pi Pico, Pico 2, Waveshare RP2040 Zero and Waveshare RP2350 Zero. 81 application builds plus 14 equivalent size benchmarks; 125 precompiled HEX/BIN/UF2 files. All 15 examples compiled for UNO; eleven selected examples compiled for each other board.
- **19/19 host test executions passed**, including legacy header compatibility, mixed profiles, simultaneous independent inputs, timing, aliases, RAW, events, overflow, inverted inputs and timestamp rollover. ESP32 conditional branches exercised using host-only API stubs.
- **Real UNO memory comparison** (identical typed-query benchmark sketches): Lite saves 310 bytes global RAM (43.4%) and 1,472 bytes flash (23.4%). TwoRemotes Complete uses 1,482/2,048 B global RAM; LiteTwoRemotes uses 970/2,048 B, leaving 1,078 B for stack/locals. These two examples include different reporting code; use the identical benchmark below for the matched comparison.
- ESP32/C3/S3 source support retained; actual board-core builds still pending (toolchain not installed, host stub tests are not hardware/toolchain validation). New physical bench validation remains pending. Existing wired/IR regional button evidence remains unchanged.

### Measured Complete vs Lite footprint

Identical sketches in [extras/benchmarks](extras/benchmarks/), differing only by the remote class. Figures include Arduino core and global variables, not stack peak. They are measured at compile/link time, not estimated.

| Board | Complete flash | Lite flash | Complete global RAM | Lite global RAM | RAM saved |
|---|---:|---:|---:|---:|---:|
| uno | 6,284 B | 4,812 B | 715 B | 405 B | 310 B |
| nano | 6,284 B | 4,812 B | 715 B | 405 B | 310 B |
| mega2560 | 7,844 B | 6,298 B | 727 B | 417 B | 310 B |
| pico | 59,012 B | 57,772 B | 10,128 B | 9,844 B | 284 B |
| pico2 | 55,872 B | 54,728 B | 10,896 B | 10,612 B | 284 B |
| rp2040_zero | 59,012 B | 57,780 B | 10,128 B | 9,844 B | 284 B |
| rp2350_zero | 55,880 B | 54,728 B | 10,896 B | 10,612 B | 284 B |


[Build report](extras/BUILD_RESULTS.txt) · [Test results](extras/TEST_RESULTS.txt) · [Current firmware](extras/compiled-v0.4.0-alpha/) · [SHA-256 checksums](extras/FIRMWARE_SHA256SUMS.txt) · [Changelog](CHANGELOG.md). Historical precompiled folders retain older releases.

## About AE&D

[Anyzun Electronics & Development](https://www.aend-tech.com) — independent automotive electronics and protocol research. This project is not affiliated with Toyota or Lexus. The original controller can be reused in custom projects without relying on the obsolete navigation system. The previous UART implementation is retained in the [OLD-Version](https://github.com/anyzunstudios/Arduino-LexusXE10NavigationRemoteLibrary/tree/OLD-Version) branch for historical reference.

