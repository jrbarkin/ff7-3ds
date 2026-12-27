CC=$(DEVKITARM)/bin/arm-none-eabi-gcc
CTRU=$(DEVKITPRO)/libctru
all: preservetest.3dsx
preservetest.elf: preservetest.c preserve_asm.S
	$(CC) -march=armv6k -mtune=mpcore -mfloat-abi=hard -mfpu=vfp -mtp=soft -O1 -I$(CTRU)/include -specs=3dsx.specs -o $@ $^ -L$(CTRU)/lib -lctru -lm
preservetest.3dsx: preservetest.elf
	$(DEVKITPRO)/tools/bin/3dsxtool $< $@
