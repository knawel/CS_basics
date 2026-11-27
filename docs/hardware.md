# Hardware Inventory

Components available for the exercises in this repo, with the facts you need
when writing code for them (often register-level, without vendor libraries).

> ⚠️ **All three MCUs are 3.3 V devices.** Their GPIO pins are **not** 5 V tolerant.
> Power every peripheral below from **3.3 V**; all of them work at that voltage.

---

## 1. Microcontrollers

### ESP-WROOM-32 (ESP32)

| Item | Value |
|---|---|
| CPU | Dual-core Xtensa LX6, up to 240 MHz |
| Memory | 520 KB SRAM, 4 MB external SPI flash (in module) |
| Logic level | 3.3 V |
| Clock | 40 MHz crystal inside the module |
| Wireless | Wi-Fi 802.11 b/g/n, Bluetooth 4.2 / BLE |
| Peripherals | 3× UART, 2× I2C, 4× SPI, 2× 12-bit ADC (18 ch), 2× DAC, PWM (LEDC), RMT, timers, touch |
| Toolchain | ESP-IDF (`idf.py build flash monitor`) |
| Reference | *ESP32 Technical Reference Manual* (register map) |

**Pin gotchas**
- GPIO 6–11 are wired to the internal flash. **Never use them.**
- GPIO 34–39 are **input only** and have no internal pull-up or pull-down.
- Strapping pins 0, 2, 5, 12 and 15 affect boot mode. Avoid driving them at reset. A high level on **GPIO 12** at boot can stop the board from booting.
- ADC2 channels can't be used while Wi-Fi is on. Use ADC1 (GPIO 32–39).
- Default I2C pins (by convention): SDA = GPIO 21, SCL = GPIO 22.

**Best for:** FreeRTOS, Wi-Fi/BLE projects, learning ESP-IDF.
**Less suited for:** true bare-metal (startup code is hidden behind ESP-IDF).

---

### Raspberry Pi Pico (RP2040)

| Item | Value |
|---|---|
| CPU | Dual-core ARM Cortex-M0+, 133 MHz |
| Memory | 264 KB SRAM, 2 MB external QSPI flash (on board) |
| Logic level | 3.3 V |
| Clock | 12 MHz crystal (XOSC) → PLLs |
| Peripherals | 2× UART, 2× I2C, 2× SPI, 3× 12-bit ADC, 16 PWM channels, **2× PIO blocks** (8 state machines), USB 1.1 |
| Toolchain | Pico SDK (CMake + `arm-none-eabi-gcc`), or fully bare-metal |
| Reference | *RP2040 Datasheet* (excellent and very readable) |

**Notes**
- **Best board here for bare-metal.** Its Cortex-M core is well documented, you can write your own linker script and vector table, and it uses SWD for debugging.
- Flash it with drag-and-drop: hold BOOTSEL while plugging in USB, then copy the `.uf2` file.
- Use a second Pico running `debugprobe` firmware as an SWD debugger with GDB.
- PIO lets you write tiny programs that generate custom digital protocols with exact timing (e.g. driving the '595 or making video signals).
- GPIO 25 is the on-board LED (on the non-W Pico).

---

### Raspberry Pi Pico 2 (RP2350)

| Item | Value |
|---|---|
| CPU | Dual-core **ARM Cortex-M33** *or* dual-core **Hazard3 RISC-V**, selectable at boot, 150 MHz |
| Memory | 520 KB SRAM, 4 MB QSPI flash |
| Logic level | 3.3 V |
| Clock | 12 MHz crystal |
| Peripherals | Like RP2040, plus **3× PIO blocks**, more PWM, TrustZone, hardware FPU (M33), secure boot |
| Toolchain | Pico SDK 2.x |
| Reference | *RP2350 Datasheet* |

**Notes**
- Lets you write the same bare-metal program for **both ARM and RISC-V** on one chip, which makes it easy to compare startup code and assembly between the two architectures.
- Has a hardware FPU, so `float` math is cheap (unlike the RP2040).
- Early RP2350 (A2 stepping) has erratum **E9**: the internal pull-downs can latch inputs. Use external pull-down resistors if an input stays stuck high.

---

## 2. OLED display — 128×64, I2C

| Item | Value |
|---|---|
| Controller | Usually **SSD1306**. Some modules use **SH1106**, which needs different column addressing: if the image is shifted by 2 px, it's an SH1106. |
| Interface | I2C, up to 400 kHz |
| I2C address | `0x3C` (sometimes `0x3D`, set by a jumper on the back) |
| Supply | 3.3 V (most modules also accept 5 V via an on-board regulator) |
| Pins | GND, VCC, SCL, SDA |
| Framebuffer | 128 × 64 / 8 = **1024 bytes**, organised as 8 "pages" of 128 columns, 1 byte = 8 vertical pixels |

**Notes**
- Every I2C transfer starts with a control byte: `0x00` means command bytes follow, `0x40` means display data follows.
- Minimal init sequence: display off `0xAE` → charge pump on `0x8D, 0x14` → addressing mode `0x20, 0x00` → display on `0xAF`.
- Most modules already have 4.7–10 kΩ pull-up resistors on SDA/SCL.
- Good exercise: keep the 1024-byte framebuffer in RAM, draw pixels into it with bit operations, then send the whole buffer in one I2C write.

---

## 3. EEPROM — Microchip 24LC256

| Item | Value |
|---|---|
| Capacity | 256 Kbit = **32 KB** (32 768 bytes) |
| Interface | I2C, 100 kHz / 400 kHz (1 MHz on the 24FC256 variant) |
| I2C address | `0b1010 A2 A1 A0` → **`0x50`–`0x57`**. Tie A0–A2 to GND for `0x50`. |
| Supply | 2.5 – 5.5 V |
| Page size | **64 bytes**. A write that crosses a page boundary wraps around to the start of the same page. |
| Write cycle | up to **5 ms** per page write. Poll for ACK (acknowledge polling) or wait. |
| Endurance | ~1 000 000 erase/write cycles per byte, 200-year data retention |
| Package | 8-pin DIP |

**Pinout (DIP-8)**

```
        ┌──∪──┐
   A0  1│     │8  VCC
   A1  2│     │7  WP   ← GND = writable, VCC = write-protected
   A2  3│     │6  SCL
  VSS  4│     │5  SDA
        └─────┘
```

**Notes**
- Addresses inside the chip are **2 bytes**, sent high byte first, right after the device address.
- A random read is a "dummy write" of the address, then a repeated START, then the read.
- It can share the I2C bus with the OLED (addresses `0x50` and `0x3C` don't collide).
- If the OLED module has no pull-ups, add 4.7 kΩ pull-ups from SDA and SCL to 3.3 V.
- Good exercises: store structs such as `SensorReading` (watch out for padding and byte order), write a ring-buffer data logger, handle page boundaries correctly.

---

## 4. Shift register — SN74HC595N

| Item | Value |
|---|---|
| Function | 8-bit serial-in → parallel-out shift register with an output latch |
| Supply | 2 – 6 V, so it runs directly from 3.3 V |
| Output current | ±6 mA per pin at 4.5 V (less at 3.3 V); ±70 mA total for the chip. Use 330 Ω–1 kΩ resistors for LEDs. |
| Max clock | ~25 MHz at 4.5 V; plenty for any MCU here |
| Package | 16-pin DIP |

**Pinout (DIP-16)**

```
         ┌──∪──┐
   QB   1│     │16  VCC
   QC   2│     │15  QA
   QD   3│     │14  SER    (DS)    serial data in
   QE   4│     │13  /OE            output enable, active LOW → GND
   QF   5│     │12  RCLK   (ST_CP) latch clock
   QG   6│     │11  SRCLK  (SH_CP) shift clock
   QH   7│     │10  /SRCLR (MR)    clear, active LOW → VCC
  GND   8│     │9   QH'             serial out → SER of the next '595
         └─────┘
```

**Usage**
1. For each of the 8 bits (send QH first, QA last): set SER, then pulse SRCLK high→low.
2. Pulse RCLK to copy the shift register to the outputs all at once.
3. Chain several chips by connecting QH' to the next chip's SER. They share SRCLK and RCLK.

**Notes**
- Drive it by **bit-banging GPIO** (good for learning registers), **SPI** (MOSI → SER, SCK → SRCLK, CS → RCLK) or **PIO** on the RP2040/RP2350.
- Put a 100 nF decoupling capacitor between VCC and GND, close to the chip.
- Good exercises: 8-LED bar graph, 7-segment display, LED matrix rows.

---

## 5. General electronic components

Breadboard basics. Typical values to keep at hand:

| Part | Typical values / use |
|---|---|
| Resistors | 220 Ω–1 kΩ (LED current limit), 4.7 kΩ (I2C pull-ups), 10 kΩ (button pull-ups/downs), 100 kΩ |
| Capacitors | **100 nF ceramic** (decoupling, one per IC), 10 µF electrolytic (supply rails), 10–22 pF (crystal load) |
| LEDs | At 3.3 V with a red LED: (3.3 − 2.0) / 1 kΩ ≈ 1.3 mA, which is enough to see |
| Push buttons | Use an internal or 10 kΩ pull-up; debounce in software (~20 ms) or with an RC filter |
| Potentiometer | 10 kΩ, wired as a voltage divider into an ADC input (Day 11) |
| Transistors | 2N2222 / BC547 (NPN) to switch loads > 10 mA; flyback diode (1N4148/1N4007) for relays and motors |
| Breadboard + jumper wires | — |
| Multimeter / logic analyzer | A cheap 8-channel 24 MHz logic analyzer (with *PulseView*) is very useful for I2C, SPI and '595 timing |

---

## 6. Ceramic resonator — 3.579 MHz (3.579545 MHz)

| Item | Value |
|---|---|
| Frequency | 3.579545 MHz = the **NTSC color-subcarrier** frequency (315/88 MHz) |
| Type | Ceramic resonator, 2 pins (or 3 pins with built-in load capacitors) |
| Accuracy | ~±0.5 % (much less accurate than a quartz crystal at ±0.003 %) |

**Can it clock the MCUs here?**
- **ESP32:** no. It needs its 40 MHz crystal, which is already inside the module.
- **RP2040 / RP2350:** not in practice. The boot ROM and USB assume the on-board **12 MHz** crystal.

**What it is useful for**
- **Build an oscillator yourself:** a Pierce oscillator with an inverter (74HC04/74HCU04, not in this list), a 1 MΩ feedback resistor and the resonator. Feed the output into a GPIO and measure the frequency with a PIO or timer counter. This makes a good lesson on clocks.
- **Retro video:** the classic frequency for generating NTSC composite color, or for clocking chips such as the AY-3-8910 sound chip and the TMS9918 video chip.
- **Clock comparison:** count resonator edges against the MCU's crystal to see clock accuracy and drift.

---

## Suggested combinations

| Project | Parts | Teaches |
|---|---|---|
| Register-level blink | Any MCU + LED + 330 Ω | memory-mapped I/O, `volatile`, bit masks |
| LED bar via shift register | MCU + 74HC595 + 8 LEDs | bit-banging, SPI, timing |
| Sensor logger | MCU + pot (ADC) + 24LC256 | I2C protocol, page writes, struct serialization |
| Dashboard | MCU + OLED + 24LC256 on one I2C bus | shared bus, framebuffers, address decoding |
| Bare-metal from scratch | Pico (RP2040) or Pico 2 + LED | linker script, vector table, startup code, SWD/GDB |
| ARM vs RISC-V | Pico 2 | the same C program on two ISAs; compare the disassembly |
| Clock measurement | Pico + resonator oscillator | PIO/timer counters, clock accuracy |
