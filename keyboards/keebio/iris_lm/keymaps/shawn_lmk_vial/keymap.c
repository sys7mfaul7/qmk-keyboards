// Copyright 2026 sys7mfaul7
// SPDX-License-Identifier: GPL-2.0-or-later
//
// Keebio Iris LM-K Rev. 1 (STM32G431, Kailh Choc) + Vial. Same key layout, layers, tap defaults and RGB defaults
// as the Iris Rev. 6b / Rev. 8 builds (keep keymap_layers_5.inc in sync with shawn_lulu_vial). The LM-K Rev. 1
// LAYOUT macro and matrix are identical to the other 6-column Iris boards, so the layers are unchanged.
// Based on the Boardsource Lulu58 "shawn_iris" layout.
// The Iris has 3 thumb keys per side, the Lulu has 4: the Lulu's two extra outer keys (matrix 4,1 and 9,1,
// LGUI/RGUI on the base layer) are simply not present here. Every other key keeps its matrix position.
#include QMK_KEYBOARD_H
#ifdef QMK_SETTINGS
#    include "qmk_settings.h"
#endif

enum layers {
    _BASE = 0,
    _SYM_NUM = 1,
    _NAV_FN = 2,
    _MOUSE = 3,
    _FN_KEYPAD = 4,
};

/* MTRX = "reset RGB to solid cyan". QK_KB_0 is Vial custom keycode #0 (USER00 in the Lulu .vil). */
enum custom_keycodes { MTRX = QK_KB_0 };

#include "keymap_layers_5.inc"

#ifdef QMK_SETTINGS
/* Old native QMK Iris defaults (and stock qmk_settings_reset() when TAPPING_TERM is 200).
   Vial's QMK Settings "Reset" button also lands here. */
static void apply_recommended_tapping_defaults(void) {
    uint16_t tt = 200, qt = 200, ft = 0;
    uint8_t  off = 0;
    qmk_settings_set(7, &tt, sizeof(tt));
    qmk_settings_set(25, &qt, sizeof(qt));
    qmk_settings_set(27, &ft, sizeof(ft));
    qmk_settings_set(22, &off, sizeof(off)); /* permissive hold */
    qmk_settings_set(23, &off, sizeof(off)); /* hold on other key press */
    qmk_settings_set(24, &off, sizeof(off)); /* retro tapping */
    qmk_settings_set(26, &off, sizeof(off)); /* chordal hold */
}
#endif

/* Force Num Lock ON once per boot or USB resume, so the keypad works on
   any host. After the first host LED report (plus a short settle), or
   1500 ms if the host never sends one, tap KC_NUM if Num Lock is off.
   Do not enforce again until the next arm, so the user can turn it off.
   defer_exec is not used: it needs DEFERRED_EXEC_ENABLE and would cost
   more flash than this board has to spare. */
static uint8_t  numlock_done;
static uint8_t  numlock_saw_led;
static uint16_t numlock_t0;

static void numlock_force_arm(void) {
    numlock_done    = 0;
    numlock_saw_led = 0;
    numlock_t0      = timer_read();
}

bool led_update_user(led_t led_state) {
    (void)led_state;
    if (!numlock_saw_led) {
        numlock_saw_led = 1;
        numlock_t0      = timer_read();
    }
    return true;
}

void housekeeping_task_user(void) {
    if (numlock_done || !is_keyboard_master()) {
        return;
    }
    if (timer_elapsed(numlock_t0) < (numlock_saw_led ? 200 : 1500)) {
        return;
    }
    numlock_done = 1;
    if (!host_keyboard_led_state().num_lock) {
        /* Equivalent to tap_code(KC_NUM) with delay 0, but does not pull in the
           QMK Settings tap_code wrapper (saves flash on the 6b). */
        register_code(KC_NUM);
        unregister_code(KC_NUM);
    }
}

void suspend_wakeup_init_user(void) {
    numlock_force_arm();
}

#ifdef RGB_MATRIX_ENABLE
#    define SHAWN_THEME_MAGIC 0x43594E32 /* "CYN2": cyan, old-QMK tap defaults, NKRO on */

static void apply_cyan_theme(void) {
    rgb_matrix_enable();
    rgb_matrix_mode(RGB_MATRIX_SOLID_COLOR);
    rgb_matrix_sethsv(128, 255, 120); /* HSV_CYAN, same brightness cap as the previous green theme */
    rgb_matrix_set_speed(127);
}

static void disable_underglow_leds(void) {
    /* 6 underglow LEDs per half (LED_FLAG_UNDERGLOW). On Rev. 8 and the LM-K they are interleaved with the per-key
       LEDs in the 34-LED chain (keyboard.json), so match on the flag, never on the index.
       Leave per-key flags alone. */
    for (uint8_t i = 0; i < RGB_MATRIX_LED_COUNT; i++) {
        if (HAS_FLAGS(g_led_config.flags[i], LED_FLAG_UNDERGLOW)) {
            g_led_config.flags[i] = LED_FLAG_NONE;
        }
    }
}

static void apply_nkro_on(void) {
    keymap_config.nkro = true;
    eeconfig_update_keymap(&keymap_config);
}

void eeconfig_init_user(void) {
    apply_cyan_theme();
    apply_nkro_on();
#    ifdef QMK_SETTINGS
    apply_recommended_tapping_defaults();
#    endif
    eeconfig_update_user(SHAWN_THEME_MAGIC);
}

void keyboard_post_init_user(void) {
    disable_underglow_leds();
    if (eeconfig_read_user() != SHAWN_THEME_MAGIC) {
        apply_cyan_theme();
        apply_nkro_on();
#    ifdef QMK_SETTINGS
        apply_recommended_tapping_defaults();
#    endif
        eeconfig_update_user(SHAWN_THEME_MAGIC);
    }
    numlock_force_arm();
}

/* Keep underglow pixels black even if an effect or Vial lighting tab tries to paint them. */
bool rgb_matrix_indicators_advanced_user(uint8_t led_min, uint8_t led_max) {
    for (uint8_t i = led_min; i < led_max; i++) {
        if (g_led_config.flags[i] == LED_FLAG_NONE) {
            rgb_matrix_set_color(i, 0, 0, 0);
        }
    }
    /* Also walk known underglow indices in case flags were already cleared (led_min/max may miss a slice). */
    for (uint8_t i = 0; i < RGB_MATRIX_LED_COUNT; i++) {
        if (g_led_config.flags[i] == LED_FLAG_NONE) {
            rgb_matrix_set_color(i, 0, 0, 0);
        }
    }
    return false;
}
#endif

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
#ifdef RGB_MATRIX_ENABLE
    if (keycode == MTRX && record->event.pressed) {
        apply_cyan_theme();
        return false;
    }
#endif
#ifndef MAGIC_ENABLE
    /* MAGIC_ENABLE is off, as in the Rev. 6b build (it had to be there).
       Handle only the NKRO keycodes so NK_TOGG / NK_ON / NK_OFF still work. */
    if (record->event.pressed) {
        switch (keycode) {
            case QK_MAGIC_NKRO_ON:
                clear_keyboard();
                keymap_config.nkro = true;
                eeconfig_update_keymap(&keymap_config);
                clear_keyboard();
                return false;
            case QK_MAGIC_NKRO_OFF:
                clear_keyboard();
                keymap_config.nkro = false;
                eeconfig_update_keymap(&keymap_config);
                clear_keyboard();
                return false;
            case QK_MAGIC_TOGGLE_NKRO:
                clear_keyboard();
                keymap_config.nkro = !keymap_config.nkro;
                eeconfig_update_keymap(&keymap_config);
                clear_keyboard();
                return false;
        }
    }
#endif
    return true;
}
