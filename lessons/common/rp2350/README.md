# common/rp2350: your bare-metal mini-SDK

This folder starts almost empty. **You** fill it during Phase 2:

| File | Created in | Contents |
|---|---|---|
| `rp2350.mk` | given | shared Makefile for lessons 11–15 |
| `linker.ld`, `startup.c`, `image_def.S` | lesson 10 | copied from your working blink |
| `rp2350.h` | lesson 10 | `REG()`, the atomic aliases, every base address and register you've looked up |
| `gpio.h` | given | GPIO API |
| `gpio.c` | lesson 10 | your implementation of `gpio.h` |
| `clocks.h/.c` | lesson 13 | XOSC start-up, clk_ref/clk_sys/clk_peri |
| `uart.h/.c`, `print.h/.c` | lesson 13 | UART0 driver and your mini `printf` |
| `irq.h/.c` | lesson 14 | NVIC enable/disable, critical sections |

Rules:
- **No SDK headers.** Every constant here came from the datasheet, through you.
- When a later lesson needs a driver, add it to `RP_SRCS` in that lesson's
  Makefile (`RP_SRCS = startup.c image_def.S gpio.c clocks.c uart.c`).
- When you finish Phase 2, compare your `rp2350.h` with the SDK's
  `hardware/regs/*.h`. Lesson 20 does exactly that.
