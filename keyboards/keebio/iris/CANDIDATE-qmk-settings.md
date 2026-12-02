# Candidate: Vial QMK Settings + solid cyan (Iris Rev. 6b)

Test-build only. This branch is not on `main`. Nothing here flashes a keyboard.

## Current candidate: 5 layers (0–4)

Shawn chose to drop layers 5–7 (game, game nav, RGB/system). This candidate keeps Vial QMK Settings, NKRO on by default, mouse keys (layer 3), solid cyan only, underglow off, encoders off, and the old-QMK tap defaults (TT 200, QT 200, no permissive/retro/flow/chordal).

### EEPROM (1024 bytes)

| Item | Bytes |
|---|---|
| eeconfig (core + RGB matrix state) | 37 |
| VIA header (magic + layout options) | 4 |
| Dynamic keymap, 5 layers × 10×6 × 2 | 600 |
| Vial QMK Settings (`qmk_settings_t`) | 40 |
| Encoders / tap dance / combos / overrides | 0 (disabled) |
| **Total before macros** | **681** |
| **Vial macro buffer (leftover EEPROM)** | **343** |

The macro buffer is whatever EEPROM remains after the keymap and settings (`DYNAMIC_KEYMAP_MACRO_EEPROM_SIZE`). 343 bytes is well above the stock 100-byte minimum; no EEPROM patch is required. Encoders stay off so those 20 bytes stay in the macro pool.

### Flash (28672-byte Atmel DFU limit)

5 layers + QMK Settings + NKRO + mouse keys, solid cyan, underglow unpainted, LTO:

| Build | Size | Result |
|---|---|---|
| 5 layers, mouse keys on, default Space Cadet + Grave Esc + Magic | 29432 (760 over) | does not fit |
| plus `SPACE_CADET_ENABLE=no` and `GRAVE_ESC_ENABLE=no` (unused on this layout) | 29008 (336 over) | still over |
| plus `MAGIC_ENABLE=no`, with `NK_TOGG` / `NK_ON` / `NK_OFF` handled in `keymap.c` | **28594 (78 free)** local gcc 14.2 | **this candidate** |

CI avr-gcc 15: **27996/28672 (676 bytes free)**.

RGB stays solid cyan only; extra effects were not added. The leftover flash margin is too small to be worth it.

### Keys changed versus the live 8-layer Lulu map

Layers 0–4 are otherwise identical to the Lulu `.vil` (Iris still omits the two extra Lulu thumb keys at matrix 4,1 and 9,1).

| Location | Was | Now |
|---|---|---|
| Layer 1, top-left (matrix 0,0) | `MO(7)` | `QK_BOOT` |
| Layer 2, top-left (matrix 0,0) | `TG(7)` | `QK_BOOT` |
| Layer 2, top-right outer (matrix 5,0) | `TG(7)` | `QK_BOOT` |
| Layer 3, top-left (matrix 0,0) | `DF(5)` | `KC_NO` |
| Layers 5, 6, 7 | game, game nav, RGB/system | removed |

`DF(5)` is `KC_NO` because there is no game layer to switch to. Boot is on the three former layer-7 keys above. Layer 3 mouse keycodes are live (`MOUSEKEY_ENABLE=yes`).

Flash-only trims that do not change the requested layout or Settings tab: Space Cadet and Grave Escape handlers off (those keycodes are not on the map). The full Magic keycode set is off to fit mouse keys; `NK_TOGG` / `NK_ON` / `NK_OFF` still work via a small `keymap.c` hook. Vial's magic flags (including the NKRO bit) still work.

## Earlier findings: 8 and 7 layers

**8 layers + QMK Settings cannot fit EEPROM**, even with a 0-byte macro buffer: 41 + 960 + 40 = **1041**, 17 bytes over.

With **7 layers**: 41 + 840 + 40 = **921**, leaving **103 bytes** for macros.

Flash, local avr-gcc 14.2, LTO, solid color only, underglow unpainted:

| Build | Size | Result |
|---|---|---|
| 8 layers + QMK Settings + NKRO + mouse keys | 29792 (1120 over) | does not fit |
| 8 layers + QMK Settings + NKRO, no mouse keys | 28064 (608 free) | flash fits, EEPROM does not |
| 7 layers + QMK Settings + NKRO + mouse keys | 29660 (988 over) | does not fit |
| 7 layers + QMK Settings + NKRO, no mouse keys | 27932 (740 free) local gcc 14; 27356 (1316 free) CI gcc 15 | previous 7-layer candidate (mouse keys inert) |
| 7 layers + QMK Settings, no NKRO, no mouse keys | 27568 (1104 free) | NKRO costs **364 bytes** |

QMK Settings also pulls in Auto Shift (vial-qmk forces `AUTO_SHIFT_ENABLE`). Turning Auto Shift off does not link. Combos, tap dance and key overrides are already off.

The previous 7-layer candidate hex (`keebio_iris_rev6b_vial_cyan_qmksettings_7layer.hex`) is left in place as a reference and was not overwritten.

## Tap-hold defaults (why Space felt "sticky")

The old native QMK Iris firmware is the January 2025 Configurator export (`keebio_iris_rev6_20250131.hex`). There is no custom Iris `config.h` in `~/qmk_firmware` (only the stock `default` keymap). Keebio's `rev6` keyboard JSON also sets no tapping options. So that firmware used **stock QMK defaults**:

| Setting | Old native QMK Iris | Live Lulu Vial `.vil` (current main Iris hex) | This candidate |
|---|---|---|---|
| Tapping Term | 200 | 140 | **200** |
| Quick Tap | 200 (equals TT) | 100 | **200** |
| Permissive Hold | off | on | **off** |
| Hold on other key press | off | off | **off** |
| Retro Tapping | off | on | **off** |
| Flow Tap | off (unset) | 40 | **off (0)** |
| Chordal Hold | off | off | **off** |

The Lulu *compiled* QMK keymap (`shawn_iris`) also does not override any of these, so it too used TT 200. The 140 / Retro / Flow 40 values were introduced later in the Vial Settings tab and then compiled into the Iris Vial hex.

A shorter tapping term (140) makes `LT(1,Space)` turn into a layer hold unless the tap is quite short, so Space has to be pressed more deliberately. Retro Tapping also types a Space when you release a layer-hold with no other key. This candidate matches the old native QMK defaults. They are applied on first boot (and on a one-time theme-magic bump). Vial's own QMK Settings "Reset" button lands on the same values (because `TAPPING_TERM` is 200). You can still change them live in Vial after flashing.

## NKRO

This uses `NKRO_ENABLE = yes` and `NKRO_DEFAULT_ON true` (not `FORCE_NKRO`). Cost on the Iris: **364 bytes** of flash. `NK_TOGG` / `NK_ON` / `NK_OFF` still work (handled in `keymap.c` because `MAGIC_ENABLE` is off to fit mouse keys).

The Lulu Vial keymap (`shawn_iris_vial`) already defaults NKRO on (theme magic `MTR2`). That Lulu change is unchanged by this 5-layer Iris work.

## Artifacts

### Iris 5-layer (current candidate; official file is the CI hex)

CI run [46797458765](https://github.com/sys7mfaul7/qmk-keyboards/actions/runs/46797458765) on branch `iris-rev6b-qmk-settings-cyan` (commit `c4ed548`) succeeded. The release job was skipped because this is not `main`. Nothing here has been flashed.

- File: `keebio_iris_rev6b_vial_cyan_qmksettings_5layer.hex` (same file for both halves; handedness is on the PCB).
- CI avr-gcc 15: **27996/28672 (676 bytes free)**, sha256 `948ca673ca025b85b7f3e6653843d20b1756d29315676cfc19b1dab5cfa3e267`.
- Local avr-gcc 14.2 probe (size reference only): 28594/28672 (78 free), sha256 `8ee704ecc8bce1693172ad6bed09598d7bf8d0a30cf0d3d53043ca0e658ad003`.
- The current shipped 8-layer firmware `keebio_iris_rev6b_vial_shawn_lulu.hex` is left in place and must not be overwritten.

### Earlier 7-layer Iris candidate (mouse keys off)

- `keebio_iris_rev6b_vial_cyan_qmksettings_7layer.hex`
- CI avr-gcc 15: 27356/28672 (1316 free), sha256 `598254e4c079da9ce3045eded146c1d11559eb37a081b64a2b840f7c85174cf8`.

### Lulu (NKRO on by default; unchanged by this 5-layer Iris commit)

- `lulu_vial_oled_ssd1306_left_nkro.uf2` — sha256 `4bf99b897f2660583363ee76df30ed53633becbd1397fe3a98675c8ebe3a49bb`
- `lulu_vial_oled_ssd1306_right_nkro.uf2` — sha256 `07aa4c82b3a2083f40921f51eda12bbdb91b0b04601c5938ac43134d1986075f`
- These `_nkro` names do not replace the current live files `lulu_vial_oled_ssd1306_{left,right}.uf2`. Never plug or unplug TRRS while USB is connected.
