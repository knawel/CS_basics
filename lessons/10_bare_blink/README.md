# 10: Bare-metal blink: no SDK, nothing hidden 🧩 ⚙️

## Goal

Blink the Pico 2's LED with code where **you wrote every byte that runs** after
the boot ROM: the vector table, the startup code, the linker script, and the
register accesses. This is the lesson the whole course has been building towards.

## Background

### What happens at power-on

```
power on
  └─► boot ROM (in the chip, fixed)
        ├─ finds flash, searches the first 4 KB for an IMAGE_DEF block    ← image_def.S
        ├─ reads the vector table at 0x10000000:
        │     word 0 → SP (initial stack pointer)                         ← linker.ld: __stack_top
        │     word 1 → PC (Reset_Handler)                                 ← startup.c
        └─ jumps to Reset_Handler
              ├─ copy .data (flash → RAM)                                 ← startup.c, TODO(5)
              ├─ zero .bss                                                ← startup.c, TODO(6)
              └─ main()
                    ├─ take IO_BANK0 and PADS_BANK0 out of reset         ← main.c
                    ├─ GPIO25 FUNCSEL = SIO, pad: clear ISO/OD
                    └─ loop: SIO GPIO_OUT_XOR = 1 << 25
```

### Three hardware blocks to blink one LED

| Block | What it does | Why you need it |
|---|---|---|
| **RESETS** | holds peripherals in reset after boot | IO and pads are unusable until released |
| **IO_BANK0** | a multiplexer: which peripheral drives each pin (FUNCSEL) | connect GPIO 25 to the SIO |
| **PADS_BANK0** | electrical settings: drive strength, pulls, **isolation** | RP2350 pads start *isolated* (ISO=1, lesson 03!) |
| **SIO** | single-cycle I/O, the CPU's fast path to the pins | the actual on/off |

### Datasheet chapters to read

RP2350 datasheet:
- "Address map"
- "Resets" (the `RESET` and `RESET_DONE` registers)
- "GPIO" → "Function select" and the `IO_BANK0: GPIO25_CTRL` register
- "Pads" (`PADS_BANK0: GPIO25`)
- "SIO" → "GPIO control" (`GPIO_OE_SET`, `GPIO_OUT_XOR`)
- "Atomic register access"
- "Bootrom" → "Image definitions"

Cortex-M33 Generic User Guide → "Vector table".

## Tasks

The TODO numbers below match the comments in the files.

1. **linker.ld** `TODO(1)`–`TODO(4)`: memory regions and the `.data`/`.bss` sections.
2. **startup.c** `TODO(5)`–`TODO(7)`: copy `.data`, zero `.bss`, complete the vector table.
3. **main.c** `TODO(8)`–`TODO(13)`: addresses, then the init sequence and the blink.
4. Build with `make`. Before flashing, **check your binary** against this checklist:
   - `make symbols`: is `vector_table` at `0x10000000`? Is `__stack_top` where you expect?
   - `make size`: does `.data` have a flash load address (LMA) *and* a RAM address (VMA)?
   - `make disasm`: is `Reset_Handler`'s address in the vector table **odd**? (Why?)
   - `make uf2 && picotool info -a build/app.uf2`: does picotool recognise an "ARM Secure" image?
5. Flash: hold BOOTSEL, plug in USB, `make flash`. The LED should blink slowly.
   A fast blink means your `.data`/`.bss` startup code is wrong.
6. **Break it on purpose** (one change at a time, rebuilding each time). Note what happens:
   - remove `KEEP` around `.vectors`
   - skip the `.data` copy
   - don't clear `ISO`
   - delete `volatile` from `delay()`'s loop variable and build with `-O2`

### 7. When you're done: start your mini-SDK 🧑‍💻

Lessons 11+ build against `../common/rp2350/` (see its README). Set it up:
1. Copy your working `linker.ld`, `startup.c` and `image_def.S` there.
2. Create `rp2350.h` with `REG()`, `ALIAS_SET`/`ALIAS_CLR`, every base address
   you found, and **per-pin macros** instead of the GPIO25-only ones:
   `IO_BANK0_GPIO_CTRL(n)` and `PADS_BANK0_GPIO(n)`. (What's the formula? Look at the hint table.)
3. Write `gpio.c`, implementing the given `gpio.h`. You need two more registers:
   SIO `GPIO_IN` and `GPIO_OUT_SET`/`GPIO_OUT_CLR`, and the pad `PUE`/`IE` bits.
4. Prove it works: rewrite this lesson's `main()` using only `gpio_*` calls.

## Questions

Short answers in `NOTES.md`: a line or two each, bullets are fine.
⭐ = core. The others are optional; do them if they're interesting.

1. ⭐ Why is the first vector-table entry a stack address and not a function? Who reads it?
2. Why must `Reset_Handler`'s address in the table be odd?
3. ⭐ `.data` has two addresses (VMA and LMA). Explain both using the `make size` / `objdump -h` output.
4. ⭐ What would happen if `main()` used a global array before `Reset_Handler` zeroed `.bss`?
5. Decode `0x10210142` from `image_def.S` bit by bit, using the datasheet.
6. ⭐ Why use the atomic CLR alias for `RESETS_RESET` instead of `REG(x) &= ~bits`? Name a concrete scenario where read-modify-write goes wrong (hint: two cores, or an interrupt).
7. Why do you have to **wait** for `RESET_DONE`?
8. What does SIO stand for, and why doesn't it need atomic aliases?
9. Roughly how many CPU cycles does one iteration of `delay()` take? (Look at the disassembly. You'll *measure* it in lesson 12.)

## Stretch

- Make `__stack_top` include SRAM8/9 (the 2 × 4 KB "scratch" banks). Where are they?
- Add a `.heap` section and a `_sbrk`-style bump allocator. Why do embedded projects often forbid `malloc`?
- Rebuild with `-O2` and look at `Reset_Handler`. If the link fails with `undefined reference to memcpy`, find out why GCC called `memcpy` when you never wrote it (`-ftree-loop-distribute-patterns`).
- Blink an external LED on another GPIO (330 Ω resistor to GND).

<details><summary>Hint 1: linker.ld memory</summary>

Flash (XIP) is at `0x10000000`, and SRAM starts at `0x20000000`. Sizes accept `4M` and `512K`.
</details>

<details><summary>Hint 2: .data with two addresses</summary>

```
.data : { __data_start__ = .; *(.data*) . = ALIGN(4); __data_end__ = .; } > RAM AT > FLASH
__data_load__ = LOADADDR(.data);
```
</details>

<details><summary>Hint 3: Cortex-M33 vector table entries 4–15</summary>

MemManage, BusFault, UsageFault, SecureFault, 0, 0, 0, SVCall, DebugMonitor, 0, PendSV, SysTick.
</details>

<details><summary>Hint 4: addresses (open only to CHECK your own answers)</summary>

| Name | Value |
|---|---|
| RESETS_BASE | `0x40020000`; RESET at `+0x0`, RESET_DONE at `+0x8` |
| reset bits | IO_BANK0 = bit 6, PADS_BANK0 = bit 9 |
| IO_BANK0_BASE | `0x40028000`; GPIO25_CTRL at `+0xCC` (= 0x4 + 8×25) |
| FUNCSEL SIO | 5 |
| PADS_BANK0_BASE | `0x40038000`; GPIO25 at `+0x68` (= 0x4 + 4×25) |
| SIO_BASE | `0xD0000000`; GPIO_OUT_XOR `+0x28`, GPIO_OE_SET `+0x38` |

Checked against the Pico SDK 2.3.1 register headers.
</details>
