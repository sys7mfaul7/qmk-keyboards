# Keebio Iris Rev. 6b (ATmega32U4) + Vial, Lulu layout. Flash and EEPROM are tight: see README.
VIA_ENABLE = yes
VIAL_ENABLE = yes
VIALRGB_ENABLE = yes
LTO_ENABLE = yes
QMK_SETTINGS = no          # needs ~1.5 KB flash and 40 B EEPROM; Lulu tap-hold settings are compiled in via config.h instead
TAP_DANCE_ENABLE = no
COMBO_ENABLE = no
KEY_OVERRIDE_ENABLE = no
DYNAMIC_MACRO_ENABLE = no
CONSOLE_ENABLE = no
COMMAND_ENABLE = no
CAPS_WORD_ENABLE = no
LAYER_LOCK_ENABLE = no
REPEAT_KEY_ENABLE = no
MOUSEKEY_ENABLE = yes      # the Lulu mouse layer (layer 3) uses it
RGB_MATRIX_ENABLE = yes
ENCODER_ENABLE = no        # 8 layers use every spare EEPROM byte; encoder storage would cost 32 B more. Encoders (if fitted) are inactive.
