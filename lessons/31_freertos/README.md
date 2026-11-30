# 31: FreeRTOS: tasks, queues and priorities 🧑‍💻

> Not build-verified (no ESP-IDF on the machine this was written on). The APIs are
> standard FreeRTOS and ESP-IDF v5 (`esp_adc/adc_oneshot.h`).

## Goal

In lesson 14 you juggled SysTick, the UART and a button by hand in one main loop with
interrupts. An RTOS gives you **tasks**: several "main loops", each with its own stack,
and a **scheduler** switching between them. Learn what that buys you and what it costs.

## Background

- **Task** = a function + its own stack + a priority. The scheduler always runs the
  highest-priority task that is *ready*. Equal priorities take turns (time slicing) on every tick. ESP-IDF's default tick is 100 Hz = 10 ms (`CONFIG_FREERTOS_HZ` in `idf.py menuconfig`): what does that mean for `vTaskDelay(pdMS_TO_TICKS(5))`?
- **Blocking** (`vTaskDelay`, `xQueueReceive`, mutex take) moves a task out of "ready". A task that
  never blocks starves everything below its priority.
- **Queue:** a thread-safe FIFO that copies items, your lesson-05 ring buffer generalised with blocking.
- **Mutex** vs **binary semaphore:** a mutex has an owner and **priority inheritance**.
- The ESP32 has **two cores**. ESP-IDF runs FreeRTOS in SMP mode; tasks can be pinned to a core.
- Remember the **PSP** from lesson 11's `fault.S`? Every task runs on its own stack via the process stack pointer (Xtensa does the equivalent).

## Tasks

1. Build and run. Implement `TODO(1)`–`TODO(3)`, `TODO(5)`.
2. `TODO(4)`: the hog. For each priority (0, 2, 4, 6) and core, predict first, then observe: which tasks stop? Which watchdog fires (`task_wdt`) and why?
3. Make the queue overflow: slow `display_task` down to 500 ms per receive. Do drops appear, and how many per second? Size the queue so there are no drops with a 300 ms consumer.
4. **Priority inversion:** create a low-priority task that holds `print_lock` for 200 ms, plus a medium-priority hog. Show that the high-priority sensor gets delayed. Swap the mutex for a binary semaphore. Explain the difference in NOTES.md.
5. Look at stack high-water marks and cut every task's stack to "high-water + 30 %". What's the risk?

## Questions

Short answers in `NOTES.md`: a line or two each, bullets are fine.
⭐ = core. The others are optional; do them if they're interesting.

1. ⭐ Compare this design with your lesson-14 superloop with interrupts: what got easier, and what new kinds of bugs appeared?
2. Why is `printf` from several tasks a problem? Is the ESP-IDF `printf` thread-safe on its own (look it up)? Then why does the output still get mixed up?
3. ⭐ `vTaskDelay(50)` vs `vTaskDelayUntil(&last, 50)` in the sensor task: what drifts?
4. What does `configASSERT` do, and what happens on stack overflow (`CONFIG_FREERTOS_CHECK_STACKOVERFLOW`)?
5. ⭐ Why must you never call a blocking FreeRTOS API from an ISR? What are the `...FromISR` variants for?

## Stretch

- Replace the queue with a **stream buffer** or **task notification** and measure latency.
- Run FreeRTOS on the Pico 2 (FreeRTOS-Kernel has an RP2350 port; the Pico SDK integrates it) and compare with the ESP32.
