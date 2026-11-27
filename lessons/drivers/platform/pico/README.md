# drivers/platform/pico: Pico SDK glue for the portable drivers

| File | Written in | Implements |
|---|---|---|
| `hc595_gpio.c` | lesson 21 | `hc595_t.set_pin` with SDK `gpio_put` |
| `i2c_bus_pico.c` / `.h` | lesson 23 | `i2c_bus_t` with SDK `i2c_write_blocking` / `i2c_read_blocking` |

Each file is a few lines: the hardware-independent logic lives in `drivers/*.c`.
That's the design you'll port to ESP32 in lesson 32.
