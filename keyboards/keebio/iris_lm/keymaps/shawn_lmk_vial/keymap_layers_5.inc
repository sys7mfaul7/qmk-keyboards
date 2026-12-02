/* Trimmed from the Lulu .vil map for a 5-layer Iris candidate:
   layers 0-4 kept; game, game-nav, and RGB/system layers removed.
   L3 top-left default-layer-switch is KC_NO.
   Former MO(7)/TG(7) corners, each layer only changes its own side:
   L1 (0,0) is LSFT(KC_MINS) (underscore); L2 (5,0) is LSFT(KC_EQL) (plus);
   L2 (0,0) is KC_TRNS (passes through to base KC_MINS).
   QK_BOOT is on L1 left-outer thumb (matrix 4,2, base KC_LALT) and L2 right-outer
   thumb (matrix 9,2, base KC_RALT). */
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [0] = LAYOUT(
        KC_MINS,         KC_1,            KC_2,            KC_3,            KC_4,            KC_5,            KC_6,            KC_7,            KC_8,            KC_9,            KC_0,            KC_EQL,         
        KC_TAB,          KC_Q,            KC_W,            KC_E,            KC_R,            KC_T,            KC_Y,            KC_U,            KC_I,            KC_O,            KC_P,            KC_TAB,         
        LGUI_T(KC_BSLS), KC_A,            KC_S,            KC_D,            KC_F,            KC_G,            KC_H,            KC_J,            KC_K,            KC_L,            KC_SCLN,         RGUI_T(KC_QUOT),
        KC_LCTL,         KC_Z,            KC_X,            KC_C,            KC_V,            KC_B,            KC_ESC,          KC_ENT,          KC_N,            KC_M,            KC_COMM,         KC_DOT,          KC_SLSH,         KC_RCTL,        
        KC_LALT,         KC_LSFT,         LT(1,KC_SPC),    LT(2,KC_BSPC),   KC_RSFT,         KC_RALT
    ),
    [1] = LAYOUT(
        LSFT(KC_MINS),     LSFT(KC_1),      LSFT(KC_2),      LSFT(KC_3),      LSFT(KC_4),      LSFT(KC_5),      LSFT(KC_6),      LSFT(KC_7),      LSFT(KC_8),      KC_PPLS,         KC_PMNS,         KC_PEQL,        
        LSFT(KC_TAB),    LSFT(KC_GRV),    KC_P7,           KC_P8,           KC_P9,           KC_P0,           LSFT(KC_LBRC),   KC_LBRC,         KC_RBRC,         LSFT(KC_RBRC),   KC_PSCR,         KC_TAB,         
        LGUI_T(KC_BSLS), KC_GRV,          KC_P4,           KC_P5,           KC_P6,           KC_SPC,          _______,         _______,         _______,         _______,         LSFT(KC_SCLN),   RGUI_T(KC_QUOT),
        KC_LCTL,         KC_COMM,         KC_P1,           KC_P2,           KC_P3,           KC_PDOT,         _______,         _______,         LSFT(KC_COMM),   LSFT(KC_9),      LSFT(KC_0),      LSFT(KC_DOT),    KC_SLSH,         KC_RCTL,        
        QK_BOOT,         _______,         _______,         LT(3,KC_BSPC),   _______,         _______
    ),
    [2] = LAYOUT(
        KC_TRNS,           KC_F1,           KC_F2,           KC_F3,           KC_F4,           KC_F5,           KC_F6,           KC_F7,           KC_F8,           KC_F9,           KC_F10,          LSFT(KC_EQL),          
        _______,         _______,         LSFT(KC_LBRC),   KC_LBRC,         KC_RBRC,         LSFT(KC_RBRC),   RCTL(KC_C),      KC_PGDN,         KC_PGUP,         RCTL(KC_X),      RCTL(KC_V),      LSFT(KC_TAB),   
        LGUI_T(KC_BSLS), _______,         KC_LALT,         KC_LCTL,         KC_LSFT,         KC_BSPC,         KC_LEFT,         KC_DOWN,         KC_UP,           KC_RGHT,         MO(4),           RGUI_T(KC_QUOT),
        _______,         _______,         LSFT(KC_COMM),   LSFT(KC_9),      LSFT(KC_0),      LSFT(KC_DOT),    _______,         _______,         KC_DEL,          KC_HOME,         KC_END,          KC_BSPC,         RCTL(KC_Z),      _______,        
        _______,         _______,         LT(3,KC_SPC),    _______,         _______,         QK_BOOT
    ),
    [3] = LAYOUT(
        KC_NO,         KC_F11,        KC_F12,        KC_F13,        KC_F14,        KC_F15,        KC_F16,        KC_F17,        KC_F18,        KC_F19,        KC_F20,        _______,      
        _______,       _______,       _______,       _______,       _______,       _______,       MS_WHLL,       MS_WHLD,       MS_WHLU,       MS_WHLR,       _______,       _______,      
        _______,       MS_BTN3,       MS_ACL2,       MS_ACL1,       MS_ACL0,       MS_BTN1,       MS_LEFT,       MS_DOWN,       MS_UP,         MS_RGHT,       _______,       _______,      
        _______,       _______,       _______,       _______,       _______,       MS_BTN2,       _______,       _______,       RCTL(KC_PEQL), RCTL(KC_PPLS), RCTL(KC_PMNS), _______,       _______,       _______,      
        _______,       _______,       _______,       _______,       _______,       _______
    ),
    [4] = LAYOUT(
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______, KC_LSCR, KC_VOLD, KC_VOLU, KC_MUTE, _______, _______,
        _______, _______, _______, _______, _______, _______, MS_WHLL, MS_WHLD, MS_WHLU, MS_WHLR, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______
    )
};
