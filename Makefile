# FF7-3DS: the ff7-pc-decomp game code built natively for the Nintendo 3DS.
# Run inside the pinned devkitARM container: tools/dkp make -j16
#
#   make            link ff7-3ds.3dsx (the Homebrew Launcher build)
#   make cia        build ff7-3ds.cia (installable from the HOME Menu with FBI): needs makerom and bannertool,
#                   which the build container (tools/docker/Dockerfile) has
#   make compile    compile every object, no link (use -k to see all failures)
#   make objs FILES="game/src/lib/src/file/file.cpp port/3ds/shell_main.c"
#                   compile just those files
#   make clean

ifeq ($(strip $(DEVKITARM)),)
$(error DEVKITARM is not set: run through tools/dkp, see docs/build.md)
endif
include $(DEVKITARM)/3ds_rules

TARGET  := ff7-3ds
# Debug switches change compile flags, so each variant gets its own object directory: switching
# between release, MEMDEBUG=1 and EXTRA_DEFS builds never reuses stale objects.
# e.g. MEMDEBUG=1 EXTRA_DEFS="-DINPUT_TRACE" builds in build/target-memdebug-INPUT_TRACE.
empty   :=
space   := $(empty) $(empty)
VARIANT := $(strip $(if $(filter 1,$(O3DS_TEST)),o3dstest) $(if $(filter 1,$(MEMDEBUG)),memdebug) $(if $(filter 1,$(ALIGNCHECK)),aligncheck) $(if $(filter 1,$(SEMCHECK)),semcheck) $(if $(filter 1,$(BOUNDSCHECK)),boundscheck) $(subst -D,,$(EXTRA_DEFS)))
BUILD   := build/target$(if $(VARIANT),-$(subst =,_,$(subst $(space),-,$(VARIANT))))
TOOLS   := $(DEVKITPRO)/tools/bin

# Each area lists the decomp files it removes from the 3DS build, one path per line, in
# port/exclude/<area>.txt. A file is excluded only when the port replaces all of its uses.
EXCLUDES  := $(shell cat port/exclude/*.txt 2>/dev/null | sed -e 's/\#.*//' -e 's/[[:space:]]*$$//' | grep -v '^$$')
GAME_SRC  := $(filter-out $(EXCLUDES),$(shell find game/src -name '*.cpp' | LC_ALL=C sort))
PORT_C    := $(shell find port/3ds -name '*.c' | LC_ALL=C sort)
PORT_CXX  := $(shell find port/3ds -name '*.cpp' | LC_ALL=C sort)
# Vendored third-party C (single-file libraries), each with its license recorded in THIRD_PARTY_NOTICES.md.
TP_C      := $(shell find port/third_party -name '*.c' 2>/dev/null | LC_ALL=C sort)
SHADERS   := $(shell find port/shaders -name '*.v.pica' | LC_ALL=C sort)

SHADER_OBJS := $(patsubst port/shaders/%.v.pica,$(BUILD)/shaders/%_shbin.o,$(SHADERS))
SHADER_HDRS := $(patsubst port/shaders/%.v.pica,$(BUILD)/shaders/%_shbin.h,$(SHADERS))
OBJS := $(GAME_SRC:%=$(BUILD)/obj/%.o) $(PORT_C:%=$(BUILD)/obj/%.o) $(PORT_CXX:%=$(BUILD)/obj/%.o) \
        $(TP_C:%=$(BUILD)/obj/%.o) $(SHADER_OBJS)

ARCH    := -march=armv6k -mtune=mpcore -mfloat-abi=hard -mtp=soft
# x86 semantics the decomp relies on: signed char, wrapping signed arithmetic, type-punned
# loads, and code that tolerates reads near address zero.
COMMON  := $(ARCH) -O2 -g -mword-relocations -ffunction-sections -fdata-sections \
           -fsigned-char -fwrapv -fno-strict-aliasing -fno-delete-null-pointer-checks \
           -D__3DS__ -DFF7_3DS -include port/include/prelude.h
# make EXTRA_DEFS="-DGFX_DUMP_TEXTURES": extra preprocessor switches for debug builds.
COMMON  += $(EXTRA_DEFS)
# make O3DS_TEST=1 cia: a CIA that runs a New 3DS the way it runs Old 3DS games (268 MHz, no L2 cache, the 80 MB
# memory layout), under its own title id and name so it installs beside the normal build. The only Old 3DS test
# without an Old 3DS: Azahar doesn't scale time by model. docs/testing-azahar.md "Old 3DS".
ifeq ($(O3DS_TEST),1)
COMMON  += -DO3DS_TEST
endif
# make MEMDEBUG=1: heap checker (port/3ds/shell_memdebug.c) wrapping newlib's allocators.
MEMDEBUG_LDFLAGS :=
ifeq ($(MEMDEBUG),1)
COMMON  += -DFF7_3DS_MEMDEBUG
MEMDEBUG_LDFLAGS := -Wl,--wrap=_malloc_r,--wrap=_free_r,--wrap=_realloc_r,--wrap=_calloc_r,--wrap=_memalign_r \
                    -Wl,--wrap=malloc,--wrap=free,--wrap=calloc,--wrap=realloc
endif
# make ALIGNCHECK=1: GCC's -fsanitize=alignment on the decomp and the port. Every typed load or store through a
# misaligned pointer calls port/3ds/align_check.c, which logs it once per site ("ALIGN file:line ..." in
# ff7.log). x86 and Azahar accept misaligned accesses; the 3DS's ARM11 accepts them only for plain LDR/STR/LDRH/STRH
# and raises an alignment fault on VLDR/VSTR, LDRD/STRD and LDM/STM. tools/align_report.py maps each logged
# site to the release build's instructions and fails on the ones that would fault on hardware.
ifeq ($(ALIGNCHECK),1)
COMMON  += -DFF7_3DS_ALIGNCHECK -fsanitize=alignment
endif
# make SEMCHECK=1: GCC's -fsanitize=float-cast-overflow,shift-exponent,integer-divide-by-zero (and nothing else;
# -fwrapv defines signed overflow). The PC build's x86 code and ARM differ silently on these: MSVC's _ftol wraps an
# out-of-range float modulo 2^32 where ARM VFP saturates (an unsigned conversion of a negative float gives 0), x86
# masks a shift count to 5 bits where ARM uses 8, and x86 traps on a division by zero where ARM returns a value.
# port/3ds/sem_check.c holds the handlers and logs each site once ("SEMCHECK <kind> file:line:col ..." in ff7.log);
# tools/semcheck_report.py groups the lines. The same file's DIV0 hook (a log line per caller of a division by
# zero, behaviour unchanged) is in every build.
ifeq ($(SEMCHECK),1)
COMMON  += -DFF7_3DS_SEMCHECK -fsanitize=float-cast-overflow,shift-exponent,integer-divide-by-zero \
           -fsanitize-recover=float-cast-overflow,shift-exponent,integer-divide-by-zero
endif
# make BOUNDSCHECK=1: GCC's -fsanitize=bounds on the decomp. port/3ds/bounds_check.c logs every array index outside the
# declared array once per source line ("BOUNDS file:line ..." in ff7.log); tools/bounds_check.py --log judges them.
ifeq ($(BOUNDSCHECK),1)
COMMON  += -DFF7_3DS_BOUNDSCHECK
GAME_LAST := -fsanitize=bounds
endif
INCLUDE := -Iport/include -Iport/3ds -Igame/include -Igame/include/ff7 -Igame/include/lib \
           -Igame/include/decomp -I$(CTRULIB)/include -I$(DEVKITPRO)/portlibs/3ds/include \
           -Iport/third_party -I$(BUILD)/shaders
# The decomp relies on MSVC's global layout: some buffers are a 1-byte head global followed by a tail
# global, and some code indexes past one table into the next. Keep each file's globals contiguous and
# in declaration order: no per-variable data sections, no top-level reordering. tools/msvc_align.awk, run on
# the compiler's assembly, gives them MSVC's alignment, so their distances are the PC's.
# DECLARED_SIZES: GCC may not conclude anything from an array's declared size, since MSVC never did and many are
# declared too short. Without the first flag, a loop ends (or never ends) where the declared array does; without
# the second, strlen and strcmp of a short char array have a known result; without the third, a call that gets
# the address of one global is assumed not to write the next one. What no flag covers, tools/bounds_check.py finds.
DECLARED_SIZES := -fno-aggressive-loop-optimizations -fno-optimize-strlen -fno-ipa-modref
GAME_WARN     := -w
GAME_CXXFLAGS := $(COMMON) $(INCLUDE) -std=gnu++98 -fpermissive $(GAME_WARN) -fno-exceptions -fno-rtti \
                 -fno-data-sections -fno-toplevel-reorder $(DECLARED_SIZES) $(GAME_LAST)
PORT_CFLAGS   := $(COMMON) $(INCLUDE) -std=gnu11 -Wall -Wno-unused-function $(DECLARED_SIZES)
TP_CFLAGS     := $(COMMON) $(INCLUDE) -std=gnu11 -w
PORT_CXXFLAGS := $(COMMON) $(INCLUDE) -std=gnu++17 -Wall -fno-exceptions -fno-rtti $(DECLARED_SIZES)
LDFLAGS := -specs=3dsx.specs -g $(ARCH) -Wl,--gc-sections -Wl,-Map,$(BUILD)/$(TARGET).map $(MEMDEBUG_LDFLAGS)
# SD files can be closed behind their users and reopened (port/3ds/fs_handles.c): every libctru file call goes through
# it, and the link fails when a new FSFILE_ function would get a stand-in handle unwrapped. EXTRA_DEFS="-DFS_COUNT"
# also counts the directories and archives we hold open.
LDFLAGS += -Wl,--wrap=FSUSER_OpenFile,--wrap=FSFILE_Close,--wrap=FSFILE_Read,--wrap=FSFILE_Write \
           -Wl,--wrap=FSFILE_GetSize,--wrap=FSFILE_SetSize,--wrap=FSFILE_Flush
ifneq ($(findstring -DFS_COUNT,$(EXTRA_DEFS)),)
LDFLAGS += -Wl,--wrap=FSUSER_OpenFileDirectly,--wrap=FSUSER_OpenDirectory,--wrap=FSDIR_Close \
           -Wl,--wrap=FSUSER_OpenArchive,--wrap=FSUSER_CloseArchive
endif
LIBDIRS := -L$(CTRULIB)/lib -L$(DEVKITPRO)/portlibs/3ds/lib
# The CIA's title id, unique among homebrew (config/ff7-3ds.rsf).
UNIQUE_ID  := $(if $(filter 1,$(O3DS_TEST)),0xF7F74,0xF7F73)
CIA_MODE   := $(if $(filter 1,$(O3DS_TEST)),-DAPP_SYSMODE_EXT=Legacy -DAPP_CPU_SPEED=268MHz -DAPP_L2=false -DAPP_TITLE=FF7-3DS-O3DS,-DAPP_SYSMODE_EXT=124MB -DAPP_CPU_SPEED=804MHz -DAPP_L2=true -DAPP_TITLE=FF7-3DS)
MAKEROM    ?= makerom
BANNERTOOL ?= bannertool
PYTHON     ?= python3
ART        := build/art
LIBS    := -lcitro2d -lcitro3d -ltheoradec -lvorbisidec -logg -lctru -lm

.PHONY: all cia compile objs clean
.SUFFIXES:

all: $(TARGET).3dsx

compile: $(OBJS)

objs: $(patsubst %,$(BUILD)/obj/%.o,$(FILES))

$(BUILD)/obj/game/%.cpp.o: game/%.cpp tools/msvc_align.awk | $(SHADER_HDRS)
	@mkdir -p $(@D)
	@$(CXX) -MMD -MP -MT $@ -MF $(@:.o=.d) $(GAME_CXXFLAGS) -S $< -o $(@:.o=.gcc.s) && \
		awk -f tools/msvc_align.awk $(@:.o=.gcc.s) > $(@:.o=.s) && $(CXX) $(ARCH) -c $(@:.o=.s) -o $@ && \
		rm -f $(@:.o=.gcc.s) $(@:.o=.s) || (echo "FAILED: $<" && false)

$(BUILD)/obj/port/third_party/%.c.o: port/third_party/%.c
	@mkdir -p $(@D)
	@$(CC) -MMD -MP $(TP_CFLAGS) -c $< -o $@ || (echo "FAILED: $<" && false)

$(BUILD)/obj/port/%.c.o: port/%.c | $(SHADER_HDRS)
	@mkdir -p $(@D)
	@$(CC) -MMD -MP $(PORT_CFLAGS) -c $< -o $@ || (echo "FAILED: $<" && false)

$(BUILD)/obj/port/%.cpp.o: port/%.cpp | $(SHADER_HDRS)
	@mkdir -p $(@D)
	@$(CXX) -MMD -MP $(PORT_CXXFLAGS) -c $< -o $@ || (echo "FAILED: $<" && false)

$(BUILD)/shaders/%.shbin: port/shaders/%.v.pica
	@mkdir -p $(@D)
	$(TOOLS)/picasso -o $@ $<

$(BUILD)/shaders/%_shbin.o $(BUILD)/shaders/%_shbin.h: $(BUILD)/shaders/%.shbin
	cd $(BUILD)/shaders && $(TOOLS)/bin2s -a 4 -H $*_shbin.h $*.shbin | $(AS) -o $*_shbin.o

$(BUILD)/$(TARGET).elf: $(OBJS)
	$(CXX) $(LDFLAGS) $(OBJS) $(LIBDIRS) $(LIBS) -o $@
	@syms=$$($(PREFIX)nm $@); for f in $$(echo "$$syms" | sed -n 's/^.* T \(FSFILE_[A-Za-z]*\)$$/\1/p'); do \
		echo "$$syms" | grep -q " T __wrap_$$f$$" || \
		{ echo "FAILED: $$f is linked but port/3ds/fs_handles.c does not wrap it"; rm $@; exit 1; }; done

# The icon, the HOME Menu banner image and its sound are generated by tools/make_banner.py (original art).
$(ART)/icon.png: tools/make_banner.py
	@mkdir -p $(ART)
	$(PYTHON) tools/make_banner.py $(ART)

$(ART)/banner.png $(ART)/banner.wav: $(ART)/icon.png
	@:

$(BUILD)/$(TARGET).smdh: $(ART)/icon.png
	@mkdir -p $(@D)
	$(TOOLS)/smdhtool --create "$(if $(filter 1,$(O3DS_TEST)),FF7-3DS O3DS test,FF7-3DS)" "Native 3DS port of the FF7 PC source" "ff7-3ds" $< $@

# The 3dsx is made inside the variant's build directory and copied to the root on every make, so the root
# file always matches the variant just built (a release make after a debug make can't leave the debug binary).
$(BUILD)/$(TARGET).3dsx: $(BUILD)/$(TARGET).elf $(BUILD)/$(TARGET).smdh
	$(TOOLS)/3dsxtool $< $@ --smdh=$(BUILD)/$(TARGET).smdh

$(TARGET).3dsx: $(BUILD)/$(TARGET).3dsx FORCE
	@cp $< $@

.PHONY: FORCE
FORCE:

# The CIA: the same program as an installable title (no RomFS: the data is read from the SD card, as the .3dsx does).
$(BUILD)/$(TARGET).bnr: $(ART)/banner.png $(ART)/banner.wav
	$(BANNERTOOL) makebanner -i $(ART)/banner.png -a $(ART)/banner.wav -o $@

# Built per variant inside $(BUILD), then copied to the root like the .3dsx: a root-level CIA rule let a newer CIA of
# another variant pass as up to date (an O3DS_TEST=1 build once copied out the release CIA).
$(BUILD)/$(TARGET).cia: $(BUILD)/$(TARGET).elf $(BUILD)/$(TARGET).smdh $(BUILD)/$(TARGET).bnr config/ff7-3ds.rsf
	$(MAKEROM) -f cia -o $@ -elf $< -rsf config/ff7-3ds.rsf -icon $(BUILD)/$(TARGET).smdh \
		-banner $(BUILD)/$(TARGET).bnr -target t -DAPP_UNIQUE_ID=$(UNIQUE_ID) $(CIA_MODE)

$(TARGET).cia: $(BUILD)/$(TARGET).cia FORCE
	@cp $< $@

cia: $(TARGET).cia

clean:
	rm -rf $(BUILD) $(ART) $(TARGET).3dsx $(TARGET).cia

-include $(OBJS:.o=.d)
