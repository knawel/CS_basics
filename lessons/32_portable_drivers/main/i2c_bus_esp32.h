#ifndef I2C_BUS_ESP32_H
#define I2C_BUS_ESP32_H
#include "i2c_bus.h"

/* I2C master on the ESP32 (default pins: SDA = GPIO 21, SCL = GPIO 22), wired to an i2c_bus_t. */
int i2c_bus_esp32_init(i2c_bus_t *bus, int sda, int scl, uint32_t baud);

#endif
