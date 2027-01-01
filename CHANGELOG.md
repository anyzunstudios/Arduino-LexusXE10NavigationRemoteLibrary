# Changelog

## v0.4.0-alpha
- Introduce Complete (existing LexusRemote) and Lite (LexusRemoteLite) profiles in a single library, sharing the capture slots, NEC2 parser, button mapping and compact state engine.
- Typed one-byte RemoteButton IDs, LastButton, getPressed/getHeld/getReleased/getJustPressed/getJustHeld and isPressed/isHeld/isReleased/isJustPressed/isJustHeld.
- Complete adds name-based queries and Button snapshots; existing named state properties, aliases, timing, raw data and legacy NEC API remain compatible. Lite supports direct switch-case constants such as case Remote.MINUS.
- Add CompleteQueries, LiteSwitch, LiteTwoRemotes and MixedProfiles examples, mixed-profile regressions and equivalent RAM/flash benchmark sketches.
- Document profiles and APIs in English. Preserve hardware pinouts, regional photographs, manual images and previous firmware folders.

## v0.3.2-alpha
- Bench confirmation: Japanese-market units transmit the same commands as their EU/US equivalents; only the physical labels differ. Wired TV=OFF (0x89).
- Add Japanese-label English aliases: TV, CURRENT_POSITION, CONFIRM, RETURN, INFORMATION, SCREEN, PICTURE_QUALITY_OFF, DETAIL and WIDE. DETAIL/WIDE follow the physical profile's zoom controls; original PLUS/MINUS names and canonical serial output remain unchanged.
- Add the JapaneseAliases example and side-by-side Japanese-label button table, with regional photos retained.

## v0.3.1-alpha
- Confirm the IR remote's 14 physical controls: MENU, eight joystick directions, ENTER, PLUS, MINUS, POS and DISP. Restrict its map; DEST (previously printed DESTINATION), BACK, OFF, INFO and wired DISP opcode D2 are not IR inputs.
- Keep the 18-button wired command map and all public object members unchanged; correct printed names from DISPLAY to DISP on both controllers and DESTINATION to DEST on wired; retain DESTINATION as a compatibility alias. Unknown IR frames remain available through raw diagnostics.
- Record a second measured DISP capture (CD, inverse 32), add profile/count regression tests, clarify replacing older installed Arduino library copies.

## v0.3.0-alpha
- Add `LexusRemote` object API: two independently captured wired/IR inputs, typed profile constants, named button states and one-update events.
- Configurable press, held and release thresholds (defaults 0 / 400 / 180 ms); never promote held from a timer alone.
- Profile-specific maps with MAP/POS and Display/DISP aliases (Arduino reserves DISPLAY); joystick axes, last button name, any-button events, raw address/command/frame snapshots.
- Add beginner, dual remote, timing, joystick, LED, raw data and all-functions examples.
- Keep existing `nec::` API and diagnostics unchanged; add portable tests and English user manual.

## v0.2.1-alpha
- Add explicit `nec::RemoteProfile::Wired` and `nec::RemoteProfile::IR` mappings; original APIs remain wired by default.
- IR: CF=POS, D0=MINUS, D1=PLUS, CD=DISP. D2 remains verified only for the wired controller.
- Select the profile at compile time or send `i` / `w` to the named decoder's serial monitor. Generic NEC/NEC2 capture is unchanged.
- Add IR DISP repeat and profile regression tests; preserve manual images and previous wired evidence.

## v0.2.0-alpha
- Update both example startup banners to the new project name; rebuild and verify all 18 example firmwares across nine targets.
- Project and Arduino library renamed to **Arduino Lexus XE10 Navigation Remote Library**; public header `LexusXE10NavigationRemote.h`, with `AEandD_NEC2.h` retained for backward compatibility. Decoder API and behaviour unchanged.
- Arduino ZIP-installable library; generic and Lexus example sketches.
- Public begin/read/readLexus/buttonName/isRepeat/takeDropped/end API.
- Portable CHANGE-interrupt capture for Arduino AVR, ESP32 and RP2040/RP2350.
- AVR default D2, other platforms GPIO4; configurable pin and polarity.
- AVR-sized ring and flash-resident diagnostic text; ESP32 critical sections.
- Preserve the original tested NEC parser and 18-command Lexus map.
- Add quantized timing, all-button and timestamp rollover tests.
- Include board-specific binaries and build report.

## v0.1.1-alpha
- Original Pico 2 decoder with 18 verified Lexus button labels.
