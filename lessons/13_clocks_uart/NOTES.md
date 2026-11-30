# 13 notes: Clocks and UART: your chip learns to talk

Short answers are fine: a line or two, bullets, a sketch.
⭐ = core. Delete the optional questions you skip, or leave them empty.

## Questions

1. ⭐ Why does a UART need an accurate clock, but SPI and I2C don't? (Hint: who sends the clock?)
   - 

2. ⭐ What baud rate do you *actually* get with IBRD=6, FBRD=33 at 12 MHz? What's the error in %? How much error can 8N1 tolerate?
   - 

3. Why must the PL011 `LCR_H` be written *after* `IBRD`/`FBRD`?
   - 

4. `CTRL.ENABLE` for the XOSC isn't one bit but a 12-bit magic value (`0xFAB`). Why would a chip designer do that?
   - 

5. Why is `uart_puts` converting `\n` to `\r\n`? What happens in `tio` without it?
   - 

6. `vformat` has no float support. What would `%f` pull in, and how much flash would it cost? (Try it: link a host `snprintf("%f")` for ARM with `--specs=nano.specs` and compare `size`.)
   - 

7. ⭐ Why is `REG(DWT_CYCCNT) - last >= clocks_sys_hz()` correct even when CYCCNT wraps around (every ~6 minutes at 12 MHz)? It's the same arithmetic as lesson 05's ring buffer.
   - 

8. ⭐ `uart_putc` blocks when the FIFO is full. At 115200 baud, how long does printing an 80-character line take? Why does that matter inside an interrupt handler (lesson 14)?
   -
