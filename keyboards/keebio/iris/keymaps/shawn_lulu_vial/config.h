// Copyright 2026 sys7mfaul7
// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

/* Handedness: Rev. 6b reads it from the PCB (SPLIT_HAND_PIN D5, set in keyboard.json), so no EE_HANDS and no per-half flashing. */

/* ---- Vial ---- */
#define VIAL_KEYBOARD_UID {0x0D, 0x3F, 0x86, 0xCC, 0x5C, 0x93, 0x06, 0x0D}
/* unlock: hold the two top-left keys of the LEFT half (matrix 0,0 and 0,1) while clicking "Unlock" in Vial */
#define VIAL_UNLOCK_COMBO_ROWS { 0, 0 }
#define VIAL_UNLOCK_COMBO_COLS { 0, 1 }
#define DYNAMIC_KEYMAP_LAYER_COUNT 8
/* EEPROM budget (ATmega32U4 = 1024 B): 37 eeconfig + 4 VIA + 8 layers x 120 B = 1001, leaving 23 B for Vial macros.
   Stock vial-qmk refuses < 100 B; patches/vial-qmk-macro-eeprom-min-size.patch makes that minimum overridable. */
#define DYNAMIC_KEYMAP_MACRO_EEPROM_MIN_SIZE 16

/* ---- Split sync: layer state (both halves tint underglow per layer) and matrix mirror (typing heatmap on both halves) ---- */
#define SPLIT_LAYER_STATE_ENABLE
#define SPLIT_TRANSPORT_MIRROR

/* ---- Tap-hold, same as the live Lulu (these are Vial QMK Settings there) ---- */
#define TAPPING_TERM 140
#define QUICK_TAP_TERM 100
#define FLOW_TAP_TERM 40
#define PERMISSIVE_HOLD
#define RETRO_TAPPING
/* Chordal Hold: off (no CHORDAL_HOLD define) */

/* ---- RGB matrix: Matrix-green defaults ---- */
#define RGB_MATRIX_DEFAULT_ON true
#define RGB_MATRIX_DEFAULT_MODE RGB_MATRIX_DIGITAL_RAIN
#define RGB_MATRIX_DEFAULT_HUE 85
#define RGB_MATRIX_DEFAULT_SAT 255
#define RGB_MATRIX_DEFAULT_VAL 120
#define RGB_MATRIX_DEFAULT_SPD 127

/* Keep only these RGB matrix effects (SOLID_COLOR is always on); the board JSON enables 33 and flash is tight */
#undef ENABLE_RGB_MATRIX_ALPHAS_MODS
#undef ENABLE_RGB_MATRIX_BAND_PINWHEEL_SAT
#undef ENABLE_RGB_MATRIX_BAND_PINWHEEL_VAL
#undef ENABLE_RGB_MATRIX_BAND_SAT
#undef ENABLE_RGB_MATRIX_BAND_SPIRAL_SAT
#undef ENABLE_RGB_MATRIX_BAND_SPIRAL_VAL
#undef ENABLE_RGB_MATRIX_BAND_VAL
#undef ENABLE_RGB_MATRIX_CYCLE_OUT_IN
#undef ENABLE_RGB_MATRIX_CYCLE_OUT_IN_DUAL
#undef ENABLE_RGB_MATRIX_CYCLE_PINWHEEL
#undef ENABLE_RGB_MATRIX_CYCLE_SPIRAL
#undef ENABLE_RGB_MATRIX_CYCLE_UP_DOWN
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
