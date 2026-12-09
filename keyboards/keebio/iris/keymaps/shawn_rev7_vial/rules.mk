# Keebio Iris Rev. 7 (ATmega32U4) + Vial, Lulu layout. Same feature set as the Rev. 6b 5-layer build; flash and EEPROM are tight.
VIA_ENABLE = yes
VIAL_ENABLE = yes
VIALRGB_ENABLE = yes
LTO_ENABLE = yes
QMK_SETTINGS = yes         # Vial QMK Settings tab (tap-hold). 40 B EEPROM; macros disabled (count/size 0).
TAP_DANCE_ENABLE = no
COMBO_ENABLE = no
KEY_OVERRIDE_ENABLE = no
DYNAMIC_MACRO_ENABLE = no
CONSOLE_ENABLE = no
COMMAND_ENABLE = no
CAPS_WORD_ENABLE = no
LAYER_LOCK_ENABLE = no
REPEAT_KEY_ENABLE = no
# Unused keycode handlers; default on and cost flash on 32U4. The layout has no
# Space Cadet or Grave Escape keys. MAGIC is off (saves ~510 B); NK_TOGG / NK_ON /
# NK_OFF are handled in keymap.c so they still work. Vial's magic flags still work.
GRAVE_ESC_ENABLE = no
SPACE_CADET_ENABLE = no
MAGIC_ENABLE = no
MOUSEKEY_ENABLE = yes      # layer 3 mouse keys
RGB_MATRIX_ENABLE = yes
ENCODER_ENABLE = no        # encoder map would cost 20 B EEPROM with 5 layers; not used.

NKRO_ENABLE = yes         # on by default via NKRO_DEFAULT_ON; toggle keys still work
