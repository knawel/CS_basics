# 23: I2C and EEPROM: data that survives a reboot 🧑‍💻

## Goal

Learn the I2C protocol, write the **24LC256 driver** test-first against a fake
chip, then build a **power-loss-safe logger** on top of it. That's the same
problem every device with settings or logs has to solve.

## Background

- **I2C:** two open-drain wires, SDA and SCL, with **pull-up resistors**. Every
  transfer is START → address (7 bits) + R/W bit → ACK → data bytes, each ACKed → STOP.
  A "repeated START" switches direction without releasing the bus.
- **24LC256 reads:** "write" the 2-byte memory address (no STOP), repeated START, read.
- **24LC256 writes:** at most one 64-byte **page** per transfer, and bytes beyond the page end
  **wrap to the page start**. After the STOP the chip is busy for up to 5 ms and
  NACKs everything. **ACK polling** means trying again until it answers.
- **Power-loss safety:** a write can be cut off at any byte. Detect it with a **CRC**,
  and never overwrite the only good copy of something.
- Read: [docs/hardware.md §3](../../docs/hardware.md), the 24LC256 datasheet (sections "Write operations",
  "Acknowledge polling", "Read operations").

## Wiring

```
 Pico 2              24LC256 (DIP-8)              OLED (for lesson 24, same bus)
 GP4 (I2C0 SDA) ──── 5 SDA ────────────────────── SDA
 GP5 (I2C0 SCL) ──── 6 SCL ────────────────────── SCL
 3V3 ──────────────── 8 VCC                         VCC
 GND ──────────────── 1 A0, 2 A1, 3 A2, 4 VSS, 7 WP   GND
 4.7 kΩ from SDA to 3V3 and from SCL to 3V3 (skip if your OLED module has them: check with a multimeter)
 100 nF across the EEPROM's VCC/GND
 Pot wiper → GP26 (as in lesson 21)
```

## Tasks

1. **Host, test-first** (`cd ../drivers && make test`):
   - `eeprom_24lc256.c`: `ee_read`, `ee_write` (page splitting!), `ee_wait_ready` (ACK polling).
   - `logstore.c`: CRC-16, open/append/get. The tests include a simulated torn write.
2. **Platform glue:** `drivers/platform/pico/i2c_bus_pico.c` `TODO(1)`.
3. **On hardware:** `TODO(2)` I2C scanner. Expect `0x50` (and `0x3C` with the OLED).
4. `TODO(3)`: EEPROM self-test. How long does a 100-byte write take, and why?
5. **Power-cut test:** let it log for a while, pull the USB cable *during* the log
   output, plug it back in. The record count and sequence must continue. Do it 10 times.
6. With a logic analyzer: capture one `ee_read` and annotate the bytes
   (START, 0xA0, ACK, address bytes, Sr, 0xA1, data, NACK, STOP).

## Questions

Short answers in `NOTES.md`: a line or two each, bullets are fine.
⭐ = core. The others are optional; do them if they're interesting.

1. Why does the scanner use a read rather than a write?
2. ⭐ Why are pull-ups needed at all? What sets the maximum bus speed: the resistor value or the wire length (capacitance)? Are the RP2350's internal ~50 kΩ pull-ups enough for 400 kHz?
3. Write the 8-bit address bytes on the wire for a 24LC256 at 0x50, for a write and for a read.
4. ⭐ Why must `ee_write` split at **page** boundaries rather than every 64 bytes from the start address?
5. ⭐ 1,000,000 write cycles per byte. Your logger appends one record every 2 s. How long until the first cell wears out? How does the circular log help? (This is "wear levelling".)
6. Why does the record store fields with explicit little-endian code instead of `memcpy(&rec, ...)`? Name two things that could differ between the Pico and the ESP32 (lesson 32).
7. ⭐ What failure does the CRC *not* protect against? (Think: an old but valid record.)

## Stretch

- Store a **settings struct** with *two* copies (A/B) plus a generation counter, so a power cut during a save never loses the settings.
- Move `ee_wait_ready` to a non-blocking state machine so the main loop keeps running during the 3–5 ms write cycle.
- Try 400 kHz and 1 MHz (1 MHz is out of spec for the 24LC256; the 24FC256 allows it). What fails first, and how does it show up?
