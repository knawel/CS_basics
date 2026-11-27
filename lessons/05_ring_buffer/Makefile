PROGS = test_ringbuf stress
SRCS_test_ringbuf = ringbuf.c
SRCS_stress = ringbuf.c
TESTS = test_ringbuf
LDLIBS = -pthread
include ../common/host.mk

# Thread sanitizer build for task 4: make tsan && ./build/tsan/stress
tsan:
	$(MAKE) BUILD=build/tsan SANFLAGS="-fsanitize=thread -O1" all
