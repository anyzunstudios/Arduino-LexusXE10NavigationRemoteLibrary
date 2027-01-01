# Lexus XE10 navigation remote — verified button map

## Quick comparison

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

## Wired capture evidence

Bench capture on Raspberry Pi Pico 2, 2026-12-30. Extended NEC2, address 0x4480, bytes 80 44 CMD ~CMD; low pulses around 558 µs, full repeats every 107.646 ms. All listed buttons were physically pressed and matched to live serial output. MAP held for 9.26 s yielded 87 identical CF frames; no distinct VOICE command observed. Voice may be interpreted by the receiving application; no long-press action invented here.

| Button | Command | Inverse | Wire bytes | Sample frames |
|---|---|---|---|---|
| MENU | 0xCE | 0x31 | 80 44 CE 31 | 250–260 |
| MAP | 0xCF | 0x30 | 80 44 CF 30 | 261–262 |
| DEST | 0xCB | 0x34 | 80 44 CB 34 | 263–265 |
| UP | 0xC0 | 0x3F | 80 44 C0 3F | 266–267 |
| RIGHT | 0xC2 | 0x3D | 80 44 C2 3D | 268–270 |
| DOWN | 0xC1 | 0x3E | 80 44 C1 3E | 271–278 |
| LEFT | 0xC3 | 0x3C | 80 44 C3 3C | 279–281 |
| UP_RIGHT | 0xC4 | 0x3B | 80 44 C4 3B | 282–304 |
| UP_LEFT | 0xC6 | 0x39 | 80 44 C6 39 | 305–320 |
| DOWN_RIGHT | 0xC5 | 0x3A | 80 44 C5 3A | 321–339 |
| DOWN_LEFT | 0xC7 | 0x38 | 80 44 C7 38 | 340–360 |
| ENTER | 0xC8 | 0x37 | 80 44 C8 37 | 415–426 |
| PLUS | 0xD0 | 0x2F | 80 44 D0 2F | 427–430 |
| MINUS | 0xD1 | 0x2E | 80 44 D1 2E | 431–436 |
| BACK | 0xCC | 0x33 | 80 44 CC 33 | 437–448 |
| OFF | 0x89 | 0x76 | 80 44 89 76 | 449–457 |
| DISP | 0xD2 | 0x2D | 80 44 D2 2D | 458–469 |
| INFO | 0x94 | 0x6B | 80 44 94 6B | 470–483 |

## Wireless IR remote profile (physical button inventory confirmed, 2027-01-01)

Remote units from the US, EU and JP markets were verified in bench testing, as reported by the project maintainer; exact model/market combinations are not catalogued. At the 2027-01-01 follow-up bench test, the maintainer confirmed the Japanese units use the same commands, with regional labels differing: Japanese wired TV is `0x89` (EU/US OFF). Japanese DETAIL is `0xD0` on both controllers and WIDE is `0xD1` on both; the physical PLUS/MINUS correspondence differs by profile. The IR controller also uses extended NEC2 at address `0x4480`. The user confirmed the following 14 actual physical controls. The wired map above retains all 18 controls. Select the IR profile explicitly: the shared address cannot distinguish the two models.

| Button (IR) | Command | Inverse | Wire bytes |
|---|---|---|---|
| MENU | 0xCE | 0x31 | 80 44 CE 31 |
| UP | 0xC0 | 0x3F | 80 44 C0 3F |
| DOWN | 0xC1 | 0x3E | 80 44 C1 3E |
| RIGHT | 0xC2 | 0x3D | 80 44 C2 3D |
| LEFT | 0xC3 | 0x3C | 80 44 C3 3C |
| UP_RIGHT | 0xC4 | 0x3B | 80 44 C4 3B |
| DOWN_RIGHT | 0xC5 | 0x3A | 80 44 C5 3A |
| UP_LEFT | 0xC6 | 0x39 | 80 44 C6 39 |
| DOWN_LEFT | 0xC7 | 0x38 | 80 44 C7 38 |
| ENTER | 0xC8 | 0x37 | 80 44 C8 37 |
| PLUS | 0xD1 | 0x2E | 80 44 D1 2E |
| MINUS | 0xD0 | 0x2F | 80 44 D0 2F |
| POS | 0xCF | 0x30 | 80 44 CF 30 |
| DISP | 0xCD | 0x32 | 80 44 CD 32 |

The IR remote does not have the wired-only DEST (CB), BACK (CC), OFF (89), INFO (94), or the wired DISP command D2. Those codes are treated as unknown under the IR profile. DEST is the physical wired-only label; DESTINATION remains a legacy API alias. The printed name is DISP on both handsets; the public Display/DISP aliases refer to the profile's respective command. Raw diagnostics still expose valid NEC frames, even if not assigned to a physical IR control.

DISP evidence, first capture (#85–93): one initial full frame and eight full-frame repeats (all valid), intervals 107.464–107.487 ms. Second capture (#189–196): one initial full frame and seven full-frame repeats, all valid, intervals 107.463–107.494 ms. Address 4480, raw 32CD4480, command CD, inverse 32. The button-label UNKNOWN shown in the historical diagnostics was from a previous/wired-only library, not a bad frame. The electrical waveform levels of the IR base remain to be verified.
