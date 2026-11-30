# 31 notes: FreeRTOS: tasks, queues and priorities

Short answers are fine: a line or two, bullets, a sketch.
⭐ = core. Delete the optional questions you skip, or leave them empty.

## Tasks

### Task 2: the hog (predict first)

| priority | core | predict: which tasks stop? | observed | which watchdog fired? |
|---|---|---|---|---|
| 0 | | | | |
| 2 | | | | |
| 4 | | | | |
| 6 | | | | |

### Task 4: priority inversion, mutex vs binary semaphore
- 

## Questions

1. ⭐ Compare this design with your lesson-14 superloop with interrupts: what got easier, and what new kinds of bugs appeared?
   - 

2. Why is `printf` from several tasks a problem? Is the ESP-IDF `printf` thread-safe on its own (look it up)? Then why does the output still get mixed up?
   - 

3. ⭐ `vTaskDelay(50)` vs `vTaskDelayUntil(&last, 50)` in the sensor task: what drifts?
   - 

4. What does `configASSERT` do, and what happens on stack overflow (`CONFIG_FREERTOS_CHECK_STACKOVERFLOW`)?
   - 

5. ⭐ Why must you never call a blocking FreeRTOS API from an ISR? What are the `...FromISR` variants for?
   -
