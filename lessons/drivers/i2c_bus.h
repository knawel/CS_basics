/*
 * i2c_bus.h: the ONLY way drivers talk to an I2C bus. (Given.)
 *
 * A driver receives an i2c_bus_t* and calls bus->write / bus->read. Who
 * implements them decides where the bytes go:
 *   - test/fake_*.c          a simulated chip on your laptop (lessons 23, 24)
 *   - lesson 23: i2c_bus_pico.c   the RP2350 I2C peripheral via the Pico SDK
 *   - lesson 32: i2c_bus_esp32.c  ESP-IDF
 * Same driver code, three platforms. That's the point.
 */
#ifndef I2C_BUS_H
#define I2C_BUS_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define I2C_OK            0
#define I2C_ERR_NACK    (-1)   /* no device answered, or the device is busy */
#define I2C_ERR_TIMEOUT (-2)

typedef struct i2c_bus i2c_bus_t;

struct i2c_bus {
    /* Send START, 7-bit addr + W, then len bytes. nostop = true: no STOP at the end
     * (the next transfer starts with a repeated START). Returns len, or I2C_ERR_*.
     * NOTE: len must be >= 1. The RP2xxx I2C block can't do zero-length writes. */
    int (*write)(i2c_bus_t *bus, uint8_t addr, const uint8_t *src, size_t len, bool nostop);

    /* Send START, addr + R, read len bytes (ACK all but the last), STOP unless nostop. */
    int (*read)(i2c_bus_t *bus, uint8_t addr, uint8_t *dst, size_t len, bool nostop);

    void (*sleep_us)(i2c_bus_t *bus, uint32_t us);

    void *ctx;   /* implementation data (which peripheral, or the fake chip) */
};

#endif
