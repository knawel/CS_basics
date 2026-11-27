# Lesson 10: a bare-metal Makefile for the RP2350 (Pico 2), ARM core, no SDK.
# Read every line: in lesson 11 this becomes ../common/rp2350/rp2350.mk.

TARGET  := app
BUILD   := build
SRCS    := image_def.S startup.c main.c

CROSS   ?= arm-none-eabi-
CC      := $(CROSS)gcc
OBJDUMP := $(CROSS)objdump
SIZE    := $(CROSS)size
NM      := $(CROSS)nm

# Cortex-M33, Thumb instructions, software floating point (the FPU is off after reset)
CPU     := -mcpu=cortex-m33 -mthumb -mfloat-abi=soft

# -ffreestanding: no hosted C library is assumed (no stdio, no main(argc, argv))
# -ffunction-sections/-fdata-sections + --gc-sections: drop unused code
CFLAGS  := $(CPU) -std=c11 -Og -g3 -Wall -Wextra -ffreestanding \
           -ffunction-sections -fdata-sections
ASFLAGS := $(CPU) -g3
# -nostdlib: link ONLY what we give it, no crt0, no libc, no default linker script
LDFLAGS := $(CPU) -nostdlib -T linker.ld -Wl,--gc-sections \
           -Wl,-Map=$(BUILD)/$(TARGET).map -Wl,--print-memory-usage
LDLIBS  := -lgcc      # compiler helper routines (64-bit division etc.)

OBJS := $(patsubst %,$(BUILD)/%.o,$(SRCS))
ELF  := $(BUILD)/$(TARGET).elf

.PHONY: all flash uf2 disasm size symbols clean

all: $(ELF)

$(BUILD)/%.c.o: %.c | $(BUILD)
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

$(BUILD)/%.S.o: %.S | $(BUILD)
	$(CC) $(ASFLAGS) -c $< -o $@

$(ELF): $(OBJS) linker.ld
	$(CC) $(LDFLAGS) $(OBJS) $(LDLIBS) -o $@

$(BUILD):
	mkdir -p $@

# Hold BOOTSEL while plugging in the Pico 2, then: make flash
flash: $(ELF)
	picotool load -v -x -t elf $<

# For drag-and-drop onto the RP2350 USB drive instead of picotool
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
