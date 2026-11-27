#ifndef I2C_BUS_PICO_H
#define I2C_BUS_PICO_H
#include "hardware/i2c.h"
#include "i2c_bus.h"

/* Initialise I2C peripheral `i2c` on the given pins at `baud` Hz and wire `bus` to it.
 * Enables the internal pull-ups too (weak: ~50 kΩ. Are they enough? Lesson 23, Q2). */
void i2c_bus_pico_init(i2c_bus_t *bus, i2c_inst_t *i2c, unsigned sda, unsigned scl, uint32_t baud);

#endif
