CONSOLE_ENABLE = no
COMMAND_ENABLE = no
ORYX_ENABLE = yes
RGB_MATRIX_CUSTOM_KB = yes
SPACE_CADET_ENABLE = no
CAPS_WORD_ENABLE = yes
COMBO_ENABLE = yes

# Intercept raw_hid_receive when ORYX_ENABLE=yes so custom audio spectrum HID
# packets (0xA5) coexist with ZSA Keymapp / Oryx Live Training without symbol collision.
ifeq ($(strip $(ORYX_ENABLE)), yes)
    LDFLAGS += -Wl,--wrap=raw_hid_receive
endif
