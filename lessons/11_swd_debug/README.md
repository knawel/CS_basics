# 11: SWD debugging: see inside the running chip 📖 🧩

## Goal

Stop guessing. Set up a real hardware debugger: **halt the CPU, read and
write registers and memory, single-step instructions**, and find the cause of a
crash from the clues the CPU leaves behind. From now on, "it doesn't work" is
always followed by "let me look".

## Background

- **SWD** (Serial Wire Debug) is a 2-wire debug port built into every Cortex-M.
  Through it, a probe can halt the core and read or write any address, even while the program runs.
- **The chain:** `GDB` ⇄ (TCP :3333) ⇄ `OpenOCD` ⇄ (USB, CMSIS-DAP) ⇄ **debugprobe** ⇄ (SWD) ⇄ **Pico 2**
- Your **Pico (RP2040)** becomes the probe by running Raspberry Pi's `debugprobe`
  firmware. It also gives you a **USB-to-UART bridge**, which you'll use in lesson 13.
- **Faults:** when something illegal happens, the Cortex-M33 raises an
  exception. Without dedicated handlers, everything escalates to **HardFault**. The
  CPU has saved the registers on the stack, and the **CFSR** register says *why*.

## Wiring

Flash the probe first: download `debugprobe_on_pico.uf2` from
<https://github.com/raspberrypi/debugprobe/releases>, hold BOOTSEL on the
**Pico (RP2040)**, and drag the file onto it.

```
  Pico (probe)                    Pico 2 (target)
  ───────────                     ──────────────
  GP2  ─────────── SWCLK ───────  SWCLK  (3-pin debug header, bottom edge)
  GP3  ─────────── SWDIO ───────  SWDIO
  GND  ─────────── GND ─────────  GND    (debug header middle pin)
  GP4  (UART TX) ─────────────── GP1  (UART0 RX)   ← for lesson 13, wire it now
  GP5  (UART RX) ─────────────── GP0  (UART0 TX)
```
Power each board from its own USB cable (simplest), or power the Pico 2
from the probe's VSYS. Never connect both 3V3 pins together while both boards are on USB.

## Tasks

### 1. First contact 📖
```sh
make                                     # needs your lesson-10 files in ../common/rp2350/
openocd -f interface/cmsis-dap.cfg -f target/rp2350.cfg -c "adapter speed 5000"
# in a second terminal:
arm-none-eabi-gdb build/app.elf -ex "target extended-remote :3333"
(gdb) monitor reset halt
(gdb) load
(gdb) info registers                     # where is the PC right after reset? Why there?
(gdb) x/4xw 0x10000000                   # your vector table!
(gdb) break main
(gdb) continue
```

### 2. Control the hardware by hand 📖
With the CPU halted, use the GDB commands from the cheatsheet ([docs/cheatsheets/gdb.md](../../docs/cheatsheets/gdb.md)):
- turn the LED on and off by **writing to SIO registers from GDB** (no code involved)
- read `blink_count`, let it run for 5 s, halt (`ctrl-c`), and read it again
- set a **watchpoint** on `blink_count` and see what breaks
- `si` through one `gpio_toggle()` call, one instruction at a time. Watch `pc` and `lr`.

### 3. VS Code 📖
Open `main.c`, press **F5** (config "Pico 2 bare metal (debugprobe)"). Find:
the **Peripherals** view (from the SVD file) → `SIO` → `GPIO_OUT`. Toggle the
LED by editing the register value there.

### 4. Crash investigation 🧩
Implement `TODO(1)` and `TODO(2)` in `hardfault_c`. Then, for **each** `fault_kind`
1–6, without reading the `crash()` source first:
1. `set var fault_kind = N`, then `continue`. It stops at the `bkpt`.
2. `p fault_info` and `p/x fault_info`.
3. `info symbol <fault_info.pc>` and `list *<fault_info.pc>`: which line crashed?
4. Fill in this table in NOTES.md:

| kind | CFSR (hex) | bit(s) set | your `reason` | faulting PC → line | why is it illegal? |
|---|---|---|---|---|---|

### 5. A bug you didn't plant 📖
Remove the `volatile` from `blink_count`, build with `make OPT=-O2`, and
try the watchpoint from task 2 again. What changed, and why?

## Questions

Short answers in `NOTES.md`: a line or two each, bullets are fine.
⭐ = core. The others are optional; do them if they're interesting.

1. ⭐ After `monitor reset halt`, which instruction is the PC at, and who put it there?
2. What's the difference between `step`/`next` and `stepi`/`nexti`?
3. Why can GDB write to the SIO registers while the CPU is halted? Who performs the write?
4. ⭐ Kind 6 might show `IMPRECISERR` instead of `PRECISERR`. What does "imprecise" mean, and why does it make debugging harder?
5. ⭐ For kind 2: why exactly is `0x10000100` an invalid target for a function pointer on Cortex-M?
6. `fault.S` chooses between MSP and PSP. When would the PSP be in use? (Preview: FreeRTOS in lesson 31.)
7. ⭐ Why do we route faults to a breakpoint plus a fast blink, instead of resetting the chip?

## Stretch

- Enable the separate UsageFault/BusFault/MemManage handlers (`SHCSR`) and give each its own handler.
- Write a GDB script file (`.gdbinit` in this folder) that defines a `fault` command which prints the decoded fault info.
- OpenOCD's `rp2350.cfg` exposes both cores to GDB as threads: try `info threads`. What is core 1 doing right now? (Hint: the boot ROM parks it.)

<details><summary>Hint: CFSR bits</summary>

UFSR (bit 16 + n): UNDEFINSTR=0, INVSTATE=1, INVPC=2, NOCP=3, STKOF=4, UNALIGNED=8, DIVBYZERO=9.
BFSR (bit 8 + n): IBUSERR=0, PRECISERR=1, IMPRECISERR=2, UNSTKERR=3, STKERR=4, LSPERR=5, BFARVALID=7.
</details>
