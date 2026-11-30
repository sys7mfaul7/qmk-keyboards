# Pure QMK (no VIA/Vial): all 8 layers compiled in, LT(n,kc) works for n up to 15.
# Usage (avr target + RP2040 Pro Micro-footprint converter):
#   qmk compile -c -kb boardsource/lulu/avr -km shawn_iris -e CONVERT_TO=blok \
#       -e EXTRAFLAGS=-DINIT_EE_HANDS_LEFT      (or -DINIT_EE_HANDS_RIGHT for the other half)
#   add -e SHAWN_MINIMAL=yes for the no-RGB fallback; -e SHAWN_OLED=yes for I2C OLED builds.
VIA_ENABLE = no
VIAL_ENABLE = no
ENCODER_ENABLE = yes

# I2C OLED (SSD1306/SH1106) is optional: -e SHAWN_OLED=yes
ifeq ($(strip $(SHAWN_OLED)),yes)
    OLED_ENABLE = yes
else
    OLED_ENABLE = no
endif

ifeq ($(strip $(SHAWN_MINIMAL)),yes)
    RGB_MATRIX_ENABLE = no
else
    RGB_MATRIX_ENABLE = yes
endif

# NOTE: keyboards/boardsource/lulu/avr/rules.mk was edited to add lib/oled.c only when OLED_ENABLE=yes
# (stock file adds it unconditionally and it fails to compile with OLED off).

ifeq ($(strip $(OLED_ENABLE)),yes)
    SRC += shawn_oled.c
    WPM_ENABLE = yes
endif
