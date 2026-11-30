// Copyright 2026 Shawn Tolley
// SPDX-License-Identifier: GPL-2.0-or-later
// Stock QMK I2C OLED UI for the Lulu's 4-pin OLED (SSD1306 128x32, or SH1106 fallback) mounted in PORTRAIT:
// 5 characters x 16 lines. Master (USB) half: layer, default layer, locks, mods, RGB, WPM.
// Other half: slow Matrix-style glyph rain + layer + WPM. An absent/failed OLED makes oled_init() return false after ONE
// short I2C timeout (OLED_I2C_TIMEOUT 20 ms); oled_task() then does nothing, so boot and key scanning are never affected.
#include QMK_KEYBOARD_H

#ifdef OLED_ENABLE
#    include <stdio.h>
#    include <string.h>

static const char *const oled_layer_names[8] = {"BASE", "SYM", "NAV", "MOUSE", "FNKEY", "GAME", "GNAV", "RGB"};

/* Both halves use 270 (hardware test 2026-11-28: left at 270 upright, right at 90 was upside down). -DSHAWN_OLED_FLIP -> 90 both. */
oled_rotation_t oled_init_user(oled_rotation_t rotation) {
    (void)rotation;
#    ifdef SHAWN_OLED_FLIP
    return OLED_ROTATION_90;
#    else
    return OLED_ROTATION_270;
#    endif
}

static void row(uint8_t r, const char *s, bool invert) {
    char b[6];
    snprintf(b, sizeof(b), "%-5.5s", s);
    oled_set_cursor(0, r);
    oled_write(b, invert);
}

/* two independently-inverted 2-letter tags on one line, e.g. "SH CT" */
static void row2(uint8_t r, const char *a, bool ia, const char *b, bool ib) {
    oled_set_cursor(0, r);
    oled_write(a, ia);
    oled_write(" ", false);
    oled_write(b, ib);
}

/* Matrix-style digital rain in `rows` text lines starting at line r0, 5 columns, ~6 Hz. */
static void rain(uint8_t r0, uint8_t rows) {
    uint32_t step = timer_read32() / 160;
    for (uint8_t r = 0; r < rows; r++) {
        char line[6];
        for (uint8_t c = 0; c < 5; c++) {
            int32_t d = (int32_t)((step + c * 5u) % (rows + 6u)) - (int32_t)r;
            if (d >= 0 && d < 4) {
                uint32_t hsh = (c * 2654435761u) ^ ((r + step / 3) * 40503u);
                line[c]      = (d == 0) ? '#' : (char)('0' + ((hsh >> 8) % 43));
            } else {
                line[c] = ' ';
            }
        }
        line[5] = 0;
        row(r0 + r, line, false);
    }
}

/* Master (USB) half, 16 lines: 0-8 status, 9-15 rain. */
static void draw_master(void) {
    char    b[8];
    uint8_t hi  = get_highest_layer(layer_state | default_layer_state);
    uint8_t def = get_highest_layer(default_layer_state);
    led_t   l   = host_keyboard_led_state();
    uint8_t m   = get_mods() | get_oneshot_mods();

    row(0, hi < 8 ? oled_layer_names[hi] : "?", true);
    snprintf(b, sizeof(b), "L%u D%u", hi, def);
    row(1, b, false);
    row(2, "CAPS", l.caps_lock);
    row(3, "NUM", l.num_lock);
    row(4, "SCRL", l.scroll_lock);
    row2(5, "SH", m & MOD_MASK_SHIFT, "CT", m & MOD_MASK_CTRL);
    row2(6, "AL", m & MOD_MASK_ALT, "GU", m & MOD_MASK_GUI);
#    ifdef RGB_MATRIX_ENABLE
    snprintf(b, sizeof(b), "%s%u", rgb_matrix_is_enabled() ? "ON " : "OFF", (unsigned)rgb_matrix_get_mode());
    row(7, b, false);
#    endif
#    ifdef WPM_ENABLE
    snprintf(b, sizeof(b), "W%3u", get_current_wpm());
    row(8, b, false);
#    endif
    rain(9, 7);
}

/* Non-USB half: side, big rain area, layer, WPM. */
static void draw_other(void) {
    char    b[8];
    uint8_t hi = get_highest_layer(layer_state | default_layer_state);

    row(0, "LULU", false);
    row(1, is_keyboard_left() ? "LEFT" : "RIGHT", true);
    rain(2, 8);
    row(10, "LAYER", false);
    row(11, hi < 8 ? oled_layer_names[hi] : "?", true);
#    ifdef WPM_ENABLE
    row(13, "WPM", false);
    snprintf(b, sizeof(b), "%u", get_current_wpm());
    row(14, b, false);
#    endif
}

bool oled_task_user(void) {
    if (is_keyboard_master()) {
        draw_master();
    } else {
        draw_other();
    }
    return false; /* we draw everything; skip the stock landscape layer/logo renderer in lulu.c */
}
#endif
