// Copyright 2026 sys7mfaul7
// SPDX-License-Identifier: GPL-2.0-or-later
//
// Keebio Iris (Rev. 6b, ATmega32U4) + Vial, same layout as the Boardsource Lulu58 "shawn_iris" layout.
// The layers in keymap_layers.inc are GENERATED from the live Lulu .vil by scripts/iris-vil-to-keymap.py.
// The Iris has 3 thumb keys per side, the Lulu has 4: the Lulu's two extra outer keys (matrix 4,1 and 9,1,
// LGUI/RGUI on the base layer) are simply not present here. Every other key keeps its matrix position.
#include QMK_KEYBOARD_H
#ifdef RGB_MATRIX_ENABLE
#    include "lib/lib8tion/lib8tion.h" /* sin8, scale8 */
#endif

enum layers {
    _BASE = 0,
    _SYM_NUM = 1,
    _NAV_FN = 2,
    _MOUSE = 3,
    _FN_KEYPAD = 4,
    _GAME = 5,
    _GAME_NAV = 6,
    _RGB_SYS = 7,
};

/* MTRX = "reset RGB to Matrix green rain". QK_KB_0 is Vial custom keycode #0 (USER00 in the Lulu .vil). */
enum custom_keycodes { MTRX = QK_KB_0 };

#include "keymap_layers.inc"

#ifdef RGB_MATRIX_ENABLE
/* ---- Matrix green theme ---- */
#    define SHAWN_THEME_MAGIC 0x4D545231 /* "MTR1": bump to re-apply the theme once on next boot */

static void apply_matrix_theme(void) {
    rgb_matrix_enable();
    rgb_matrix_mode(RGB_MATRIX_DIGITAL_RAIN);
    rgb_matrix_sethsv(85, 255, 120); /* HSV green */
    rgb_matrix_set_speed(127);
}

// Fresh / cleared EEPROM (EE_CLR or first ever boot)
void eeconfig_init_user(void) {
    apply_matrix_theme();
    eeconfig_update_user(SHAWN_THEME_MAGIC);
}

// Boards that already had EEPROM from other firmware (stock QMK) never hit eeconfig_init_user,
// so apply the theme once if our marker is missing.
void keyboard_post_init_user(void) {
    if (eeconfig_read_user() != SHAWN_THEME_MAGIC) {
        apply_matrix_theme();
        eeconfig_update_user(SHAWN_THEME_MAGIC);
    }
}

/* Underglow (LED_FLAG_UNDERGLOW: 6 LEDs per half). Same behaviour as the Lulu build: non-base layers tint the
   underglow per layer; on the base layer with rain/heatmap effects it shimmers green. Walks every LED because
   DIGITAL_RAIN renders in one pass (see the Lulu keymap for the full story). */
bool rgb_matrix_indicators_advanced_user(uint8_t led_min, uint8_t led_max) {
    (void)led_min;
    (void)led_max;
    static const uint8_t layer_hue[] = {0, 85, 70, 60, 100, 40, 95, 110}; // BASE,SYM,NAV,MOUSE,FN,GAME,GAME_NAV,RGB_SYS
    uint8_t layer = get_highest_layer(layer_state | default_layer_state);
    uint8_t mode  = rgb_matrix_get_mode();
    bool    rain  = (mode == RGB_MATRIX_DIGITAL_RAIN) || (mode == RGB_MATRIX_TYPING_HEATMAP);
    if ((layer == _BASE || layer > _RGB_SYS) && !rain) {
        return false; // other effects already drive underglow themselves
    }
    uint8_t v    = rgb_matrix_get_val();
    rgb_t   tint = hsv_to_rgb((hsv_t){layer_hue[layer <= _RGB_SYS ? layer : 1], 255, v});
    uint8_t t    = (uint8_t)(timer_read32() >> 4);
    for (uint8_t i = 0; i < RGB_MATRIX_LED_COUNT; i++) {
        if (!HAS_FLAGS(g_led_config.flags[i], LED_FLAG_UNDERGLOW)) {
            continue;
        }
        if (layer != _BASE && layer <= _RGB_SYS) {
            rgb_matrix_set_color(i, tint.r, tint.g, tint.b);
        } else {
            uint8_t g = scale8(sin8((uint8_t)(t + i * 37)), v);
            g         = g < (v >> 3) ? (v >> 3) : g;
            rgb_matrix_set_color(i, 0, g, 0);
        }
    }
    return false;
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (keycode == MTRX && record->event.pressed) {
        apply_matrix_theme();
        return false;
    }
    return true;
}
#endif
