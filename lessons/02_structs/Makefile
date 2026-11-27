PROGS = layout test_sensor demo
SRCS_test_sensor = sensor.c
SRCS_demo = sensor.c
TESTS = test_sensor
include ../common/host.mk

# Generate assembly for the by-value vs by-pointer experiment (Task 4).
# Uses the ARM cross compiler so the output matches what runs on the Pico 2.
ARM_CC ?= arm-none-eabi-gcc
asm: | $(BUILD)
	$(ARM_CC) -mcpu=cortex-m33 -mthumb -O2 -S -I. passing.c -o $(BUILD)/passing_m33.s
	$(ARM_CC) -mcpu=cortex-m0plus -mthumb -O2 -S -I. passing.c -o $(BUILD)/passing_m0.s
	@echo "-> $(BUILD)/passing_m33.s and $(BUILD)/passing_m0.s"
