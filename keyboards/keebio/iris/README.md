# Keebio Iris (my boards)

Layouts and keymaps for the Keebio Iris family. **Flashing is always done by hand** (see below); CI only builds files and never touches a keyboard.

| Board | Status |
|---|---|
| Iris **Rev. 6b** (black case, grey keys, no OLED, ATmega32U4, Atmel DFU) | Vial firmware built here: `keymaps/shawn_lulu_vial` |
| Iris Rev. 8, Iris LM-K Rev. 1, others | not added yet |

## Rev. 6b: `shawn_lulu_vial`

This branch also has a **candidate** firmware with Vial QMK Settings, solid cyan, underglow off, and NKRO on: see [CANDIDATE-qmk-settings.md](CANDIDATE-qmk-settings.md). It needs 7 layers and drops mouse keys. Not on `main`, and nothing flashes a keyboard automatically.

- **Target:** `keebio/iris/rev6` (vial-qmk calls it "Iris Rev. 6b", USB `CB10:6456`), keymap `shawn_lulu_vial`.
- **Layout:** identical to the live Boardsource Lulu layout (`layouts/lulu/*.vil`, same 10x6 matrix) except the Iris has 3 thumb keys per side instead of 4. The Lulu's extra outer thumb keys (matrix 4,1 and 9,1; LGUI/RGUI on the base layer, transparent or unused on every other layer) are dropped, nothing else moves. Left thumbs, outer to inner: `Alt`, `Shift`, `LT(1, Space)`. Right thumbs, inner to outer: `LT(2, Backspace)`, `Shift`, `Alt`. The inner pair above the thumbs is `Esc` (left) and `Enter` (right); both are `QK_BOOT` on layer 7. GUI is still on the home row via `LGUI_T(\)` and `RGUI_T(')`.
- **Layers:** 8 (all editable in Vial). `keymap_layers.inc` is generated from the Lulu `.vil` by `scripts/iris-vil-to-keymap.py`; do not hand-edit it.
- **Tap-hold (compiled in, the Vial QMK Settings tab does not fit):** Tapping Term 140, Quick Tap 100, Flow Tap 40, Permissive Hold on, Retro Tapping on, Chordal Hold off. Changing these means rebuilding.
- **RGB:** matrix green digital rain by default, same underglow layer tint as the Lulu. Effects kept: Solid color, Digital rain, Breathing, Cycle all, Cycle left/right, Typing heatmap (the board JSON enables 33; the rest do not fit).
- **Vial:** `vialrgb` lighting tab, custom key `MTRX` (reset RGB to Matrix green). Unlock: click Unlock in Vial, then hold the two top-left keys of the left half (matrix 0,0 and 0,1).
- **Handedness** comes from the PCB (pin D5). No `EE_HANDS`, so there is no left/right build or EEPROM step; the same hex goes on both halves.

### Layer map (identical to the Lulu; checked against the live Lulu `.vil`)

| Layer | Purpose | How it is reached (same keys on Lulu and Iris) |
|---|---|---|
| 0 | Base QWERTY | default |
| 1 | F1-F10 / numpad / symbols | hold left inner thumb `LT(1,Space)`; `MO(7)` on its top-left key |
| 2 | Nav / F1-F10 / clipboard / keypad `+ = -` | hold right inner thumb `LT(2,Backspace)`; `TG(7)` on both top outer keys; `MO(4)` on the right home-row `;` key |
| 3 | F11-F20 / mouse | on layer 1 hold the right inner thumb (`LT(3,Backspace)`), or on layer 2 hold the left inner thumb (`LT(3,Space)`); `DF(5)` on its top-left key |
| 4 | Volume / scroll | hold `MO(4)` from layer 2 (hold Backspace, then the right home-row `;` key) |
| 5 | Game (default layer) | `DF(5)` from layer 3; `DF(0)` on the left inner key (Esc position) returns |
| 6 | Game nav | hold `MO(6)` on the right home-row outer key of layer 5 |
| 7 | RGB / system / boot | `MO(7)` from layer 1, `TG(7)` from layer 2; `DF(0)` on both top outer keys; `QK_BOOT` on both inner keys |

There is no tri-layer logic: the Lulu keymap code has none (no `update_tri_layer` or `layer_state_set_user`), and Vial has no such setting.

### Size and trade-offs

- Flash: 26692 of 28672 bytes (93%, 1980 free) with CI's QMK toolchain (avr-gcc 15.2); 27148 (1524 free) with Debian's avr-gcc 14.2. Limit is 28672 (Atmel DFU bootloader reserves the rest).
- EEPROM (1024 bytes): 8 layers use 960 + 41 bytes of overhead, leaving **23 bytes for Vial macros** (effectively no macros). Stock vial-qmk refuses to build with under 100, so `patches/vial-qmk-macro-eeprom-min-size.patch` makes that check overridable (default unchanged). Encoders are disabled for the same reason (a 1-encoder map costs 32 bytes), so a rotary encoder, if fitted, is inactive. With 7 layers there would be about 140 bytes for macros and the encoder would still need to go.
- No QMK Settings tab, no tap dance, combos, key overrides, caps word or repeat key.

### Build

`CI` builds `keebio_iris_rev6b_vial_shawn_lulu.hex` (artifact `Firmware-Iris-rev6b`, and on `main` the `latest` release). Locally:

```bash
git clone https://github.com/vial-kb/vial-qmk.git ~/vial-qmk
git -C ~/vial-qmk checkout dd43959ae5c08d8a28d38a1acf7b04e86b14a344
git -C ~/vial-qmk submodule update --init --recursive
bash scripts/apply-vial-macro-eeprom-patch.sh ~/vial-qmk
mkdir -p ~/vial-qmk/keyboards/keebio/iris/keymaps/shawn_lulu_vial
cp -a keyboards/keebio/iris/keymaps/shawn_lulu_vial/. ~/vial-qmk/keyboards/keebio/iris/keymaps/shawn_lulu_vial/
qmk config user.qmk_home="$HOME/vial-qmk"
bash scripts/ci-build-iris.sh
```

### Flash by hand (Rev. 6b, Atmel DFU)

Not done by CI or by any agent. Flash each half separately (both must run this firmware). Do not plug or unplug the TRRS cable while USB is connected.

1. Plug USB into one half.
2. Enter the bootloader: press the reset button on that half's PCB (or, from the current firmware, hit a `QK_BOOT` key: on this layout the two inner keys of layer 7, `MO(7)` from layer 1 or `TG(7)` from layer 2).
3. Flash, with `dfu-programmer` or `qmk flash`:
   ```bash
   dfu-programmer atmega32u4 erase --force
   dfu-programmer atmega32u4 flash keebio_iris_rev6b_vial_shawn_lulu.hex
   dfu-programmer atmega32u4 reset
   ```
4. Repeat for the other half.
5. Open Vial. Optionally File → Load `layouts/iris/keebio_iris_rev6b_shawn_20261202.vil` (same layout as the compiled default).
