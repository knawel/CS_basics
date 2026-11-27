# drivers: hardware-independent drivers + fake chips

| File | Lesson | You write |
|---|---|---|
| `i2c_bus.h` | 23 | given: the interface |
| `eeprom_24lc256.h/.c` | 23 | `.c` |
| `logstore.h/.c` | 23 | `.c` |
| `ssd1306.h/.c`, `font5x7.h` | 24 | `.c` + the font |
| `hc595.h/.c` | 21 | `.c` |
| `platform/pico/*` | 21, 23 | SDK glue |
| `test/fake_*.c` | | given: software models of the chips |
| `test/test_*.c` | | given: the tests your code must pass |

```sh
make test          # builds and runs all tests with AddressSanitizer + UBSan
```

**Rules:** nothing in this folder (except `platform/`) may include an SDK or ESP-IDF header.
Hardware access only goes through `i2c_bus_t` / `hc595_t.set_pin`. That's what lets the same
`.c` file run against a fake on your laptop, on the Pico 2, and on the ESP32.

**Reading the fakes is part of the lesson:** they encode the datasheet behaviour a driver must
cope with (page wrap, busy NACKs, auto-increment, command argument counts).
