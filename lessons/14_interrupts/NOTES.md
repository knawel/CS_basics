# 14 notes: Interrupts: doing several things "at once"

Short answers are fine: a line or two, bullets, a sketch.
⭐ = core. Delete the optional questions you skip, or leave them empty.

## Tasks

### Task 4: `rx_dropped`
- 

### Task 6: the race (timeline)
```
main:  
ISR:   
```

## Questions

1. ⭐ Why does every handler need to be **in the vector table** *and* enabled in the NVIC *and* enabled in the peripheral? What happens if you forget each one?
   - 

2. Unused vector entries are 0 in a designated-initialiser table. What happens if such an IRQ fires? What's a better default?
   - 

3. ⭐ Why must `UART0_IRQHandler` drain the FIFO **in a loop**? Why do you also need the *receive timeout* interrupt (RTIM)?
   - 

4. Why does the IO_BANK0 interrupt need an explicit acknowledge (write-1-to-clear), but the UART's doesn't?
   - 

5. ⭐ In `race_check`, which interleaving makes `a != b`? Would making `pair_a`/`pair_b` "more volatile" help? Why does `irq_save`/`irq_restore` fix it?
   - 

6. Why does `irq_restore` write back the old PRIMASK instead of simply executing `cpsie i`?
   - 

7. `millis() - next_blink` is cast to `int32_t`. What bug does the cast prevent, and after how many days would it show up?
   - 

8. ⭐ Your ring buffer from lesson 05 has one producer (ISR) and one consumer (main). Why is it safe **without** a critical section, when `pair_a/pair_b` isn't?
   - 

9. What happens to the system if `UART0_IRQHandler` calls `uprintf` with a long message at 115200 baud? (Lesson 13 Q8.)
   -
