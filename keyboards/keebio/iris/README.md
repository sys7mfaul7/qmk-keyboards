# Keebio Iris (my boards)

Layouts and keymaps for the Keebio Iris family. **Flashing is always done by hand** (see below); CI only builds files and never touches a keyboard.

| Board | Status |
|---|---|
| Iris **Rev. 6b** (black case, grey keys, no OLED, ATmega32U4, Atmel DFU) | Vial firmware built here: `keymaps/shawn_lulu_vial` |
| Iris Rev. 8, Iris LM-K Rev. 1 | not on `main` yet — see [In progress](../../../README.md#in-progress-not-on-main) |

## Rev. 6b: `shawn_lulu_vial`

- **Model / rev:** Keebio Iris Rev. 6b (black case, grey keys). vial-qmk labels the target "Iris Rev. 6b".
- **MCU / bootloader:** ATmega32U4, Atmel DFU.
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
| 1 | F1-F10 / numpad / symbols | hold left inner thumb `LT(1,Space)` |
| 2 | Nav / F1-F10 / clipboard / keypad `+ = -` | hold right inner thumb `LT(2,Backspace)`; `MO(4)` on the right home-row `;` key |
| 3 | F11-F20 / mouse | on layer 1 hold the right inner thumb (`LT(3,Backspace)`), or on layer 2 hold the left inner thumb (`LT(3,Space)`); `DF(5)` on its top-left key |
| 4 | Volume / scroll | hold `MO(4)` from layer 2 (hold Backspace, then the right home-row `;` key) |
| 5 | Game (default layer) | `DF(5)` from layer 3; `DF(0)` on the left inner key (Esc position) returns |
| 6 | Game nav | hold `MO(6)` on the right home-row outer key of layer 5 |
| 7 | RGB / system / boot | no key on layers 1 or 2 selects it any more; `DF(0)` on both top outer keys; `QK_BOOT` on both inner keys |

There is no tri-layer logic: the Lulu keymap code has none (no `update_tri_layer` or `layer_state_set_user`), and Vial has no such setting. Holding both inner thumbs, in either order, reaches layer 3 through the crossed `LT(3,...)` keys, so the F11–F20 row works with Vial alone (no special firmware). Layers 1 and 2 both carry F1–F10 on the number row. Layer 1 used to put `! @ # $ % ^ & *` on the number row (`Shift`+1..8) plus keypad `+` and `-`; the shifted symbols are gone from every layer. `! @ # $ % ^ & *` are still `Shift` + the base-layer number keys, and `-` / `+` (`Shift` + `=`) still work on the base layer. The keypad `+` and `-` that sat on layer 1 now live on layer 2, left column: `Q` = keypad `+`, `A` = keypad `=`, `Z` = keypad `-`. Layers 1 and 2 now match the live 6b Vial screenshots (2026-12-09): layer 1 top-left is `LSFT(KC_MINS)` (underscore), layer 2 top-left is transparent, layer 2 top-right is `LSFT(KC_EQL)` (plus). The old `MO(7)` / `TG(7)` corner keys are gone, so on this 8-layer map layer 7 (RGB / system, and its `QK_BOOT` on the inner Esc/Enter keys) can no longer be reached from layers 1 and 2; `QK_BOOT` is now on the layer 1 left-outer thumb and the layer 2 right-outer thumb.

The ASCII diagrams below are generated from the Iris `.vil` (itself produced from the live Lulu export). The compiled `keymap_layers.inc` matches this file.

<!-- layers:start -->

## Layer diagrams

Generated from the Iris Vial export [`layouts/iris/keebio_iris_rev6b_shawn_20261202.vil`](../../../layouts/iris/keebio_iris_rev6b_shawn_20261202.vil), which matches `keymaps/shawn_lulu_vial/keymap_layers.inc` (generated from the live Lulu `.vil`, with the two extra outer thumbs dropped) by [`scripts/gen-layer-diagrams.py`](../../../scripts/gen-layer-diagrams.py). Do not hand-edit this section; change the source and re-run:

```bash
python3 scripts/gen-layer-diagrams.py
```

Legend: `▽` falls through to a lower layer; `·` is no key (blocked or absent). `Spc/L1` is tap Space, hold layer 1; `GUI/` plus a character is a mod-tap (hold GUI, tap that character). `MO7` / `TG7` / `DF5` are momentary, toggle, and default-layer switch; `^C` is Ctrl+C; `BOOT` is `QK_BOOT`; `MTRX` resets RGB to Matrix green rain; `LSCR` is locking Scroll Lock.

### Layer 0 — Base QWERTY

How to reach it: default.

```text
┌───────┬───────┬───────┬───────┬───────┬───────┐    ┌───────┬───────┬───────┬───────┬───────┬───────┐
│   -   │   1   │   2   │   3   │   4   │   5   │    │   6   │   7   │   8   │   9   │   0   │   =   │
├───────┼───────┼───────┼───────┼───────┼───────┤    ├───────┼───────┼───────┼───────┼───────┼───────┤
│  Tab  │   Q   │   W   │   E   │   R   │   T   │    │   Y   │   U   │   I   │   O   │   P   │  Tab  │
├───────┼───────┼───────┼───────┼───────┼───────┤    ├───────┼───────┼───────┼───────┼───────┼───────┤
│ GUI/\ │   A   │   S   │   D   │   F   │   G   │    │   H   │   J   │   K   │   L   │   ;   │ GUI/' │
├───────┼───────┼───────┼───────┼───────┼───────┼───────┐    ┌───────┼───────┼───────┼───────┼───────┼───────┼───────┤
│  LCtl │   Z   │   X   │   C   │   V   │   B   │  Esc  │    │ Enter │   N   │   M   │   ,   │   .   │   /   │  RCtl │
└───────┴───────┴───────┴───────┴───────┴───────┴───────┘    └───────┴───────┴───────┴───────┴───────┴───────┴───────┘
                                ┌───────┬───────┬───────┐    ┌───────┬───────┬───────┐
                                │  LAlt │  LSft │ Spc/L1│    │Bspc/L2│  RSft │  RAlt │
                                └───────┴───────┴───────┘    └───────┴───────┴───────┘
```

### Layer 1 — F1–F10 / numpad / symbols

How to reach it: hold left inner thumb `Spc/L1`.

```text
┌───────┬───────┬───────┬───────┬───────┬───────┐    ┌───────┬───────┬───────┬───────┬───────┬───────┐
│   _   │   F1  │   F2  │   F3  │   F4  │   F5  │    │   F6  │   F7  │   F8  │   F9  │  F10  │   P=  │
├───────┼───────┼───────┼───────┼───────┼───────┤    ├───────┼───────┼───────┼───────┼───────┼───────┤
│  STab │   ~   │   P7  │   P8  │   P9  │   P0  │    │   {   │   [   │   ]   │   }   │  PScr │  Tab  │
├───────┼───────┼───────┼───────┼───────┼───────┤    ├───────┼───────┼───────┼───────┼───────┼───────┤
│ GUI/\ │   `   │   P4  │   P5  │   P6  │  Spc  │    │   ▽   │   ▽   │   ▽   │   ▽   │   :   │ GUI/' │
├───────┼───────┼───────┼───────┼───────┼───────┼───────┐    ┌───────┼───────┼───────┼───────┼───────┼───────┼───────┤
│  LCtl │   ,   │   P1  │   P2  │   P3  │   P.  │   ▽   │    │   ▽   │   <   │   (   │   )   │   >   │   /   │  RCtl │
└───────┴───────┴───────┴───────┴───────┴───────┴───────┘    └───────┴───────┴───────┴───────┴───────┴───────┴───────┘
                                ┌───────┬───────┬───────┐    ┌───────┬───────┬───────┐
                                │  BOOT │   ▽   │   ▽   │    │Bspc/L3│   ▽   │   ▽   │
                                └───────┴───────┴───────┘    └───────┴───────┴───────┘
```

### Layer 2 — Nav / F1–F10 / clipboard / keypad `+ = -`

How to reach it: hold right inner thumb `Bspc/L2`.

```text
┌───────┬───────┬───────┬───────┬───────┬───────┐    ┌───────┬───────┬───────┬───────┬───────┬───────┐
│   ▽   │   F1  │   F2  │   F3  │   F4  │   F5  │    │   F6  │   F7  │   F8  │   F9  │  F10  │   +   │
├───────┼───────┼───────┼───────┼───────┼───────┤    ├───────┼───────┼───────┼───────┼───────┼───────┤
│   ▽   │   P+  │   {   │   [   │   ]   │   }   │    │   ^C  │  PgDn │  PgUp │   ^X  │   ^V  │  STab │
├───────┼───────┼───────┼───────┼───────┼───────┤    ├───────┼───────┼───────┼───────┼───────┼───────┤
│ GUI/\ │   P=  │  LAlt │  LCtl │  LSft │  Bspc │    │  Left │  Down │   Up  │  Rght │  MO4  │ GUI/' │
├───────┼───────┼───────┼───────┼───────┼───────┼───────┐    ┌───────┼───────┼───────┼───────┼───────┼───────┼───────┤
│   ▽   │   P-  │   <   │   (   │   )   │   >   │   ▽   │    │   ▽   │  Del  │  Home │  End  │  Bspc │   ^Z  │   ▽   │
└───────┴───────┴───────┴───────┴───────┴───────┴───────┘    └───────┴───────┴───────┴───────┴───────┴───────┴───────┘
                                ┌───────┬───────┬───────┐    ┌───────┬───────┬───────┐
                                │   ▽   │   ▽   │ Spc/L3│    │   ▽   │   ▽   │  BOOT │
                                └───────┴───────┴───────┘    └───────┴───────┴───────┘
```

### Layer 3 — F11–F20 / mouse

How to reach it: both inner thumbs, either order: from L1 hold `Bspc/L3`, or from L2 hold `Spc/L3`.

```text
┌───────┬───────┬───────┬───────┬───────┬───────┐    ┌───────┬───────┬───────┬───────┬───────┬───────┐
│  DF5  │  F11  │  F12  │  F13  │  F14  │  F15  │    │  F16  │  F17  │  F18  │  F19  │  F20  │   ▽   │
├───────┼───────┼───────┼───────┼───────┼───────┤    ├───────┼───────┼───────┼───────┼───────┼───────┤
│   ▽   │   ▽   │   ▽   │   ▽   │   ▽   │   ▽   │    │  WhL  │  WhD  │  WhU  │  WhR  │   ▽   │   ▽   │
├───────┼───────┼───────┼───────┼───────┼───────┤    ├───────┼───────┼───────┼───────┼───────┼───────┤
│   ▽   │  Btn3 │  Acl2 │  Acl1 │  Acl0 │  Btn1 │    │  MsL  │  MsD  │  MsU  │  MsR  │   ▽   │   ▽   │
├───────┼───────┼───────┼───────┼───────┼───────┼───────┐    ┌───────┼───────┼───────┼───────┼───────┼───────┼───────┤
│   ▽   │   ▽   │   ▽   │   ▽   │   ▽   │  Btn2 │   ▽   │    │   ▽   │  ^P=  │  ^P+  │  ^P-  │   ▽   │   ▽   │   ▽   │
└───────┴───────┴───────┴───────┴───────┴───────┴───────┘    └───────┴───────┴───────┴───────┴───────┴───────┴───────┘
                                ┌───────┬───────┬───────┐    ┌───────┬───────┬───────┐
                                │   ▽   │   ▽   │   ▽   │    │   ▽   │   ▽   │   ▽   │
                                └───────┴───────┴───────┘    └───────┴───────┴───────┘
```

### Layer 4 — Volume / scroll

How to reach it: from L2 hold the right home-row `;` key (`MO4`).

```text
┌───────┬───────┬───────┬───────┬───────┬───────┐    ┌───────┬───────┬───────┬───────┬───────┬───────┐
│   ▽   │   ▽   │   ▽   │   ▽   │   ▽   │   ▽   │    │   ▽   │   ▽   │   ▽   │   ▽   │   ▽   │   ▽   │
├───────┼───────┼───────┼───────┼───────┼───────┤    ├───────┼───────┼───────┼───────┼───────┼───────┤
│   ▽   │   ▽   │   ▽   │   ▽   │   ▽   │   ▽   │    │  LSCR │  Vol- │  Vol+ │  Mute │   ▽   │   ▽   │
├───────┼───────┼───────┼───────┼───────┼───────┤    ├───────┼───────┼───────┼───────┼───────┼───────┤
│   ▽   │   ▽   │   ▽   │   ▽   │   ▽   │   ▽   │    │  WhL  │  WhD  │  WhU  │  WhR  │   ▽   │   ▽   │
├───────┼───────┼───────┼───────┼───────┼───────┼───────┐    ┌───────┼───────┼───────┼───────┼───────┼───────┼───────┤
│   ▽   │   ▽   │   ▽   │   ▽   │   ▽   │   ▽   │   ▽   │    │   ▽   │   ▽   │   ▽   │   ▽   │   ▽   │   ▽   │   ▽   │
└───────┴───────┴───────┴───────┴───────┴───────┴───────┘    └───────┴───────┴───────┴───────┴───────┴───────┴───────┘
                                ┌───────┬───────┬───────┐    ┌───────┬───────┬───────┐
                                │   ▽   │   ▽   │   ▽   │    │   ▽   │   ▽   │   ▽   │
                                └───────┴───────┴───────┘    └───────┴───────┴───────┘
```

### Layer 5 — Game (default layer)

How to reach it: `DF5` on layer 3 (top-left); `DF0` on Esc returns to base.

```text
┌───────┬───────┬───────┬───────┬───────┬───────┐    ┌───────┬───────┬───────┬───────┬───────┬───────┐
│   ▽   │   ·   │   ·   │   ·   │   ·   │   ·   │    │   1   │   2   │   3   │   4   │   5   │  Esc  │
├───────┼───────┼───────┼───────┼───────┼───────┤    ├───────┼───────┼───────┼───────┼───────┼───────┤
│   ·   │   ·   │   ·   │   ·   │   ·   │   ·   │    │   R   │   Q   │   W   │   E   │   T   │  Tab  │
├───────┼───────┼───────┼───────┼───────┼───────┤    ├───────┼───────┼───────┼───────┼───────┼───────┤
│   ·   │   ·   │   ·   │   ·   │   ·   │   ·   │    │   F   │   A   │   S   │   D   │   G   │  MO6  │
├───────┼───────┼───────┼───────┼───────┼───────┼───────┐    ┌───────┼───────┼───────┼───────┼───────┼───────┼───────┤
│   ·   │   ·   │   ·   │   ·   │   ·   │   ·   │  DF0  │    │ Enter │   V   │   Z   │   X   │   C   │   B   │  LCtl │
└───────┴───────┴───────┴───────┴───────┴───────┴───────┘    └───────┴───────┴───────┴───────┴───────┴───────┴───────┘
                                ┌───────┬───────┬───────┐    ┌───────┬───────┬───────┐
                                │   ·   │   ·   │   ·   │    │  Spc  │  LSft │  LAlt │
                                └───────┴───────┴───────┘    └───────┴───────┴───────┘
```

### Layer 6 — Game nav

How to reach it: hold `MO6` on the right home-row outer key of layer 5.

```text
┌───────┬───────┬───────┬───────┬───────┬───────┐    ┌───────┬───────┬───────┬───────┬───────┬───────┐
│   ▽   │   ·   │   ·   │   ·   │   ·   │   ·   │    │   6   │   7   │   8   │   9   │   0   │   ▽   │
├───────┼───────┼───────┼───────┼───────┼───────┤    ├───────┼───────┼───────┼───────┼───────┼───────┤
│   ·   │   ·   │   ·   │   ·   │   ·   │   ·   │    │   ▽   │  PgDn │   Up  │  PgUp │   ▽   │   ▽   │
├───────┼───────┼───────┼───────┼───────┼───────┤    ├───────┼───────┼───────┼───────┼───────┼───────┤
│   ·   │   ·   │   ·   │   ·   │   ·   │   ·   │    │   ▽   │  Left │  Down │  Rght │   ▽   │   ▽   │
├───────┼───────┼───────┼───────┼───────┼───────┼───────┐    ┌───────┼───────┼───────┼───────┼───────┼───────┼───────┤
│   ·   │   ·   │   ·   │   ·   │   ·   │   ·   │   ·   │    │   ▽   │   ▽   │  Home │   ▽   │  End  │   ▽   │   ▽   │
└───────┴───────┴───────┴───────┴───────┴───────┴───────┘    └───────┴───────┴───────┴───────┴───────┴───────┴───────┘
                                ┌───────┬───────┬───────┐    ┌───────┬───────┬───────┐
                                │   ·   │   ·   │   ·   │    │  Bspc │   ▽   │   ▽   │
                                └───────┴───────┴───────┘    └───────┴───────┴───────┘
```

### Layer 7 — RGB / system / boot

How to reach it: no key on layers 1 or 2 selects it any more (the `MO(7)` / `TG(7)` corners were replaced to match the live 6b); `QK_BOOT` on Esc/Enter.

```text
┌───────┬───────┬───────┬───────┬───────┬───────┐    ┌───────┬───────┬───────┬───────┬───────┬───────┐
│  DF0  │   ▽   │   ▽   │   ▽   │   ▽   │   ▽   │    │   ▽   │   ▽   │   ▽   │   ▽   │   ▽   │  DF0  │
├───────┼───────┼───────┼───────┼───────┼───────┤    ├───────┼───────┼───────┼───────┼───────┼───────┤
│   ▽   │   ▽   │   ▽   │   ▽   │   ▽   │   ▽   │    │  Spd+ │  Val+ │  Val+ │  Sat+ │  Hue+ │   ▽   │
├───────┼───────┼───────┼───────┼───────┼───────┤    ├───────┼───────┼───────┼───────┼───────┼───────┤
│   ▽   │   ▽   │   ▽   │   ▽   │   ▽   │   ▽   │    │  RGB  │  RGB← │  RGB→ │  MTRX │   ▽   │   ▽   │
├───────┼───────┼───────┼───────┼───────┼───────┼───────┐    ┌───────┼───────┼───────┼───────┼───────┼───────┼───────┤
│   ▽   │   ▽   │   ▽   │   ▽   │   ▽   │   ▽   │  BOOT │    │  BOOT │  Spd- │  Val- │  Val- │  Sat- │  Hue- │   ▽   │
└───────┴───────┴───────┴───────┴───────┴───────┴───────┘    └───────┴───────┴───────┴───────┴───────┴───────┴───────┘
                                ┌───────┬───────┬───────┐    ┌───────┬───────┬───────┐
                                │   ▽   │   ▽   │   ▽   │    │   ▽   │   ▽   │   ▽   │
                                └───────┴───────┴───────┘    └───────┴───────┴───────┘
```

<!-- layers:end -->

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
2. Enter the bootloader: press the reset button on that half's PCB (or, from the current firmware, hit a `QK_BOOT` key: on this layout the layer 1 left-outer thumb and the layer 2 right-outer thumb).
3. Flash, with `dfu-programmer` or `qmk flash`:
   ```bash
   dfu-programmer atmega32u4 erase --force
   dfu-programmer atmega32u4 flash keebio_iris_rev6b_vial_shawn_lulu.hex
   dfu-programmer atmega32u4 reset
   ```
4. Repeat for the other half.
5. Open Vial. Optionally File → Load `layouts/iris/keebio_iris_rev6b_shawn_20261202.vil` (same layout as the compiled default).
