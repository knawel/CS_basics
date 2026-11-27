# Host tests for the hardware-independent drivers: make test
CC       ?= cc
CFLAGS   ?= -std=c11 -Wall -Wextra -g -O0 -fsanitize=address,undefined -fno-omit-frame-pointer
CPPFLAGS += -I. -Itest -I../common
BUILD    := build

TESTS := test_eeprom test_ssd1306 test_hc595 test_logstore
test_eeprom_SRCS  := test/test_eeprom.c eeprom_24lc256.c test/fake_24lc256.c
test_ssd1306_SRCS := test/test_ssd1306.c ssd1306.c test/fake_ssd1306.c
test_hc595_SRCS   := test/test_hc595.c hc595.c test/fake_hc595.c
test_logstore_SRCS := test/test_logstore.c logstore.c eeprom_24lc256.c test/fake_24lc256.c

.PHONY: all test clean
all: $(addprefix $(BUILD)/,$(TESTS))

.SECONDEXPANSION:
$(BUILD)/%: $$(%_SRCS) $(wildcard *.h test/*.h) | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) $($*_SRCS) -o $@

$(BUILD):
	mkdir -p $@

test: all
	@fail=0; for t in $(TESTS); do echo "== $$t"; ./$(BUILD)/$$t || fail=1; done; exit $$fail

clean:
	rm -rf $(BUILD)
