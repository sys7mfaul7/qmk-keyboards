// VIAL build. Same layers as shawn_iris (QMK). Auto-generated from keebio_iris_rev6_20250131.json (QMK Configurator export, keebio/iris/rev6).
// Mapping to boardsource/lulu (58 keys): Lulu[0:50] = Iris[0:50] (inner keys incl.);
// Lulu thumbs: [50]=KC_NO (extra outer), [51:54]=Iris[50:53], [54:57]=Iris[53:56], [57]=KC_NO (extra outer).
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

/* MTRX = "reset RGB to Matrix green rain" (replaces the old Iris BL_BRTG key on layer 7).
   QK_KB_0 is the slot Vial exposes as custom keycode #0, so the same name works in QMK and Vial builds. */
enum custom_keycodes { MTRX = QK_KB_0 };

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    // 0: Base QWERTY (Iris layer 0)
    [_BASE] = LAYOUT(
                KC_MINS,            KC_1,            KC_2,            KC_3,            KC_4,            KC_5,              KC_6,            KC_7,            KC_8,            KC_9,            KC_0,          KC_EQL,
                 KC_TAB,            KC_Q,            KC_W,            KC_E,            KC_R,            KC_T,              KC_Y,            KC_U,            KC_I,            KC_O,            KC_P,          KC_TAB,
        LGUI_T(KC_BSLS),            KC_A,            KC_S,            KC_D,            KC_F,            KC_G,              KC_H,            KC_J,            KC_K,            KC_L,         KC_SCLN, RGUI_T(KC_QUOT),
                KC_LCTL,            KC_Z,            KC_X,            KC_C,            KC_V,            KC_B,          KC_ESC,          KC_ENT,            KC_N,            KC_M,         KC_COMM,          KC_DOT,         KC_SLSH,         KC_RCTL,
                                              XXXXXXX,         KC_LALT,         KC_LSFT,    LT(1,KC_SPC),     LT(2,KC_BSPC),         KC_RSFT,         KC_RALT,         XXXXXXX
    ),
    // 1: Numpad / symbols / F1-F10
    [_SYM_NUM] = LAYOUT(
                LSFT(KC_MINS),         KC_F1,         KC_F2,         KC_F3,         KC_F4,         KC_F5,           KC_F6,         KC_F7,         KC_F8,         KC_F9,        KC_F10,KC_PEQL,       
              LSFT(KC_TAB),LSFT(KC_GRV),           KC_P7,         KC_P8,         KC_P9,         KC_P0,LSFT(KC_LBRC),          KC_LBRC,KC_RBRC,       LSFT(KC_RBRC), KC_PSCR,       KC_TAB,        
              LGUI_T(KC_BSLS),        KC_GRV,         KC_P4,         KC_P5,         KC_P6,        KC_SPC,         _______,       _______,       _______,       _______,LSFT(KC_SCLN), RGUI_T(KC_QUOT),
              KC_LCTL,KC_COMM,                KC_P1,         KC_P2,         KC_P3,       KC_PDOT,       _______,       _______,LSFT(KC_COMM), LSFT(KC_9),    LSFT(KC_0),    LSFT(KC_DOT),  KC_SLSH,       KC_RCTL,       
                                        XXXXXXX,QK_BOOT,              _______,       _______,   LT(3,KC_BSPC),       _______,       _______,       XXXXXXX
    ),
    // 2: Nav / F1-F10 / clipboard / keypad + = - on Q/A/Z
    [_NAV_FN] = LAYOUT(
              _______,         KC_F1,         KC_F2,         KC_F3,         KC_F4,         KC_F5,           KC_F6,         KC_F7,         KC_F8,         KC_F9,        KC_F10,LSFT(KC_EQL),  
              _______, KC_PPLS,       LSFT(KC_LBRC),       KC_LBRC,KC_RBRC,       LSFT(KC_RBRC),       RCTL(KC_C),       KC_PGDN,       KC_PGUP,    RCTL(KC_X),    RCTL(KC_V),LSFT(KC_TAB),  
              LGUI_T(KC_BSLS),       KC_PEQL,       KC_LALT,       KC_LCTL,KC_LSFT,       KC_BSPC,                KC_LEFT,       KC_DOWN,         KC_UP,       KC_RGHT,         MO(4),RGUI_T(KC_QUOT),
              _______,  KC_PMNS,LSFT(KC_COMM),      LSFT(KC_9),    LSFT(KC_0),    LSFT(KC_DOT),         _______,       _______,        KC_DEL,       KC_HOME,        KC_END,       KC_BSPC,    RCTL(KC_Z),       _______,
                                        XXXXXXX,       _______,       _______,   LT(3,KC_SPC),         _______,       _______,QK_BOOT,              XXXXXXX
    ),
    // 3: F11-F20 / mouse (both inner thumbs, either order)
    [_MOUSE] = LAYOUT(
                DF(5),        KC_F11,        KC_F12,        KC_F13,        KC_F14,        KC_F15,          KC_F16,        KC_F17,        KC_F18,        KC_F19,        KC_F20,       _______,
              _______,       _______,       _______,       _______,       _______,       _______,         MS_WHLL,       MS_WHLD,       MS_WHLU,       MS_WHLR,       _______,       _______,
              _______,       MS_BTN3,       MS_ACL2,       MS_ACL1,       MS_ACL0,       MS_BTN1,         MS_LEFT,       MS_DOWN,         MS_UP,       MS_RGHT,       _______,       _______,
              _______,       _______,       _______,       _______,       _______,       MS_BTN2,       _______,       _______, RCTL(KC_PEQL), RCTL(KC_PPLS), RCTL(KC_PMNS),       _______,       _______,       _______,
                                        XXXXXXX,       _______,       _______,       _______,         _______,       _______,       _______,       XXXXXXX
    ),
    // 4: F-keys / keypad ops (MO(4) from layer 2)
    [_FN_KEYPAD] = LAYOUT(
        _______,   KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,     KC_F6,   KC_F7,   KC_F8,   KC_F9,  KC_F10,  KC_NUM,
        _______, _______, _______, _______, _______, _______,    KC_DLR, KC_COMM,  KC_DOT, KC_HASH, KC_PERC, _______,
        _______, _______, _______, _______, _______, _______,   KC_PEQL, KC_PPLS, KC_PMNS, KC_PAST, KC_PSLS, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, KC_QUES, _______,
                      XXXXXXX, _______, _______, _______,   _______, _______, _______, XXXXXXX
    ),
    // 5: Game (DF(5) from L3)
    [_GAME] = LAYOUT(
        _______, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,      KC_1,    KC_2,    KC_3,    KC_4,    KC_5,  KC_ESC,
        XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,      KC_R,    KC_Q,    KC_W,    KC_E,    KC_T,  KC_TAB,
        XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,      KC_F,    KC_A,    KC_S,    KC_D,    KC_G,   MO(6),
        XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,   DF(0),  KC_ENT,    KC_V,    KC_Z,    KC_X,    KC_C,    KC_B, KC_LCTL,
                      XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,    KC_SPC, KC_LSFT, KC_LALT, XXXXXXX
    ),
    // 6: Game nav (MO(6) from L5)
    [_GAME_NAV] = LAYOUT(
        _______, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,      KC_6,    KC_7,    KC_8,    KC_9,    KC_0, _______,
        XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,   _______, KC_PGDN,   KC_UP, KC_PGUP, _______, _______,
        XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,   _______, KC_LEFT, KC_DOWN, KC_RGHT, _______, _______,
        XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, _______, _______, KC_HOME, _______,  KC_END, _______, _______,
                      XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,   KC_BSPC, _______, _______, XXXXXXX
    ),
    // 7: RGB / magic / boot (DF(7) from L1,L2)
    [_RGB_SYS] = LAYOUT(
        _______, _______, _______, _______, _______, _______,   _______, _______, _______, _______, _______, _______,
        CG_RSWP, AG_LSWP, AG_RSWP, AG_SWAP, CG_SWAP,   NK_ON,   RM_SPDU, RM_VALU, RM_VALU, RM_SATU, RM_HUEU, _______,
        _______, _______, _______,  GU_OFF,   GU_ON, NK_TOGG,   RM_PREV, RM_TOGG, RM_TOGG, RM_NEXT, RM_NEXT,     MTRX,
        CG_RNRM, AG_LNRM, AG_RNRM, AG_NORM, CG_NORM,  NK_OFF, QK_BOOT, QK_BOOT, RM_SPDD, RM_VALD, RM_VALD, RM_SATD, RM_HUED, _______,
                      XXXXXXX, _______, _______, _______,   _______, _______, _______, XXXXXXX
    )
};


#ifdef ENCODER_MAP_ENABLE
/* Encoder 0 = left half, encoder 1 = right half (same as stock Lulu: VOL on left, PGUP/PGDN on right).
   Layers other than base are transparent. Editable live in Vial (Keymap tab -> encoders). */
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [0] = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(KC_PGUP, KC_PGDN) },
    [1] = { ENCODER_CCW_CW(KC_TRNS, KC_TRNS), ENCODER_CCW_CW(KC_TRNS, KC_TRNS) },
    [2] = { ENCODER_CCW_CW(KC_TRNS, KC_TRNS), ENCODER_CCW_CW(KC_TRNS, KC_TRNS) },
    [3] = { ENCODER_CCW_CW(KC_TRNS, KC_TRNS), ENCODER_CCW_CW(KC_TRNS, KC_TRNS) },
    [4] = { ENCODER_CCW_CW(KC_TRNS, KC_TRNS), ENCODER_CCW_CW(KC_TRNS, KC_TRNS) },
    [5] = { ENCODER_CCW_CW(KC_TRNS, KC_TRNS), ENCODER_CCW_CW(KC_TRNS, KC_TRNS) },
    [6] = { ENCODER_CCW_CW(KC_TRNS, KC_TRNS), ENCODER_CCW_CW(KC_TRNS, KC_TRNS) },
    [7] = { ENCODER_CCW_CW(KC_TRNS, KC_TRNS), ENCODER_CCW_CW(KC_TRNS, KC_TRNS) },
};
#endif

/* OLED UI lives in shawn_oled.c */


/* ---- Matrix green theme ---- */
#ifdef RGB_MATRIX_ENABLE
#    define SHAWN_THEME_MAGIC 0x4D545232 /* "MTR2": re-apply theme once and turn NKRO on */

static void apply_matrix_theme(void) {
    rgb_matrix_enable_noeeprom();
    rgb_matrix_mode_noeeprom(RGB_MATRIX_DIGITAL_RAIN);
    rgb_matrix_sethsv_noeeprom(85, 255, 120);
    rgb_matrix_set_speed_noeeprom(127);
    // persist via the normal EEPROM-writing setters
    rgb_matrix_enable();
    rgb_matrix_mode(RGB_MATRIX_DIGITAL_RAIN);
    rgb_matrix_sethsv(85, 255, 120);
    rgb_matrix_set_speed(127);
}

// Fresh / cleared EEPROM (EE_CLR or first ever boot)
static void apply_nkro_on(void) {
    keymap_config.nkro = true;
    eeconfig_update_keymap(&keymap_config);
}

void eeconfig_init_user(void) {
    apply_matrix_theme();
    apply_nkro_on();
    eeconfig_update_user(SHAWN_THEME_MAGIC);
}

// Boards that already had EEPROM from other firmware (Vial/default UF2) never hit
// eeconfig_init_user, so apply the theme once if our marker is missing.
void keyboard_post_init_user(void) {
    if (eeconfig_read_user() != SHAWN_THEME_MAGIC) {
        apply_matrix_theme();
        apply_nkro_on();
        eeconfig_update_user(SHAWN_THEME_MAGIC);
    }
}

/* Underglow (LED_FLAG_UNDERGLOW, 6 LEDs per half, LED indices 0-5 left and 35-40 right).
   ROOT CAUSE of the dark right underglow: QMK calls this hook with (led_min, led_max) = the LED slice for render
   iteration (iter-1). DIGITAL_RAIN renders everything in ONE call (iter 0), and for iter 0 the slice is
   RGB_MATRIX_LED_PROCESS_LIMIT = 14 LEDs, i.e. 0..14. On the left half that contains underglow 0-5, so it lit; on the
   right half QMK clamps min up to 35 while max stays 14, giving an EMPTY slice (35..14), so the right underglow was never
   painted. Fix: ignore led_min/led_max and walk every LED; rgb_matrix_set_color() already drops indices that belong
   to the other half, so each half paints exactly its own 35. Repainting on every iteration is cheap and harmless.
   Diagnostic build (-DSHAWN_LED_DIAG): every LED of the half is lit regardless of flags/effects:
   local LED 0 red, local 1-5 white, local 6.. dim blue. */
bool rgb_matrix_indicators_advanced_user(uint8_t led_min, uint8_t led_max) {
    (void)led_min;
    (void)led_max;
#ifdef SHAWN_LED_DIAG
    for (uint8_t i = 0; i < RGB_MATRIX_LED_COUNT; i++) {
        uint8_t li = (i < 35) ? i : (uint8_t)(i - 35);
        if (li == 0)      rgb_matrix_set_color(i, 255, 0, 0);
        else if (li < 6)  rgb_matrix_set_color(i, 255, 255, 255);
        else              rgb_matrix_set_color(i, 0, 0, 40);
    }
    return false;
#else
    static const uint8_t layer_hue[] = {0, 85, 70, 60, 100, 40, 95, 110}; // BASE,SYM,NAV,MOUSE,FN,GAME,GAME_NAV,RGB_SYS
    uint8_t layer = get_highest_layer(layer_state | default_layer_state);
    uint8_t mode  = rgb_matrix_get_mode();
    bool    rain  = (mode == RGB_MATRIX_DIGITAL_RAIN) || (mode == RGB_MATRIX_TYPING_HEATMAP);
    if ((layer == _BASE || layer > _RGB_SYS) && !rain) {
        return false; // other effects already drive underglow themselves
    }
    uint8_t v = rgb_matrix_get_val();
    rgb_t   tint = hsv_to_rgb((hsv_t){layer_hue[layer <= _RGB_SYS ? layer : 1], 255, v});
    uint8_t t = (uint8_t)(timer_read32() >> 4);
    for (uint8_t i = 0; i < RGB_MATRIX_LED_COUNT; i++) {
        if (!HAS_FLAGS(g_led_config.flags[i], LED_FLAG_UNDERGLOW)) {
            continue;
        }
        if (layer != _BASE && layer <= _RGB_SYS) {
            rgb_matrix_set_color(i, tint.r, tint.g, tint.b);
        } else {
            // base layer + rain effect: slow green shimmer, phase offset per LED so each half looks alive
            uint8_t g = scale8(sin8((uint8_t)(t + i * 37)), v);
            g = g < (v >> 3) ? (v >> 3) : g;
            rgb_matrix_set_color(i, 0, g, 0);
        }
    }
    return false;
#endif
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (keycode == MTRX && record->event.pressed) {
        apply_matrix_theme();
        return false;
    }
    return true;
}
#endif

