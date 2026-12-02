// Copyright 2026 sys7mfaul7
// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

/* Handedness: the LM-K Rev. 1 reads it from the PCB (SPLIT_HAND_PIN A0, set in k1/config.h), so no EE_HANDS and one .bin serves both halves. */

/* ---- Vial ---- */
#define VIAL_KEYBOARD_UID {0x7B, 0x1E, 0x42, 0xA9, 0xC3, 0x58, 0x0F, 0xD1}
/* unlock: hold the two top-left keys of the LEFT half (matrix 0,0 and 0,1) while clicking "Unlock" in Vial */
#define VIAL_UNLOCK_COMBO_ROWS { 0, 0 }
#define VIAL_UNLOCK_COMBO_COLS { 0, 1 }

/* Same 5-layer map as the Rev. 6b build (layers 5-7 of the Lulu map are dropped; see
   keymap_layers_5.inc). The LM-K Rev. 1 is an STM32G431 (128 KB flash, flash-emulated EEPROM), so
   space is not the issue it is on the 6b; the layer count and the macro setting are kept identical on purpose. Macros are
   unused, so the Vial macro buffer is 0 (count and size).
   Corners that were MO(7)/TG(7), each layer only changes its own side:
   L1 (0,0) is LSFT(KC_MINS), L2 (5,0) is LSFT(KC_EQL), L2 (0,0) is KC_TRNS
   (passes through to base KC_MINS). QK_BOOT is on L1 left-outer thumb and
   L2 right-outer thumb. QK_BOOT goes to the STM32 DFU bootloader (0483:df11).
   L3 top-left DF(5) is KC_NO. */
#define DYNAMIC_KEYMAP_LAYER_COUNT 5
#define DYNAMIC_KEYMAP_MACRO_COUNT 0
#define DYNAMIC_KEYMAP_MACRO_EEPROM_SIZE 0

/* Sync layer state so LT/MO on one half is visible on the other. */
#define SPLIT_LAYER_STATE_ENABLE

/* ---- Tap-hold defaults: match the old native QMK Iris (Configurator / stock QMK).
   TAPPING_TERM 200, Quick Tap = TAPPING_TERM, no Permissive Hold, no Retro Tapping,
   no Flow Tap, no Chordal Hold. The live Lulu Vial .vil (TT 140, Retro on, Flow 40,
   Permissive on) is what made Space feel like it "sticks" and needed a deliberate
   tap; Retro Tapping also emits Space on a layer-hold release with no other key.
   With QMK_SETTINGS these are first-boot defaults (see keymap.c). ---- */
#define TAPPING_TERM 200
/* QUICK_TAP_TERM defaults to TAPPING_TERM (200). Do not define PERMISSIVE_HOLD,
   RETRO_TAPPING, CHORDAL_HOLD, or FLOW_TAP_TERM. */

/* NKRO compiled in and on at first boot; NK_TOGG / NK_ON / NK_OFF on the layout still work. */
#define NKRO_DEFAULT_ON true

/* ---- RGB matrix: per-key, default solid cyan. Underglow is forced off in keymap.c.
   The defaults are identical to the Rev. 6b build. The LM-K has plenty of flash, so the effect list
   is larger: everything the 6b build has (Breathing, Cycle all, Cycle left/right, Typing heatmap,
   Digital rain) plus the Solid reactive family, the splashes and a few more. ---- */
#define RGB_MATRIX_DEFAULT_ON true
#define RGB_MATRIX_DEFAULT_MODE RGB_MATRIX_SOLID_COLOR
#define RGB_MATRIX_DEFAULT_HUE 128 /* HSV_CYAN */
#define RGB_MATRIX_DEFAULT_SAT 255
#define RGB_MATRIX_DEFAULT_VAL 120
#define RGB_MATRIX_DEFAULT_SPD 127

/* SOLID_COLOR is always compiled and stays the default. keyboard.json enables every effect;
   the washed-out or busy ones (band_*, pixel_*, jellybean raindrops) are turned off. Everything else stays on. */
#undef ENABLE_RGB_MATRIX_BAND_SAT
#undef ENABLE_RGB_MATRIX_BAND_VAL
#undef ENABLE_RGB_MATRIX_BAND_PINWHEEL_SAT
#undef ENABLE_RGB_MATRIX_BAND_PINWHEEL_VAL
#undef ENABLE_RGB_MATRIX_BAND_SPIRAL_SAT
#undef ENABLE_RGB_MATRIX_BAND_SPIRAL_VAL
#undef ENABLE_RGB_MATRIX_JELLYBEAN_RAINDROPS
#undef ENABLE_RGB_MATRIX_PIXEL_FRACTAL
#undef ENABLE_RGB_MATRIX_PIXEL_FLOW
#undef ENABLE_RGB_MATRIX_PIXEL_RAIN
