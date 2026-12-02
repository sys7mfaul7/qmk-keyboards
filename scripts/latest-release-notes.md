Latest firmware from `main`. Each half has its own UF2 (`EE_HANDS`).

- QMK (no Vial): `lulu_qmk_oled_ssd1306_left.uf2` / `_right.uf2`
- Vial + OLED: `lulu_vial_oled_ssd1306_left.uf2` / `_right.uf2` (what the Lulu is running)

Copy the **left** UF2 to the left half and the **right** UF2 to the right half.
Double-tap reset until the `RPI-RP2` drive appears. Never plug or unplug the TRRS cable while USB is connected.

The compiled `keymap.c` defaults may differ from `layouts/lulu/*.vil`. Load the `.vil` in Vial with File → Load to match the live layout.

Keebio Iris Rev. 6b (Vial, Lulu layout, 8 layers): `keebio_iris_rev6b_vial_shawn_lulu.hex`. ATmega32U4 / Atmel DFU, same file for both halves. Build only: nothing here flashes a keyboard. See `keyboards/keebio/iris/README.md` for the manual flashing steps.
