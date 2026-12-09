# Boardsource Lulu

Socketed Lily58 / Lulu kit PCB with a Pro Micro-footprint RP2040 controller, treated as a Boardsource Blok. This board uses the shared split layout described in the [top-level README](../../../README.md), with one extra outer thumb key per side compared to the Iris.

## Hardware

- **Model:** Boardsource Lulu (Lily58 / Lulu kit PCB)
- **MCU / bootloader:** RP2040, UF2 bootloader (drive name `RPI-RP2`), USB `4273:7685` "Boardsource lulu"
- **QMK target:** `boardsource/lulu/avr`
- **Converter:** `CONVERT_TO=blok`
- **Keymaps:** `shawn_iris` (plain QMK) and `shawn_iris_vial` (Vial)
- **Split:** TRRS between halves; `EE_HANDS` — each half has its own UF2, with handedness written at boot (`-DINIT_EE_HANDS_LEFT` / `_RIGHT`)
- **OLED:** 4-pin I2C SSD1306, header labeled SDA SCL VCC GND, on D1 = GP16 and D0 = GP17 (I2C0). Both halves, rotated 270°. Left half runs the digital-rain UI (`shawn_oled.c`).
- **RGB:** 35 LEDs per half; underglow indices 0–5 (left) and 35–40 (right). Default effect is Matrix digital rain.
- **Vial:** `vialrgb`, encoder map, 8 layers. UID `E7A4AEE2 547560ED`.

## Current layout

The live layout (timings, layers, and Vial remaps) is [layouts/lulu/boardsource_lulu_20261129_smt.vil](../../../layouts/lulu/boardsource_lulu_20261129_smt.vil). That file is the source of truth. The compiled `keymap.c` defaults may differ (for example the compiled default leaves the extra outer thumbs blocked, and several layer keys still match an older map). After flashing, load the `.vil` in Vial with **File → Load**.

The diagrams below are generated from the live `.vil`.

### Layer map

| Layer | Purpose | How it is reached |
|---|---|---|
| 0 | Base QWERTY | default |
| 1 | F1–F10 / numpad / symbols | hold left inner thumb `LT(1,Space)` |
| 2 | Nav / F1–F10 / clipboard / keypad `+ = -` | hold right inner thumb `LT(2,Backspace)`; `MO(4)` on the right home-row `;` key |
| 3 | F11–F20 / mouse | on layer 1 hold the right inner thumb (`LT(3,Backspace)`), or on layer 2 hold the left inner thumb (`LT(3,Space)`); `DF(5)` on its top-left key |
| 4 | Volume / scroll | hold `MO(4)` from layer 2 (hold Backspace, then the right home-row `;` key) |
| 5 | Game (default layer) | `DF(5)` from layer 3; `DF(0)` on the left inner key (Esc position) returns |
| 6 | Game nav | hold `MO(6)` on the right home-row outer key of layer 5 |
| 7 | RGB / system / boot | no key on layers 1 or 2 selects it any more; `DF(0)` on both top outer keys; `QK_BOOT` on both inner keys (Esc / Enter) |

There is no tri-layer logic (`update_tri_layer` / `layer_state_set_user` are not used). Holding both inner thumbs, in either order, reaches layer 3 through the crossed `LT(3,...)` keys, so the F11–F20 row works with Vial alone. Layers 1 and 2 both carry F1–F10 on the number row. Layer 1 used to put `! @ # $ % ^ & *` on the number row (`Shift`+1..8) plus keypad `+` and `-`; the shifted symbols are gone from every layer of the live `.vil`. `! @ # $ % ^ & *` are still `Shift` + the base-layer number keys, and `-` / `+` (`Shift` + `=`) still work on the base layer. The keypad `+` and `-` that sat on layer 1 now live on layer 2, left column: `Q` = keypad `+`, `A` = keypad `=`, `Z` = keypad `-`. Layers 1 and 2 now match the live 6b Vial screenshots (2026-12-09): layer 1 top-left is `LSFT(KC_MINS)` (underscore), layer 2 top-left is transparent, layer 2 top-right is `LSFT(KC_EQL)` (plus). The old `MO(7)` / `TG(7)` corner keys are gone, so on this 8-layer map layer 7 (RGB / system, and its `QK_BOOT` on the inner Esc/Enter keys) can no longer be reached from layers 1 and 2; `QK_BOOT` is now on the layer 1 left-outer thumb and the layer 2 right-outer thumb.

The compiled `keymap.c` (still an older map) got the same scheme in its own terms: layer 1's number row is F1–F10, layer 2 has keypad `+ = -` on `Q`/`A`/`Z` (it replaces `<`, the home-row `Shift` and `>` there; `<` and `>` are still on layer 1), `LT(3,Backspace)` on layer 1 and `LT(3,Space)` on layer 2 reach layer 3 (F11–F20 / mouse) in either order, and `MO(4)` on layer 2 `;` reaches layer 4 (F-keys / keypad ops). Other keys are unchanged.

### Notable keys

- **Thumbs (base, outer to inner):** left `LGUI`, `LAlt`, `LSft`, `LT(1,Space)`; right `LT(2,Backspace)`, `RSft`, `RAlt`, `RGUI`. The two extra outer keys (matrix 4,1 and 9,1) are the ones the Iris does not have.
- **Home-row GUI:** `LGUI_T(\)` and `RGUI_T(')` on the outer home-row keys.
- **Inner keys above the thumbs:** `Esc` (left) and `Enter` (right); both are `QK_BOOT` on layer 7.
- **MTRX:** custom key on layer 7; resets RGB to Matrix green rain.
- **Vial unlock** (only for bootloader and a few sensitive commands; normal remapping works while locked): in Vial click Unlock, then hold the two top-left keys on the left half (matrix 0,0 and 0,1) until the progress bar fills. It stays unlocked until you lock it or unplug the keyboard.

<!-- layers:start -->

## Layer diagrams

Generated from the live Vial export [`layouts/lulu/boardsource_lulu_20261129_smt.vil`](../../../layouts/lulu/boardsource_lulu_20261129_smt.vil) (source of truth; the compiled `keymap.c` default can differ) by [`scripts/gen-layer-diagrams.py`](../../../scripts/gen-layer-diagrams.py). Do not hand-edit this section; change the source and re-run:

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
                        ┌───────┬───────┬───────┬───────┐    ┌───────┬───────┬───────┬───────┐
                        │  LGUI │  LAlt │  LSft │ Spc/L1│    │Bspc/L2│  RSft │  RAlt │  RGUI │
                        └───────┴───────┴───────┴───────┘    └───────┴───────┴───────┴───────┘
```

Each half has an I2C SSD1306 OLED (rotated 270° on this build); the screens sit in the gap between the halves and are not drawn here.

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
                        ┌───────┬───────┬───────┬───────┐    ┌───────┬───────┬───────┬───────┐
                        │   ▽   │  BOOT │   ▽   │   ▽   │    │Bspc/L3│   ▽   │   ▽   │   ▽   │
                        └───────┴───────┴───────┴───────┘    └───────┴───────┴───────┴───────┘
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
                        ┌───────┬───────┬───────┬───────┐    ┌───────┬───────┬───────┬───────┐
                        │   ▽   │   ▽   │   ▽   │ Spc/L3│    │   ▽   │   ▽   │  BOOT │   ▽   │
                        └───────┴───────┴───────┴───────┘    └───────┴───────┴───────┴───────┘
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
                        ┌───────┬───────┬───────┬───────┐    ┌───────┬───────┬───────┬───────┐
                        │   ▽   │   ▽   │   ▽   │   ▽   │    │   ▽   │   ▽   │   ▽   │   ▽   │
                        └───────┴───────┴───────┴───────┘    └───────┴───────┴───────┴───────┘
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
                        ┌───────┬───────┬───────┬───────┐    ┌───────┬───────┬───────┬───────┐
                        │   ▽   │   ▽   │   ▽   │   ▽   │    │   ▽   │   ▽   │   ▽   │   ▽   │
                        └───────┴───────┴───────┴───────┘    └───────┴───────┴───────┴───────┘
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
                        ┌───────┬───────┬───────┬───────┐    ┌───────┬───────┬───────┬───────┐
                        │   ·   │   ·   │   ·   │   ·   │    │  Spc  │  LSft │  LAlt │   ·   │
                        └───────┴───────┴───────┴───────┘    └───────┴───────┴───────┴───────┘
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
                        ┌───────┬───────┬───────┬───────┐    ┌───────┬───────┬───────┬───────┐
                        │   ·   │   ·   │   ·   │   ·   │    │  Bspc │   ▽   │   ▽   │   ·   │
                        └───────┴───────┴───────┴───────┘    └───────┴───────┴───────┴───────┘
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
                        ┌───────┬───────┬───────┬───────┐    ┌───────┬───────┬───────┬───────┐
                        │   ▽   │   ▽   │   ▽   │   ▽   │    │   ▽   │   ▽   │   ▽   │   ▽   │
                        └───────┴───────┴───────┴───────┘    └───────┴───────┴───────┴───────┘
```

### Encoders

Encoder map in the Vial layout (the firmware enables the encoder map; this does not by itself confirm a physical encoder is fitted):
- Layer 0 (Base QWERTY): Left Vol-/Vol+ · Right PgUp/PgDn

<!-- layers:end -->

## Flash

1. **Never plug or unplug the TRRS cable while USB is connected.**
2. Plug USB into one half, double-tap reset, wait for the `RPI-RP2` drive.
3. Copy the **left** UF2 to the left half, the **right** UF2 to the right half.
4. Repeat for the other half.

Firmware comes from the GitHub Actions artifacts or the [`latest` release](https://github.com/sys7mfaul7/qmk-keyboards/releases/tag/latest):

- Vial + OLED (on the board now): `lulu_vial_oled_ssd1306_{left,right}.uf2`
- Plain QMK + OLED: `lulu_qmk_oled_ssd1306_{left,right}.uf2`

## Build / CI

The Vial and plain-QMK jobs in [`.github/workflows/build_binaries.yaml`](../../../.github/workflows/build_binaries.yaml) produce the UF2s above (artifacts `Firmware-Vial` and `Firmware-QMK`). Pins and local build commands are in the [top-level README](../../../README.md).

## Upstream `rules.mk` fix

`keyboards/boardsource/lulu/avr/rules.mk` in both QMK and vial-qmk compiles `lib/oled.c` unconditionally. CI and local builds apply [patches/lulu-avr-rules.mk.patch](../../../patches/lulu-avr-rules.mk.patch) via `scripts/apply-lulu-avr-rules-patch.sh` so that file is only compiled when OLED is on. Without it, OLED-off builds fail, and CI will not match the firmware that was tested on this keyboard.
