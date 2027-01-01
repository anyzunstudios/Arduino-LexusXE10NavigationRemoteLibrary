# Lexus XE10 navigation remote — verified button map

Bench capture on Raspberry Pi Pico 2, 2026-12-30. Extended NEC2, address 0x4480, bytes 80 44 CMD ~CMD; low pulses around 558 µs, full repeats every 107.646 ms. All listed buttons were physically pressed and matched to live serial output. MAP held for 9.26 s yielded 87 identical CF frames; no distinct VOICE command observed. Voice may be interpreted by the receiving application; no long-press action invented here.

| Button | Command | Inverse | Wire bytes | Sample frames |
|---|---|---|---|---|
| MENU | 0xCE | 0x31 | 80 44 CE 31 | 250–260 |
| MAP | 0xCF | 0x30 | 80 44 CF 30 | 261–262 |
| DESTINATION | 0xCB | 0x34 | 80 44 CB 34 | 263–265 |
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
| DISPLAY | 0xD2 | 0x2D | 80 44 D2 2D | 458–469 |
| INFO | 0x94 | 0x6B | 80 44 94 6B | 470–483 |

## Wireless IR remote profile (bench observations, 2027-01-01)

The IR controller also uses extended NEC2 at address `0x4480`. Most commands match the wired controller, as reported during the physical bench test. Select the IR profile explicitly: the shared address cannot distinguish the two models.

| Command | Wired function | IR function |
|---|---|---|
| `0xCF` | MAP | POS |
| `0xD0` | PLUS | MINUS |
| `0xD1` | MINUS | PLUS |
| `0xCD` | Unknown | DISP |
| `0xD2` | DISPLAY | Unknown / not confirmed |

DISP capture: `80 44 CD 32` on the wire, raw `0x32CD4480`, one initial full frame and eight full-frame repeats (all valid); 107.464–107.487 ms between repeats, mean 107.475 ms. The IR profile shares the other wired labels provisionally, pending a complete item-by-item comparison. It does not interpret `D2` as an IR button without evidence.
