// Copyright 2026 sys7mfaul7
// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

/* ---- split sync: layer state (OLED layer name / LT), host LEDs, OLED on/off ---- */
#ifndef SPLIT_LAYER_STATE_ENABLE
#    define SPLIT_LAYER_STATE_ENABLE
#endif
#ifndef SPLIT_LED_STATE_ENABLE
#    define SPLIT_LED_STATE_ENABLE
#endif
#if defined(OLED_ENABLE) && !defined(SPLIT_OLED_ENABLE)
#    define SPLIT_OLED_ENABLE
#endif

/* Handedness is stored in EEPROM, not decided by which half has USB. The build scripts add
   -DINIT_EE_HANDS_LEFT or -DINIT_EE_HANDS_RIGHT so each half's UF2 writes it on first boot.
   Without this, the half you plug USB into always becomes the left half (mirrored keys). */
#define EE_HANDS
/* mirror matrix so keypress-reactive RGB effects react to keys on both halves */
#ifndef SPLIT_TRANSPORT_MIRROR
#    define SPLIT_TRANSPORT_MIRROR
#endif

/* ---- RGB matrix: enable every core effect (upstream info.json only enables a handful) ---- */
#define ENABLE_RGB_MATRIX_SOLID_COLOR
#define ENABLE_RGB_MATRIX_ALPHAS_MODS
#define ENABLE_RGB_MATRIX_GRADIENT_UP_DOWN
#define ENABLE_RGB_MATRIX_GRADIENT_LEFT_RIGHT
#define ENABLE_RGB_MATRIX_BREATHING
#define ENABLE_RGB_MATRIX_BAND_SAT
#define ENABLE_RGB_MATRIX_BAND_VAL
#define ENABLE_RGB_MATRIX_BAND_PINWHEEL_SAT
#define ENABLE_RGB_MATRIX_BAND_PINWHEEL_VAL
#define ENABLE_RGB_MATRIX_BAND_SPIRAL_SAT
#define ENABLE_RGB_MATRIX_BAND_SPIRAL_VAL
#define ENABLE_RGB_MATRIX_CYCLE_ALL
#define ENABLE_RGB_MATRIX_CYCLE_LEFT_RIGHT
#define ENABLE_RGB_MATRIX_CYCLE_UP_DOWN
#define ENABLE_RGB_MATRIX_RAINBOW_MOVING_CHEVRON
#define ENABLE_RGB_MATRIX_CYCLE_OUT_IN
#define ENABLE_RGB_MATRIX_CYCLE_OUT_IN_DUAL
#define ENABLE_RGB_MATRIX_CYCLE_PINWHEEL
#define ENABLE_RGB_MATRIX_CYCLE_SPIRAL
#define ENABLE_RGB_MATRIX_DUAL_BEACON
#define ENABLE_RGB_MATRIX_RAINBOW_BEACON
#define ENABLE_RGB_MATRIX_RAINBOW_PINWHEELS
#define ENABLE_RGB_MATRIX_FLOWER_BLOOMING
#define ENABLE_RGB_MATRIX_RAINDROPS
#define ENABLE_RGB_MATRIX_JELLYBEAN_RAINDROPS
#define ENABLE_RGB_MATRIX_HUE_BREATHING
#define ENABLE_RGB_MATRIX_HUE_PENDULUM
#define ENABLE_RGB_MATRIX_HUE_WAVE
#define ENABLE_RGB_MATRIX_PIXEL_RAIN
#define ENABLE_RGB_MATRIX_PIXEL_FLOW
#define ENABLE_RGB_MATRIX_PIXEL_FRACTAL
#define ENABLE_RGB_MATRIX_TYPING_HEATMAP
#define ENABLE_RGB_MATRIX_DIGITAL_RAIN
#define ENABLE_RGB_MATRIX_SOLID_REACTIVE_SIMPLE
#define ENABLE_RGB_MATRIX_SOLID_REACTIVE
#define ENABLE_RGB_MATRIX_SOLID_REACTIVE_WIDE
#define ENABLE_RGB_MATRIX_SOLID_REACTIVE_MULTIWIDE
#define ENABLE_RGB_MATRIX_SOLID_REACTIVE_CROSS
#define ENABLE_RGB_MATRIX_SOLID_REACTIVE_MULTICROSS
#define ENABLE_RGB_MATRIX_SOLID_REACTIVE_NEXUS
#define ENABLE_RGB_MATRIX_SOLID_REACTIVE_MULTINEXUS
#define ENABLE_RGB_MATRIX_SPLASH
#define ENABLE_RGB_MATRIX_MULTISPLASH
#define ENABLE_RGB_MATRIX_SOLID_SPLASH
#define ENABLE_RGB_MATRIX_SOLID_MULTISPLASH
#define ENABLE_RGB_MATRIX_STARLIGHT
#define ENABLE_RGB_MATRIX_STARLIGHT_DUAL_HUE
#define ENABLE_RGB_MATRIX_STARLIGHT_DUAL_SAT
#define ENABLE_RGB_MATRIX_STARLIGHT_SMOOTH
#define ENABLE_RGB_MATRIX_RIVERFLOW

/* ---- Matrix green theme: compile-time defaults (also applied to EEPROM in keymap.c) ---- */
#define RGB_MATRIX_DEFAULT_ON true
#define RGB_MATRIX_DEFAULT_MODE RGB_MATRIX_DIGITAL_RAIN
#define RGB_MATRIX_DEFAULT_HUE 85   /* HSV_GREEN; used by every non-rain effect and the layer tint */
#define RGB_MATRIX_DEFAULT_SAT 255
#define RGB_MATRIX_DEFAULT_VAL 120  /* upstream cap is 150 (info.json max_brightness) */
#define RGB_MATRIX_DEFAULT_SPD 127

/* ---- EXPERIMENT ONLY: 128x64 SH1106 panels. Built with -DSHAWN_OLED_SH1106 ---- */
#ifdef SHAWN_OLED_SH1106
#    define OLED_DISPLAY_128X64
#    define OLED_IC OLED_IC_SH1106
#endif

/* ---- Vial ---- */
#define VIAL_KEYBOARD_UID {0xE7, 0xA4, 0xAE, 0xE2, 0x54, 0x75, 0x60, 0xED}  /* unique to this build (random) */
/* unlock combo: hold the two top-left keys of the LEFT half (matrix 0,0 and 0,1) while pressing "Unlock" in Vial */
#define VIAL_UNLOCK_COMBO_ROWS { 0, 0 }
#define VIAL_UNLOCK_COMBO_COLS { 0, 1 }
/* all 8 Iris layers editable in Vial */
#define DYNAMIC_KEYMAP_LAYER_COUNT 8

/* NKRO on at first boot (and on a one-time magic bump). NK_TOGG / NK_ON / NK_OFF still work. */
#define NKRO_DEFAULT_ON true


/* ---- I2C OLED (SSD1306 128x32 portrait; -DSHAWN_OLED_SH1106 = 128x64 SH1106 fallback) ---- */
#ifdef OLED_ENABLE
#    define I2C_DRIVER I2CD0      /* Blok GP16 = I2C0 SDA, GP17 = I2C0 SCL */
#    define I2C1_SDA_PIN D1       /* Pro Micro D1 (SDA) -> converter -> GP16 */
#    define I2C1_SCL_PIN D0       /* Pro Micro D0 (SCL) -> converter -> GP17 */
#    define OLED_I2C_TIMEOUT 20   /* absent OLED costs one 20 ms timeout at boot, once */
#    define OLED_UPDATE_INTERVAL 50
#    define SPLIT_WPM_ENABLE
#endif
