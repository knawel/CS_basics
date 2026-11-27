/*
 * asm_funcs.S: YOU write these functions in Thumb-2 assembly.
 *
 * Rules (AAPCS, docs/cheatsheets/thumb2.md):
 *   - arguments arrive in r0..r3, the result goes back in r0
 *   - r0-r3 and r12 are yours to trash; r4-r11 must be preserved (push/pop)
 *   - return with `bx lr` (or `pop {..., pc}`)
 *
 * Each function has a stub that returns a wrong value, so everything links
 * from the start. Replace the stubs one at a time. main.c tests them all.
 */
    .syntax unified
    .cpu cortex-m33
    .thumb

/* Helper macro: declares a global Thumb function. Read it: it's the same 4 lines every time. */
.macro FUNC name
    .section .text.\name, "ax"
    .global \name
    .type   \name, %function
    .align  2
\name:
.endm

/* ---------------------------------------------------------------------------
 * 1. uint32_t asm_add3(uint32_t a, uint32_t b, uint32_t c)  →  a + b + c
 */
FUNC asm_add3
    movs    r0, #0          /* TODO(1) */
    bx      lr

/* ---------------------------------------------------------------------------
 * 2. uint32_t asm_max(int32_t a, int32_t b)  →  the larger value (SIGNED compare)
 *    Write it twice in your head: once with a branch, once with an IT block
 *    (`it gt` / `movgt`). Keep the branch-free version.
 */
FUNC asm_max
    movs    r0, #0          /* TODO(2) */
    bx      lr

/* ---------------------------------------------------------------------------
 * 3. uint32_t asm_sum(const uint32_t *p, uint32_t n)  →  p[0] + ... + p[n-1]
 *    Use a post-indexed load: `ldr r3, [r0], #4` (load, then r0 += 4).
 *    n may be 0!
 */
FUNC asm_sum
    movs    r0, #0          /* TODO(3) */
    bx      lr

/* ---------------------------------------------------------------------------
 * 4. void asm_delay_cycles(uint32_t n): spin for about n CPU cycles.
 *    A `subs` + `bne` loop. main.c measures how many cycles one iteration
 *    REALLY takes with the DWT cycle counter. Adjust so the measurement matches n.
 */
FUNC asm_delay_cycles
    bx      lr              /* TODO(4) */

/* ---------------------------------------------------------------------------
 * 5. void asm_led_toggle(void): toggle GPIO 25 by writing (1 << 25) to the
 *    SIO GPIO_OUT_XOR register. Load the 32-bit address with `ldr r0, =0x...`
 *    and find out (disassembly!) where the assembler put that constant.
 */
FUNC asm_led_toggle
    bx      lr              /* TODO(5) */

/* ---------------------------------------------------------------------------
 * 6. uint32_t asm_call_twice(uint32_t (*fn)(uint32_t), uint32_t x)  →  fn(fn(x))
 *    Calling a function from asm: `blx` overwrites lr, so save it first.
 *    You also need to keep `fn` somewhere that survives the call. Which registers survive?
 */
FUNC asm_call_twice
    movs    r0, #0          /* TODO(6) */
    bx      lr

/* ---------------------------------------------------------------------------
 * 7. void asm_copy_words(uint32_t *dst, const uint32_t *src, uint32_t n)
 *    Copy n words. Then make a faster version: copy 4 words per iteration with
 *    `ldmia r1!, {r3, r4, r5, r6}` / `stmia r0!, {...}` and finish the remainder one
 *    by one. (r4-r6 are callee-saved: push/pop!) main.c compares the cycle counts.
 *    Stretch: use it for the .data copy in your startup.c.
 */
FUNC asm_copy_words
    bx      lr              /* TODO(7) */

/* ---------------------------------------------------------------------------
 * 8. uint32_t asm_popcount(uint32_t x): count the 1 bits. Lesson 03, again, in asm.
 *    Compare your instruction count with what GCC produced for your C version (make disasm).
 */
FUNC asm_popcount
    movs    r0, #0          /* TODO(8) */
    bx      lr
