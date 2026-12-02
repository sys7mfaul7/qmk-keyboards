# Keebio Iris LM-K Rev. 1 (STM32G431) + Vial, Lulu layout. Same feature set as the Iris 6b/Rev 8 builds.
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
# Unused keycode handlers (kept off to match the Iris 6b/Rev 8 builds). The layout has no
# Space Cadet or Grave Escape keys. MAGIC is off (saves ~510 B); NK_TOGG / NK_ON /
# NK_OFF are handled in keymap.c so they still work. Vial's magic flags still work.
GRAVE_ESC_ENABLE = no
SPACE_CADET_ENABLE = no
MAGIC_ENABLE = no
MOUSEKEY_ENABLE = yes      # layer 3 mouse keys
RGB_MATRIX_ENABLE = yes
ENCODER_ENABLE = no        # the LM-K Rev. 1 has no encoders (none in keyboard.json); the Iris LM-G does.

NKRO_ENABLE = yes         # on by default via NKRO_DEFAULT_ON; toggle keys still work
