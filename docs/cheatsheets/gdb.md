# GDB cheatsheet (embedded)

## Connect (lesson 12)

```sh
# terminal 1: start the debug server
openocd -f interface/cmsis-dap.cfg -f target/rp2350.cfg -c "adapter speed 5000"

# terminal 2: connect
arm-none-eabi-gdb build/app.elf
(gdb) target extended-remote :3333
(gdb) monitor reset halt        # "monitor" sends a command to OpenOCD
(gdb) load                      # write the ELF to flash
(gdb) break main
(gdb) continue
```

## Everyday commands

| Command | Does |
|---|---|
| `b main` / `b file.c:42` / `b *0x10000100` | breakpoint (by function / line / address) |
| `c` / `s` / `n` / `finish` | continue / step into / step over / run until return |
| `si` / `ni` | step one **instruction** |
| `info registers` / `i r pc sp lr` | CPU registers |
| `p var` / `p/x var` / `p &var` / `p sizeof(x)` | print (hex, address, size) |
| `x/8xw 0xd0000010` | examine 8 words in hex at an address (registers!) |
| `x/10i $pc` | disassemble 10 instructions from the PC |
| `set {uint32_t}0xd0000018 = (1<<25)` | write memory, e.g. turn the LED on by hand |
| `bt` | backtrace |
| `info symbol 0x10000234` | which function contains this address |
| `watch var` / `rwatch` / `awatch` | stop when a variable is written / read / accessed |
| `display/i $pc` | show the current instruction after every step |
| `layout asm` / `layout split` / `tui disable` | text UI views |
| `monitor reset halt` | reset the target, stop at the first instruction |

## HardFault triage (Cortex-M)

```
(gdb) p/x $sp
(gdb) x/8xw $sp           # stacked r0, r1, r2, r3, r12, lr, pc, xpsr
(gdb) info symbol <stacked pc>
(gdb) p/x *(uint32_t*)0xE000ED28   # CFSR: why it faulted
(gdb) p/x *(uint32_t*)0xE000ED38   # BFAR: bad address (if BFARVALID)
```
