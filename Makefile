# Matching rebuild of SCES_010.00. Run inside the Docker image (see README).
# fail the build when any stage of a pipe fails
SHELL := /bin/bash -o pipefail

BASENAME := sces_010.00
TARGET   := disc/SCES_010.00
BUILD    := build
CROSS    := mips-linux-gnu-

AS      := $(CROSS)as
LD      := $(CROSS)ld
OBJCOPY := $(CROSS)objcopy

ASFLAGS := -EL -Iinclude -march=r3000 -mtune=r3000 -mabi=32 -G0 -no-pad-sections
LDFLAGS := -EL --no-check-sections -nostdlib \
           -T $(BASENAME).ld -T undefined_syms_auto.txt -T undefined_funcs_auto.txt \
           -Map $(BUILD)/$(BASENAME).map

# compiler under test; switch with `make GCC_VER=2.8.1-psx`
GCC_VER  ?= 2.7.2-psx
# host cpp: the old 32-bit cpp fails on bind-mounted files ("Value too large for defined data type")
CPP      := cpp
CC1      := /opt/gcc-$(GCC_VER)/cc1
MASPSX   := python3 /opt/maspsx/maspsx.py --aspsx-version=2.79 --expand-div --use-comm-section -G8
CPPFLAGS := -Iinclude -undef -Wall -D_LANGUAGE_C -DMIPSEL -D__GNUC__=2 \
            -D__OPTIMIZE__ -D__mips__ -D__mips -Dmips -P -nostdinc
CC1FLAGS := -O2 -G8 -mips1 -mcpu=3000 -mgas -msoft-float -quiet -fgnu-linker

# asm/nonmatchings is pulled in via INCLUDE_ASM, not assembled directly
S_FILES := $(shell find asm -name '*.s' -not -path 'asm/nonmatchings/*')
C_FILES := $(shell find src -name '*.c')
O_FILES := $(patsubst %.s,$(BUILD)/%.o,$(S_FILES)) $(patsubst %.c,$(BUILD)/%.o,$(C_FILES))

ELF := $(BUILD)/$(BASENAME).elf
EXE := $(BUILD)/$(BASENAME).exe

all: check

$(BUILD)/%.o: %.s
	@mkdir -p $(dir $@)
	$(AS) $(ASFLAGS) -o $@ $<

$(BUILD)/%.o: %.c $(shell find include -name '*.h')
	@mkdir -p $(dir $@)
	$(CPP) $(CPPFLAGS) $< | $(CC1) $(CC1FLAGS) | $(MASPSX) | $(AS) $(ASFLAGS) -o $@

$(ELF): $(O_FILES) $(BASENAME).ld
	$(LD) $(LDFLAGS) -o $@

$(EXE): $(ELF)
	$(OBJCOPY) -O binary $< $@

check: $(EXE)
	@sha1sum $(TARGET) $(EXE)
	@cmp $(TARGET) $(EXE) && echo "MATCH: $(EXE) == $(TARGET)"

clean:
	rm -rf $(BUILD)/asm $(BUILD)/src $(ELF) $(EXE) $(BUILD)/$(BASENAME).map

.PHONY: all check clean
