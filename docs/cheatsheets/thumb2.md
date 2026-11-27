# Thumb-2 / Cortex-M33 assembly cheatsheet

## Registers

| Reg | Role (AAPCS) |
|---|---|
| r0–r3 | arguments and return value (r0, or r0:r1 for 64-bit). **Caller-saved.** |
| r4–r11 | **callee-saved**: if you use them, push/pop them |
| r12 (ip) | scratch |
| r13 (sp) | stack pointer: full-descending, 8-byte aligned at calls |
| r14 (lr) | return address (bit 0 = 1 means Thumb) |
| r15 (pc) | program counter |
| xPSR | flags N Z C V, exception number |

## Core instructions

```asm
mov   r0, #42            @ r0 = 42           (small constants)
ldr   r0, =0xd0000018    @ r0 = big constant (assembler puts it in a literal pool)
movw  r0, #0x0018        @ low 16 bits ...
movt  r0, #0xd000        @ ... high 16 bits
ldr   r1, [r0]           @ r1 = *(uint32_t*)r0
ldr   r1, [r0, #4]       @ r1 = *(uint32_t*)(r0 + 4)
str   r1, [r0]           @ *(uint32_t*)r0 = r1
ldrb / strb, ldrh / strh @ 8 / 16-bit loads and stores
add   r0, r0, #1         @ r0 += 1    (adds = also sets flags)
sub   r0, r0, r1
lsl   r0, r1, #3         @ r0 = r1 << 3
lsr / asr                @ logical / arithmetic shift right
and / orr / eor / bic    @ &, |, ^, &~
cmp   r0, #10            @ set flags from r0 - 10
b     label              @ jump
beq / bne / blt / bge / bhi / blo     @ conditional jumps (signed: lt/ge, unsigned: lo/hs/hi)
bl    func               @ call (lr = return address)
bx    lr                 @ return
push  {r4, r5, lr}       @ save
pop   {r4, r5, pc}       @ restore and return in one go
subs  r0, r0, #1         @ decrement and set flags ...
bne   loop               @ ... loop until zero
nop / wfi / cpsid i / cpsie i / dsb / isb
```

## File skeleton (`.S` = assembly run through the C preprocessor first)

```asm
    .syntax unified
    .cpu cortex-m33
    .thumb

    .section .text.my_func, "ax"
    .global my_func
    .type   my_func, %function
my_func:                 @ uint32_t my_func(uint32_t a, uint32_t b)
    add   r0, r0, r1
    bx    lr
    .size my_func, . - my_func
```

`.type ..., %function` matters: it makes the linker set bit 0 of the address
(Thumb), so calls from C work.
