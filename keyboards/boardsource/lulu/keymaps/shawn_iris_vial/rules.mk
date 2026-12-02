# Vial build of the shawn_iris layout for boardsource/lulu/avr + CONVERT_TO=blok (Pro Micro-footprint RP2040).
VIA_ENABLE = yes
VIAL_ENABLE = yes
VIALRGB_ENABLE = yes          # live RGB matrix effect / hue / sat / val / speed from the Vial "Lighting" tab
ENCODER_ENABLE = yes
ENCODER_MAP_ENABLE = yes      # encoders editable in Vial
RGB_MATRIX_ENABLE = yes
NKRO_ENABLE = yes            # on by default via NKRO_DEFAULT_ON; toggle keys still work


# I2C OLED: build with -e SHAWN_OLED=yes (default off)
ifeq ($(strip $(SHAWN_OLED)),yes)
    OLED_ENABLE = yes
else
    OLED_ENABLE = no
endif

ifeq ($(strip $(OLED_ENABLE)),yes)
    SRC += shawn_oled.c
    WPM_ENABLE = yes
endif
