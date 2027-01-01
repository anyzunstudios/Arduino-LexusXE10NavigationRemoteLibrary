# Changelog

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
