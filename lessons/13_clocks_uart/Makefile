SRCS := main.c clocks.c uart.c print.c
include ../common/rp2350/rp2350.mk

# The formatting and baud-rate maths are pure functions: test them on your laptop.
HOST_CC ?= cc
test:
	mkdir -p build/host
	$(HOST_CC) -DHOST_TEST -std=c11 -Wall -Wextra -g -fsanitize=address,undefined -I. -I../common -I../common/rp2350 \
		test_host.c print.c uart.c -o build/host/test_host
	./build/host/test_host
.PHONY: test
