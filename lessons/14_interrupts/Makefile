# Uses your mini-SDK (clocks, uart, print moved there in lesson 13) and your
# lesson-05 ring buffer, compiled for the Cortex-M33 this time.
RP_SRCS := startup.c image_def.S gpio.c clocks.c uart.c print.c
SRCS    := main.c irq.c ../05_ring_buffer/ringbuf.c
CPPFLAGS += -I../05_ring_buffer
include ../common/rp2350/rp2350.mk
