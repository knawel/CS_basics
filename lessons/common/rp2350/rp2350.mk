# rp2350.mk: shared bare-metal build for lessons 11-15 (generalised from lesson 10's Makefile).
#
# A lesson Makefile:
#     SRCS := main.c foo.S          # lesson-specific sources
#     include ../common/rp2350/rp2350.mk
#
# Your own files from lesson 10 are pulled in automatically from this folder:
#     startup.c  image_def.S  linker.ld  rp2350.h
# Add more here as your mini-SDK grows (clocks.c, uart.c, ...): list them in RP_SRCS.

RP      := $(patsubst %/,%,$(dir $(lastword $(MAKEFILE_LIST))))
RP_SRCS ?= startup.c image_def.S gpio.c
LINKER  ?= $(RP)/linker.ld

TARGET  := app
BUILD   := build
CROSS   ?= arm-none-eabi-
CC      := $(CROSS)gcc
OBJDUMP := $(CROSS)objdump
SIZE    := $(CROSS)size
NM      := $(CROSS)nm

OPT     ?= -Og
CPU     := -mcpu=cortex-m33 -mthumb -mfloat-abi=soft
CPPFLAGS += -I. -I$(RP)
CFLAGS  := $(CPU) -std=c11 $(OPT) -g3 -Wall -Wextra -ffreestanding \
           -ffunction-sections -fdata-sections $(EXTRA_CFLAGS)
ASFLAGS := $(CPU) -g3
LDFLAGS := $(CPU) -nostdlib -T $(LINKER) -Wl,--gc-sections \
           -Wl,-Map=$(BUILD)/$(TARGET).map -Wl,--print-memory-usage
LDLIBS  := -lgcc

ALL_SRCS := $(SRCS) $(addprefix $(RP)/,$(RP_SRCS))
OBJS     := $(addprefix $(BUILD)/,$(addsuffix .o,$(notdir $(ALL_SRCS))))
ELF      := $(BUILD)/$(TARGET).elf

# Let make find sources in the lesson dir, the mini-SDK dir and any extra dirs.
vpath %.c $(sort . $(RP) $(dir $(SRCS)))
vpath %.S $(sort . $(RP) $(dir $(SRCS)))

.PHONY: all flash uf2 disasm size symbols clean

all: $(ELF)

$(BUILD)/%.c.o: %.c | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

$(BUILD)/%.S.o: %.S | $(BUILD)
	$(CC) $(CPPFLAGS) $(ASFLAGS) -c $< -o $@

$(ELF): $(OBJS) $(LINKER)
	$(CC) $(LDFLAGS) $(OBJS) $(LDLIBS) -o $@

$(BUILD):
	mkdir -p $@

flash: $(ELF)
	picotool load -v -x -t elf $<

uf2: $(ELF)
	picotool uf2 convert $< -t elf $(BUILD)/$(TARGET).uf2 --family rp2350-arm-s

disasm: $(ELF)
	$(OBJDUMP) -d -S $< > $(BUILD)/$(TARGET).dis
	@echo "-> $(BUILD)/$(TARGET).dis"

size: $(ELF)
	$(SIZE) -A -x $<

symbols: $(ELF)
	$(NM) -n -S $<

clean:
	rm -rf $(BUILD)

-include $(OBJS:.o=.d)
