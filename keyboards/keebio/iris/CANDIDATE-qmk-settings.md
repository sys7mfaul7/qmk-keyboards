# Candidate: Vial QMK Settings + solid cyan (Iris Rev. 6b)

Test-build only. This branch is not on `main`. Nothing here flashes a keyboard.

## Current candidate: 5 layers (0–4), boot on outer thumbs, macros off

Shawn dropped layers 5–7 (game, game nav, RGB/system). This candidate keeps Vial QMK Settings, NKRO on by default, mouse keys (layer 3), solid cyan as the default RGB mode, underglow off, encoders off, and the old-QMK tap defaults (TT 200, QT 200, no permissive/retro/flow/chordal).

### EEPROM (1024 bytes)

| Item | Bytes |
|---|---|
| eeconfig (core + RGB matrix state) | 37 |
| VIA header (magic + layout options) | 4 |
| Dynamic keymap, 5 layers × 10×6 × 2 | 600 |
| Vial QMK Settings (`qmk_settings_t`) | 40 |
| Encoders / tap dance / combos / overrides | 0 (disabled) |
| Vial macros (`DYNAMIC_KEYMAP_MACRO_COUNT` / `DYNAMIC_KEYMAP_MACRO_EEPROM_SIZE`) | **0** |
| **Total used** | **681** |
| **Unused leftover** | **343** |

Macros are disabled because they are unused. Setting the count and EEPROM size to 0 also saved flash (see below). The leftover EEPROM is simply unused.

### Flash (28672-byte Atmel DFU limit)

Local avr-gcc 14.2, LTO, underglow unpainted, `MAGIC` / Space Cadet / Grave Esc off (NK_TOGG handled in `keymap.c`):

| Build | Size | Result |
|---|---|---|
| 5 layers + Settings + NKRO + mouse, macros on, solid cyan only (previous candidate) | 28594 (78 free) | previous |
| same, `DYNAMIC_KEYMAP_MACRO_COUNT` / `MACRO_EEPROM_SIZE` 0, solid cyan only | 27038 (1634 free) | macros saved **1556 bytes** |
| plus Breathing + Cycle all + Cycle left/right | 27366 (1306 free) | |
| plus Typing heatmap | 28054 (618 free) | |
| plus Digital rain | 28916 (244 over) local gcc 14; 28486 (186 free) CI gcc 15 | previous |
| plus force Num Lock on (one-shot, no RGB change) | 29100 (428 over) local gcc 14; **28660 (12 free)** CI gcc 15 | **this candidate** |
| plus Solid reactive (all six preferred) | 29556 (884 over) | does not fit |
| Breathing + cycles + Digital rain (no heatmap) | 28188 (484 free) | |
| Breathing + cycles + Solid reactive (no framebuffer) | 28120 (552 free) | |

The official hex is the CI gcc 15 build. Solid reactive is omitted so heatmap and digital rain can stay (they were higher on the preferred list). Default RGB mode remains solid cyan (HSV 128, 255, 120). No RGB effect was trimmed for the Num Lock change: it fit with 12 bytes to spare (174 bytes on CI gcc 15).

### Force Num Lock on

Once per boot or USB resume, the USB-connected half turns Num Lock on if the host has it off. After the first host LED report (plus a 200 ms settle), or 1500 ms if the host never sends a report, it taps `KC_NUM` if `host_keyboard_led_state().num_lock` is off. A one-shot flag prevents further taps, so the user can still turn Num Lock off. USB resume re-arms it (a new host, or the same host after sleep). The 6b does not enable `DEFERRED_EXEC`; a timer in `housekeeping_task_user` does the deferred check.

CI hex: `keebio_iris_rev6b_vial_shawn_lulu.hex` (run 46804081021, commit cf885f4), 28660/28672 (12 free), SHA256 `5deb8b722361bcc536c22f36171f0c0029addce279c2d61056be21b1cc6697dc`.

### Keys changed versus the live 8-layer Lulu map

Layers 0–4 otherwise match the Lulu `.vil` (Iris still omits the extra thumbs at 4,1 and 9,1). Each of layers 1 and 2 only changes keys on its own half, plus the boot thumb on that half.

The Iris 3-key thumb clusters are LAYOUT's last six keys: matrix **(4,2) left outer**, (4,3) left shift, (4,4) left Space; (9,4) right Backspace, (9,3) right shift, **(9,2) right outer**. Those outer keys are `KC_LALT` / `KC_RALT` on the base layer. (Lulu's further-out thumbs at 4,1 / 9,1 are LGUI/RGUI and do not exist on the Iris.)

On the previous 5-layer candidate, L1/L2 thumbs at those Alt positions were `KC_TRNS` (`_______`), passing through to base Alt. The live 8-layer Lulu map is the same (`_______`).

| Location | Live 8-layer Lulu map | Now |
|---|---|---|
| L1 top-left (0,0) | `MO(7)` | `LSFT(KC_MINS)` (underscore, `S(KC_MINS)`) |
| L2 top-left (0,0) | `TG(7)` | `KC_TRNS` (passes through to base **`KC_MINS`**, minus/hyphen) |
| L2 top-right outer (5,0) | `TG(7)` | `LSFT(KC_EQL)` (plus, `S(KC_EQL)`) |
| L1 left-outer thumb (4,2), base `KC_LALT` | `KC_TRNS` | **`QK_BOOT`** (hold Space into L1, then left Alt) |
| L2 right-outer thumb (9,2), base `KC_RALT` | `KC_TRNS` | **`QK_BOOT`** (hold Backspace into L2, then right Alt) |
| L3 top-left (0,0) | `DF(5)` | `KC_NO` (no game layer) |

Layer 3 mouse keycodes are live. Boot is independently reachable from each half.

## Earlier findings: 8 and 7 layers

**8 layers + QMK Settings cannot fit EEPROM**, even with a 0-byte macro buffer: 41 + 960 + 40 = **1041**, 17 bytes over.

With **7 layers**: 41 + 840 + 40 = **921**, leaving **103 bytes** for macros (or 0 if macros are disabled).

Flash, local avr-gcc 14.2, LTO, solid color only, underglow unpainted, macros still at the default leftover size:

| Build | Size | Result |
|---|---|---|
| 8 layers + QMK Settings + NKRO + mouse keys | 29792 (1120 over) | does not fit |
| 8 layers + QMK Settings + NKRO, no mouse keys | 28064 (608 free) | flash fits, EEPROM does not |
| 7 layers + QMK Settings + NKRO + mouse keys | 29660 (988 over) | does not fit |
| 7 layers + QMK Settings + NKRO, no mouse keys | 27932 (740 free) local gcc 14; 27356 (1316 free) CI gcc 15 | earlier 7-layer candidate (mouse keys inert) |
| 7 layers + QMK Settings, no NKRO, no mouse keys | 27568 (1104 free) | NKRO costs **364 bytes** |

QMK Settings also pulls in Auto Shift (vial-qmk forces `AUTO_SHIFT_ENABLE`). Turning Auto Shift off does not link. Combos, tap dance and key overrides are already off.

Earlier candidate hexes are left in place and were not overwritten.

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

This candidate matches the old native QMK defaults. They are applied on first boot (and on a one-time theme-magic bump). Vial's own QMK Settings "Reset" button lands on the same values (because `TAPPING_TERM` is 200). You can still change them live in Vial after flashing.

## NKRO

`NKRO_ENABLE = yes` and `NKRO_DEFAULT_ON true` (not `FORCE_NKRO`). Cost on the Iris: **364 bytes** of flash. `NK_TOGG` / `NK_ON` / `NK_OFF` still work (handled in `keymap.c` because `MAGIC_ENABLE` is off to fit mouse keys). The Lulu Vial keymap (`shawn_iris_vial`) already defaults NKRO on (theme magic `MTR2`) and is unchanged by this Iris revision.

## Artifacts

### Iris 5-layer (current candidate; official file is the CI hex)

CI run [46800224010](https://github.com/sys7mfaul7/qmk-keyboards/actions/runs/46800224010) on branch `iris-rev6b-qmk-settings-cyan` (commit `8ef5d11`) succeeded. The release job was skipped because this is not `main`. Nothing here has been flashed.

- File: `keebio_iris_rev6b_vial_cyan_qmksettings_5layer.hex` (same file for both halves; handedness is on the PCB).
- CI avr-gcc 15: **28486/28672 (186 bytes free)**, sha256 `62e11f9aa4641cf03e5f2e035174d460c1e9401498726064d73d15e4cfa449d2`.
- Local avr-gcc 14.2 is 28916/28672 (244 over) with the same sources, so the official file is the CI hex.
- The current shipped 8-layer firmware `keebio_iris_rev6b_vial_shawn_lulu.hex` is left in place and must not be overwritten.
- The previous 7-layer candidate hex is also left in place.

### Lulu (NKRO on by default; unchanged)

- `lulu_vial_oled_ssd1306_left_nkro.uf2` — sha256 `4bf99b897f2660583363ee76df30ed53633becbd1397fe3a98675c8ebe3a49bb`
- `lulu_vial_oled_ssd1306_right_nkro.uf2` — sha256 `07aa4c82b3a2083f40921f51eda12bbdb91b0b04601c5938ac43134d1986075f`
- These `_nkro` names do not replace the current live files. Never plug or unplug TRRS while USB is connected.
