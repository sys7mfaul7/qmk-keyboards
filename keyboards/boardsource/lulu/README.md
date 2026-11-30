# Boardsource Lulu (Shawn's keymap)

Socketed Lily58 / Lulu kit PCB with a Pro Micro-footprint RP2040 controller, treated as a Boardsource Blok (UF2 bootloader, USB 4273:7685 "Boardsource lulu").

- **QMK target:** `boardsource/lulu/avr`
- **Converter:** `CONVERT_TO=blok`
- **Keymaps:** `shawn_iris` (plain QMK) and `shawn_iris_vial` (Vial)
- **Split:** `EE_HANDS` — each half has its own UF2, with handedness written at boot (`-DINIT_EE_HANDS_LEFT` / `_RIGHT`)
- **OLED:** 4-pin I2C SSD1306, header labeled SDA SCL VCC GND, on D1 = GP16 and D0 = GP17 (I2C0). Both halves, rotated 270°. Left half runs the digital-rain UI (`shawn_oled.c`).
- **RGB:** 35 LEDs per half; underglow indices 0–5 (left) and 35–40 (right). Default effect is Matrix digital rain.
- **Vial:** `vialrgb`, encoder map, 8 layers. UID `E7A4AEE2 547560ED`.

## Current layout

The live layout (timings, layers, and Vial remaps) is [layouts/lulu/boardsource_lulu_20261129_smt.vil](../../../layouts/lulu/boardsource_lulu_20261129_smt.vil). That file is the source of truth. The compiled `keymap.c` defaults may differ; after flashing, load the `.vil` in Vial with **File → Load**.

## Flash

1. **Never plug or unplug the TRRS cable while USB is connected.**
2. Plug USB into one half, double-tap reset, wait for the `RPI-RP2` drive.
3. Copy the **left** UF2 to the left half, the **right** UF2 to the right half.
4. Repeat for the other half.

Firmware comes from the GitHub Actions artifacts or the `latest` release:

- Vial + OLED (on the board now): `lulu_vial_oled_ssd1306_{left,right}.uf2`
- Plain QMK + OLED: `lulu_qmk_oled_ssd1306_{left,right}.uf2`

Vial unlock (only for bootloader and a few sensitive commands): Unlock in Vial, then hold the two top-left keys on the left half until the bar fills.

## Upstream `rules.mk` fix

`keyboards/boardsource/lulu/avr/rules.mk` in both QMK and vial-qmk compiles `lib/oled.c` unconditionally. CI and local builds apply [patches/lulu-avr-rules.mk.patch](../../../patches/lulu-avr-rules.mk.patch) via `scripts/apply-lulu-avr-rules-patch.sh` so that file is only compiled when OLED is on. Without it, OLED-off builds fail, and CI will not match the firmware that was tested on this keyboard.
