C_CODE = main.c
ASM_CODE = 
CLEAN = serial.bin

all: serial.bin

USER_BIN_FILE = serial
INSTALL_BINS = serial.bin

include $(BUILD_HELPERS)/Makefile.common
include $(BUILD_HELPERS)/Makefile.user
