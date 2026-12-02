// Copyright 2026 sys7mfaul7
// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

/* Handedness: Rev. 6b reads it from the PCB (SPLIT_HAND_PIN D5, set in keyboard.json), so no EE_HANDS and no per-half flashing. */

/* ---- Vial ---- */
#define VIAL_KEYBOARD_UID {0x0D, 0x3F, 0x86, 0xCC, 0x5C, 0x93, 0x06, 0x0D}
/* unlock: hold the two top-left keys of the LEFT half (matrix 0,0 and 0,1) while clicking "Unlock" in Vial */
#define VIAL_UNLOCK_COMBO_ROWS { 0, 0 }
#define VIAL_UNLOCK_COMBO_COLS { 0, 1 }

/* 8 layers + QMK Settings cannot fit EEPROM (41 + 960 + 40 = 1041 > 1024).
   5 layers: 41 + 600 + 40 = 681, leaving 343 B for Vial macros (the leftover EEPROM is used
   automatically as the macro buffer; no patch required). Layers 5-7 (game, game nav,
   RGB/system) are dropped. MO(7)/TG(7) become QK_BOOT; DF(5) on L3 top-left is KC_NO
   (see keymap_layers_5.inc). */
#define DYNAMIC_KEYMAP_LAYER_COUNT 5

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

/* ---- RGB matrix: per-key only, solid cyan. Underglow is forced off in keymap.c. ---- */
#define RGB_MATRIX_DEFAULT_ON true
#define RGB_MATRIX_DEFAULT_MODE RGB_MATRIX_SOLID_COLOR
#define RGB_MATRIX_DEFAULT_HUE 128 /* HSV_CYAN */
#define RGB_MATRIX_DEFAULT_SAT 255
#define RGB_MATRIX_DEFAULT_VAL 120
#define RGB_MATRIX_DEFAULT_SPD 127

/* Keep only SOLID_COLOR (always compiled). The board JSON enables 33 effects and flash is tight. */
#undef ENABLE_RGB_MATRIX_ALPHAS_MODS
#undef ENABLE_RGB_MATRIX_BAND_PINWHEEL_SAT
#undef ENABLE_RGB_MATRIX_BAND_PINWHEEL_VAL
#undef ENABLE_RGB_MATRIX_BAND_SAT
#undef ENABLE_RGB_MATRIX_BAND_SPIRAL_SAT
#undef ENABLE_RGB_MATRIX_BAND_SPIRAL_VAL
#undef ENABLE_RGB_MATRIX_BAND_VAL
#undef ENABLE_RGB_MATRIX_BREATHING
#undef ENABLE_RGB_MATRIX_CYCLE_ALL
#undef ENABLE_RGB_MATRIX_CYCLE_LEFT_RIGHT
#undef ENABLE_RGB_MATRIX_CYCLE_OUT_IN
#undef ENABLE_RGB_MATRIX_CYCLE_OUT_IN_DUAL
#undef ENABLE_RGB_MATRIX_CYCLE_PINWHEEL
#undef ENABLE_RGB_MATRIX_CYCLE_SPIRAL
#undef ENABLE_RGB_MATRIX_CYCLE_UP_DOWN
#undef ENABLE_RGB_MATRIX_DIGITAL_RAIN
#undef ENABLE_RGB_MATRIX_DUAL_BEACON
#undef ENABLE_RGB_MATRIX_GRADIENT_LEFT_RIGHT
#undef ENABLE_RGB_MATRIX_GRADIENT_UP_DOWN
#undef ENABLE_RGB_MATRIX_MULTISPLASH
#undef ENABLE_RGB_MATRIX_RAINBOW_BEACON
#undef ENABLE_RGB_MATRIX_RAINBOW_MOVING_CHEVRON
#undef ENABLE_RGB_MATRIX_RAINBOW_PINWHEELS
#undef ENABLE_RGB_MATRIX_SOLID_MULTISPLASH
#undef ENABLE_RGB_MATRIX_SOLID_REACTIVE
#undef ENABLE_RGB_MATRIX_SOLID_REACTIVE_CROSS
#undef ENABLE_RGB_MATRIX_SOLID_REACTIVE_MULTICROSS
#undef ENABLE_RGB_MATRIX_SOLID_REACTIVE_MULTINEXUS
#undef ENABLE_RGB_MATRIX_SOLID_REACTIVE_MULTIWIDE
#undef ENABLE_RGB_MATRIX_SOLID_REACTIVE_NEXUS
#undef ENABLE_RGB_MATRIX_SOLID_REACTIVE_SIMPLE
#undef ENABLE_RGB_MATRIX_SOLID_REACTIVE_WIDE
#undef ENABLE_RGB_MATRIX_SOLID_SPLASH
#undef ENABLE_RGB_MATRIX_SPLASH
#undef ENABLE_RGB_MATRIX_TYPING_HEATMAP
