# 12: Thumb-2 assembly: talk to the CPU directly 🧑‍💻 ⚙️

## Goal

Write real functions in ARM assembly, call them from C (and C from them), and
**measure** what they cost in CPU cycles. The point isn't to write firmware in
assembly. It's to read the compiler's output fluently, which you'll do for the
rest of your career whenever something is "mysteriously slow" or "mysteriously broken".

## Background

- Cheatsheet: [docs/cheatsheets/thumb2.md](../../docs/cheatsheets/thumb2.md)
- **Thumb-2:** a mix of 16- and 32-bit instructions. Cortex-M *only* runs Thumb,
  which is why every function address has bit 0 set (remember lesson 11's kind-2 fault).
- **AAPCS:** the contract between functions. Arguments in `r0`–`r3`, result in `r0`.
  `r4`–`r11` must look untouched when you return. `lr` holds the return address.
  The stack stays 8-byte aligned at every call.
- **`.S` vs `.s`:** a capital S means the C preprocessor runs first (so `#define` and
  `#include` work). Lowercase is raw assembler input.
- **The DWT cycle counter:** a free-running 32-bit counter of CPU clock cycles,
  in the Cortex-M33's debug block. It's the best stopwatch you'll ever have.

## Tasks

`asm_funcs.S` has 8 stub functions. Replace them one at a time. After each one:
`make flash`, then check `results[]` in GDB (`break all_done`). Or count the
LED flashes: N flashes means test N failed.

| # | Function | You'll learn |
|---|---|---|
| 1 | `asm_add3` | arguments in r0–r2, result in r0 |
| 2 | `asm_max` | `cmp`, signed condition codes, **IT blocks** |
| 3 | `asm_sum` | loops, post-indexed loads, the n = 0 edge case (`cbz`) |
| 4 | `asm_delay_cycles` | cycles per instruction; branch cost; tune it with the DWT measurement |
| 5 | `asm_led_toggle` | 32-bit constants and the **literal pool** (`ldr r0, =...`) |
| 6 | `asm_call_twice` | calling C from asm: saving `lr`, callee-saved registers |
| 7 | `asm_copy_words` | `ldmia`/`stmia`, unrolling, **cycles per word** vs the C version |
| 8 | `asm_popcount` | compare against GCC's output for your lesson 03 C code |

Then:
- **Read the compiler's work:** `make disasm` and open `build/app.dis`. Find
  `copy_words_c`. Did GCC unroll it? Rebuild with `make clean && make OPT=-O2`
  and look again.
- **Inline assembly:** in `main.c`, write a C function
  `static inline uint32_t get_primask(void)` using `__asm__ volatile("mrs %0, primask" : "=r"(x));`.
  You'll need `cpsid i`/`cpsie i` the same way in lesson 14.

## Questions

Short answers in `NOTES.md`: a line or two each, bullets are fine.
⭐ = core. The others are optional; do them if they're interesting.

1. For `asm_delay_cycles`, what did the DWT measure for one loop iteration, and why isn't it 1 cycle? (Look up the Cortex-M33 branch timing.)
2. ⭐ Where did the assembler put the constant `0xd0000028` for `ldr r0, =...`? Show the disassembly. Why can't a single Thumb instruction hold an arbitrary 32-bit constant?
3. ⭐ In `asm_call_twice`, which register did you keep `fn` in, and why that one? What would break if you used `r1`?
4. ⭐ Why must the stack stay 8-byte aligned at a call? (Hint: `ldrd`, `double`, and lesson 11's kind 4.)
5. Cycles per word: your simple copy, your `ldm`/`stm` copy, and GCC's at `-Og` and `-O2`. Explain the ranking.
6. In the pass case, the harness blinks with *your* `asm_led_toggle` and `asm_delay_cycles` only. How fast is the system clock right now? (Count the blinks and use your cycle measurement. You'll set it explicitly in lesson 13.)
7. ⭐ When is writing assembly by hand actually justified in modern firmware? Give 3 cases (hint: you've already written two of them).

## Stretch

- Rewrite `Reset_Handler` in `../common/rp2350/` entirely in assembly (`.data` copy with `ldm`/`stm`, `.bss` zero, `bl main`).
- `asm_memset_words` with 4× unrolled `stmia` of the same register.
- Look up `SMULL`/`UMULL` and write a 32×32 → 64-bit multiply that returns `uint64_t` (r0:r1).
- Turn on the FPU (`CPACR`, Armv8-M ARM), build with `-mfloat-abi=hard -mfpu=fpv5-sp-d16`, and compare a float loop's cycle count against soft-float.

<details><summary>Hint: asm_delay_cycles</summary>

On the M33, a `subs` plus a *taken* `bne` takes about 2 cycles per iteration. So halve `n` first: `lsrs r0, r0, #1`. Don't forget n < 2 (it would loop 2³² times!).
</details>

<details><summary>Hint: asm_call_twice</summary>

```asm
push  {r4, lr}      @ r4 is callee-saved: whatever we keep in it survives blx
mov   r4, r0        @ keep fn
mov   r0, r1        @ first argument = x
blx   r4
blx   r4
pop   {r4, pc}      @ restore r4 and return in one instruction
```
Why push two registers when only `lr` is needed for the return? (Q4)
</details>
