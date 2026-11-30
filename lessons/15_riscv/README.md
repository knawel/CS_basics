# 15 (bonus): The same blink on RISC-V 🧑‍💻 ⚙️

## Goal

The RP2350 contains **two kinds of CPU cores**: 2× Arm Cortex-M33 and 2× Hazard3
RISC-V. The boot ROM picks which kind to start from the IMAGE_DEF. Port your
lesson-10 blink to RISC-V and compare the two architectures *on the same chip*,
with the same peripherals at the same addresses.

## What changes and what doesn't

| | Arm (lessons 10–14) | RISC-V (Hazard3) |
|---|---|---|
| Toolchain | `arm-none-eabi-gcc` | `riscv32-unknown-elf-gcc` (or `riscv64-...` with `-march=rv32imac_zicsr_zifencei -mabi=ilp32`) |
| IMAGE_DEF | EXE, ARM, Secure | EXE, **RISC-V** (find the CPU field value in the datasheet / `picobin.h`) |
| Entry | the boot ROM reads SP + PC from the vector table | no hardware vector table to take SP from: **you set `sp` in assembly**. Find in the datasheet where the boot ROM enters a RISC-V image (or add an explicit ENTRY_POINT item to the IMAGE_DEF) |
| Interrupts | NVIC, vector table of addresses | `mtvec` CSR, plus Hazard3's own interrupt controller (Xh3irq) |
| Registers | r0–r15 | x0–x31 (`x0` is always zero!), ABI names a0–a7, t0–t6, s0–s11, ra, sp |
| GPIO / RESETS / PADS / SIO | **identical**: same addresses, same `gpio.c` | |

## Tasks

1. Install a RISC-V toolchain (docs/setup.md §4).
2. Create `image_def.S` for RISC-V. Look up the IMAGE_TYPE flags in the
   datasheet ("Image definitions") and verify with
   `grep -n CPU_RISCV $PICO_SDK_PATH/src/common/boot_picobin_headers/include/boot/picobin.h`.
3. Write `start.S`: set `sp` (`la sp, __stack_top`), set `gp`
   (look up "global pointer relaxation"), copy `.data`, zero `.bss`, `call main`.
4. Adapt your linker script: the entry code must be at the start of flash; the IMAGE_DEF stays in the first 4 KB.
5. Reuse `gpio.c` **unchanged**. `main.c` should be identical to your Arm version.
6. `picotool uf2 convert ... --family rp2350-riscv`, then flash. `picotool info -a` should show "RISC-V".
7. Compare: `objdump -d` the same `gpio_toggle` and the same `asm_popcount`-style
   loop on both. Code size (`size`) for the whole program on both.

## Questions

Short answers in `NOTES.md`: a line or two each, bullets are fine.
⭐ = core. The others are optional; do them if they're interesting.

1. RISC-V has no "load 32-bit constant" instruction either. What does the assembler turn `li a0, 0xd0000028` into? Compare with Arm's literal pool.
2. ⭐ Why does RISC-V need explicit code to set `sp`, while Cortex-M doesn't?
3. ⭐ Which is smaller for your program: Thumb-2 or RV32 with the C (compressed) extension? Why?
4. How does a RISC-V function return? Where is the return address kept, and what happens to it in a nested call?

<details><summary>Hint: debugging</summary>

OpenOCD has `target/rp2350-riscv.cfg`. Your debug probe works the same way.
</details>
