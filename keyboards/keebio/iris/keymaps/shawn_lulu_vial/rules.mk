# Keebio Iris Rev. 6b (ATmega32U4) + Vial, Lulu layout. Flash and EEPROM are tight: see README.
VIA_ENABLE = yes
VIAL_ENABLE = yes
VIALRGB_ENABLE = yes
LTO_ENABLE = yes
QMK_SETTINGS = yes         # Vial QMK Settings tab (tap-hold). 40 B EEPROM; needs 7 layers (see config.h).
TAP_DANCE_ENABLE = no
COMBO_ENABLE = no
KEY_OVERRIDE_ENABLE = no
DYNAMIC_MACRO_ENABLE = no
CONSOLE_ENABLE = no
COMMAND_ENABLE = no
CAPS_WORD_ENABLE = no
LAYER_LOCK_ENABLE = no
REPEAT_KEY_ENABLE = no
MOUSEKEY_ENABLE = no       # must drop to fit QMK_SETTINGS + NKRO in 28672 (saves ~1.7 KB); layer 3 mouse keys are inert
RGB_MATRIX_ENABLE = yes
ENCODER_ENABLE = no        # encoder map would cost 32 B EEPROM with 8 layers (or 28 B with 7).

NKRO_ENABLE = yes         # on by default via NKRO_DEFAULT_ON; toggle keys still work
