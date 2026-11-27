# 40: Capstone: a data logger you designed 🧑‍💻

No starter code. You've built every piece already. Now **you design** how they fit together,
write the design down first, and then build it in milestones.

## The product

```
              ┌──────────────────── Pico 2 ────────────────────┐            ┌──── ESP32 ────┐
 pot ──ADC──► │ timer IRQ @ 10 Hz → ring buffer → main loop     │            │ UART RX task  │
 button ────► │   ├─ average/min/max per second                 │  UART      │  → queue      │
              │   ├─ EEPROM logstore (lesson 23)                ├─ framed ──►│  → HTTP server│──► browser
              │   ├─ OLED: live value + graph + log count (24)  │  packets   │   (Wi-Fi)     │
              │   ├─ 74HC595 bar graph via PIO (22)             │◄─ commands─│               │
              │   └─ command shell over USB/UART (13, 14)       │            └───────────────┘
              └─────────────────────────────────────────────────┘
```

## Milestones (commit each one)

1. **Design doc** (`DESIGN.md`, 1–2 pages, before any code):
   - task/loop structure on the Pico: what runs in IRQs, what in the main loop, what data crosses between them, and how (ring buffer? flags? critical sections?)
   - the **UART protocol** between the Pico and the ESP32 (see below)
   - the EEPROM memory map: log area, settings area (A/B copies, lesson 23 stretch)
   - failure handling: EEPROM missing, OLED missing, the ESP32 not answering, power loss
2. **Pico standalone:** sampling + OLED + 595 + log, with no ESP32. The button cycles OLED screens.
3. **Protocol, host-tested:** an encoder/decoder in `lessons/drivers/` (pure C) with tests:
   round-trip, corrupted bytes, lost bytes, resynchronisation after garbage.
4. **ESP32 bridge:** receives packets, keeps the last N in RAM, and serves a page with `esp_http_server`
   (Wi-Fi station mode; credentials in `menuconfig`, **never** in git).
5. **Commands back:** from the web page, "clear log" and "set sample rate" travel ESP32 → Pico.
6. **Robustness review:** unplug things while it runs (each sensor, the ESP32, power). Write down what happened and fix what you can.

## The UART protocol: design requirements

- binary, not text (but justify that choice in DESIGN.md: when would text be better?)
- a frame = type, sequence number, payload, **CRC-16** (yours from lesson 23)
- **framing** must survive garbage and lost bytes: look up **COBS** (Consistent Overhead
  Byte Stuffing) and SLIP, pick one, and say why
- explicit little-endian fields (lesson 03), never `memcpy` of structs (lesson 32 Q1)
- version byte in every frame, so old firmware can reject newer frames

## Acceptance checklist

- [ ] `make -C lessons/drivers test` passes, including the protocol tests
- [ ] power-cut 10 times during logging: no corrupt or lost settings, at most 1 lost log record each time
- [ ] an unplugged OLED or EEPROM is reported on the console and doesn't hang the system
- [ ] garbage injected on the UART (connect a second serial adapter, or send random bytes from the ESP32) never crashes either side
- [ ] the stack high-water marks and the ring-buffer high-water marks are measured and written in DESIGN.md
- [ ] the README of this folder explains how to build, flash and use it, as if for a stranger

## Ask your tutor (AGENTS.md) to

- review `DESIGN.md` before you start coding, like a senior engineer would
- review each milestone's diff for races, missing `volatile`, unchecked errors, and blocking calls in IRQs
