# Datasheet index

Download these once into `docs/pdf/` (that folder isn't committed if you add it to `.gitignore`).

| Document | Use it for | Link |
|---|---|---|
| **RP2350 Datasheet** | Phase 2–3: every register, boot process, clocks, PIO | <https://datasheets.raspberrypi.com/rp2350/rp2350-datasheet.pdf> |
| RP2040 Datasheet | Pico (debug probe, Phase 3 comparison) | <https://datasheets.raspberrypi.com/rp2040/rp2040-datasheet.pdf> |
| Pico 2 board datasheet | board schematic: LED pin, power, debug header | <https://datasheets.raspberrypi.com/pico/pico-2-datasheet.pdf> |
| Raspberry Pi Pico C/C++ SDK | Phase 3 | <https://datasheets.raspberrypi.com/pico/raspberry-pi-pico-c-sdk.pdf> |
| Getting started with Pico | debugprobe wiring, OpenOCD | <https://datasheets.raspberrypi.com/pico/getting-started-with-pico.pdf> |
| Armv8-M Architecture Reference Manual | the definitive guide to the Cortex-M33 (exceptions, NVIC, SysTick) | developer.arm.com: search "DDI0553" |
| Cortex-M33 Devices Generic User Guide | a readable summary of the above, plus the instruction set | developer.arm.com: search "Cortex-M33 Generic User Guide" |
| ARM Procedure Call Standard (AAPCS) | calling convention for lesson 11 | <https://github.com/ARM-software/abi-aa> → `aapcs32` |
| Hazard3 (RISC-V core) | lesson 15 | the RP2350 datasheet, "Hazard3" chapter |
| ESP32 Technical Reference Manual | Phase 4 registers | <https://www.espressif.com/sites/default/files/documentation/esp32_technical_reference_manual_en.pdf> |
| ESP32 Datasheet | pins, strapping, electrical | <https://www.espressif.com/sites/default/files/documentation/esp32_datasheet_en.pdf> |
| SSD1306 | OLED commands (lesson 24) | <https://cdn-shop.adafruit.com/datasheets/SSD1306.pdf> |
| 24LC256 | EEPROM (lesson 23) | microchip.com: search "24LC256" |
| SN74HC595 | shift register (lessons 21–22) | <https://www.ti.com/lit/ds/symlink/sn74hc595.pdf> |

## The register headers: a second source you already have

The Pico SDK ships machine-generated headers for every register of the RP2350:

```sh
ls $PICO_SDK_PATH/src/rp2350/hardware_regs/include/hardware/regs/
grep -n "GPIO25_CTRL_OFFSET" $PICO_SDK_PATH/src/rp2350/hardware_regs/include/hardware/regs/io_bank0.h
```

In Phase 2 you're **not allowed to `#include` them**. You may *grep* them to
check the address you found in the datasheet. Find the value in the datasheet
first, then check it.

The SVD file (`RP2350.svd`, next to those headers) describes all registers in
XML. Cortex-Debug uses it to show live peripheral registers while debugging.
