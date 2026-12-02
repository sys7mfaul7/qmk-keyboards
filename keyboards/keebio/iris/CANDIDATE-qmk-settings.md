# Candidate: Vial QMK Settings + solid cyan (Iris Rev. 6b)

Test-build only. This branch is not on `main`. Nothing here flashes a keyboard.

## Does QMK Settings fit with 8 layers?

**No.** EEPROM is the hard limit, and flash is tight too.

ATmega32U4 EEPROM is 1024 bytes:

| Item | Bytes |
|---|---|
| eeconfig (core + RGB matrix state) | 37 |
| VIA header (magic + layout options) | 4 |
| Dynamic keymap, 8 layers × 10×6 × 2 | 960 |
| Vial QMK Settings (`qmk_settings_t`) | 40 |
| Encoders / tap dance / combos / overrides | 0 (disabled) |
| **Total before macros** | **1041** |

1041 > 1024, **17 bytes over**, even with a 0-byte macro buffer. There is no way to store 8 Vial layers and the 40-byte QMK Settings block on this chip.

With **7 layers**: 41 + 840 + 40 = **921**, leaving **103 bytes** for Vial macros (the stock vial-qmk 100-byte minimum is OK; the EEPROM-min patch is not required).

Flash (28672-byte Atmel DFU limit), local avr-gcc 14.2, LTO, solid color only, underglow unpainted:

| Build | Size | Result |
|---|---|---|
| 8 layers + QMK Settings + NKRO + mouse keys | 29792 (1120 over) | does not fit |
| 8 layers + QMK Settings + NKRO, no mouse keys | 28064 (608 free) | **flash fits, EEPROM does not** |
| 7 layers + QMK Settings + NKRO + mouse keys | 29660 (988 over) | does not fit |
| 7 layers + QMK Settings + NKRO, no mouse keys | **27932 (740 free)** local gcc 14; **27356 (1316 free)** CI gcc 15 | **this candidate** |
| 7 layers + QMK Settings, no NKRO, no mouse keys | 27568 (1104 free) | NKRO costs **364 bytes** |

QMK Settings also pulls in Auto Shift (vial-qmk forces `AUTO_SHIFT_ENABLE`). Turning Auto Shift off does not link. Combos, tap dance and key overrides are already off.

## What this candidate gives up

- **Layer 7** (RGB / system / boot). `MO(7)` / `TG(7)` become `QK_BOOT`. Game layers 5–6 and `DF(5)` / `DF(0)` are unchanged. Boot is on layer 1 top-left and both layer 2 top-outer keys.
- **Mouse keys.** Layer 3 still has the mouse keycodes in the map, but they are inert without `MOUSEKEY_ENABLE`.
- **Encoders** remain off (EEPROM).
- **RGB:** per-key solid cyan (HSV 128, 255, 120). Underglow LEDs are forced off (the case bottom is covered). The Vial lighting tab can still change hue/sat/val of the solid. `MTRX` / CYAN resets to solid cyan.
- **Macros:** about 103 bytes, enough for a very small macro only.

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

The old Iris keyboard JSON does not mention NKRO, but the Lulu native QMK build compiled with `NKRO_ENABLE` (and `NKRO_DEFAULT_ON` is false in QMK unless set). Shawn asked for NKRO **on by default** on the Iris candidate and the Lulu Vial build. This uses `NKRO_ENABLE = yes` and `NKRO_DEFAULT_ON true` (not `FORCE_NKRO`), so `NK_TOGG` / `NK_ON` / `NK_OFF` still work. Cost on the Iris: **364 bytes** of flash.

The Lulu Vial keymap (`shawn_iris_vial`) gets the same default. Theme magic is bumped `MTR1` → `MTR2` so an already-flashed Lulu will turn NKRO on once at first boot of this UF2 (and re-apply the Matrix-green theme once). After that, a manual NK_TOGG is kept.

## Artifacts

CI run [46794316436](https://github.com/sys7mfaul7/qmk-keyboards/actions/runs/46794316436) on branch `iris-rev6b-qmk-settings-cyan` (commit `cd3e923`) succeeded. The release job was skipped because this is not `main`. Nothing here has been flashed.

### Iris (official candidate is the CI hex)

- File: `keebio_iris_rev6b_vial_cyan_qmksettings_7layer.hex` (same file for both halves; handedness is on the PCB).
- CI avr-gcc 15: **27356/28672 (1316 bytes free)**, sha256 `598254e4c079da9ce3045eded146c1d11559eb37a081b64a2b840f7c85174cf8`.
- Local avr-gcc 14.2 probe (size reference only): 27932/28672 (740 free), sha256 `dede6fc549d43e40ea1c9695e1e14a4f9f25ae9c40afb2a2a51a013ac5bafde0`.
- The current shipped 8-layer firmware `keebio_iris_rev6b_vial_shawn_lulu.hex` is left in place and must not be overwritten.

### Lulu (NKRO on by default)

- `lulu_vial_oled_ssd1306_left_nkro.uf2` — 149504 bytes, sha256 `4bf99b897f2660583363ee76df30ed53633becbd1397fe3a98675c8ebe3a49bb`
- `lulu_vial_oled_ssd1306_right_nkro.uf2` — 149504 bytes, sha256 `07aa4c82b3a2083f40921f51eda12bbdb91b0b04601c5938ac43134d1986075f`
- Flash the left UF2 to the left half and the right UF2 to the right half. Never plug or unplug TRRS while USB is connected.
- These `_nkro` names do not replace the current live files `lulu_vial_oled_ssd1306_{left,right}.uf2`.
