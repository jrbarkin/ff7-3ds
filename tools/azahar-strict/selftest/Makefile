# build inside the devkitARM image: see build.sh
CC=$(DEVKITARM)/bin/arm-none-eabi-gcc
CTRU=$(DEVKITPRO)/libctru
all: aligntest.3dsx
aligntest.elf: aligntest.c aligntest_asm.S
	$(CC) -march=armv6k -mtune=mpcore -mfloat-abi=hard -mfpu=vfp -mtp=soft -O1 -I$(CTRU)/include -specs=3dsx.specs -o $@ $^ -L$(CTRU)/lib -lctru -lm
aligntest.3dsx: aligntest.elf
	$(DEVKITPRO)/tools/bin/3dsxtool $< $@
