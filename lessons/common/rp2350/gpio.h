/*
 * gpio.h: the API of your GPIO driver (given). YOU write gpio.c at the end of lesson 10.
 * Lessons 11+ use only these functions to touch pins.
 */
#ifndef GPIO_H
#define GPIO_H

#include <stdbool.h>

/* Release IO_BANK0 and PADS_BANK0 from reset. Safe to call more than once. */
void gpio_init(void);

/* Route `pin` to a peripheral (FUNCSEL) and un-isolate its pad (clear ISO and OD, set IE). */
void gpio_set_function(unsigned pin, unsigned funcsel);

/* Pin driven by the SIO, output enabled, initially low. */
void gpio_init_output(unsigned pin);

/* Pin driven by the SIO, output disabled, input enabled, optional pull-up. */
void gpio_init_input(unsigned pin, bool pull_up);

void gpio_put(unsigned pin, bool high);
void gpio_toggle(unsigned pin);
bool gpio_get(unsigned pin);

#define GPIO_FUNC_UART 2u
#define GPIO_FUNC_SIO  5u
#define LED_PIN        25u

#endif
