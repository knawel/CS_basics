/* i2c_bus_pico.c: i2c_bus_t on top of the Pico SDK. YOU write it (lesson 23). */
#include "i2c_bus_pico.h"
#include "hardware/gpio.h"
#include "pico/stdlib.h"

#define I2C_TIMEOUT_US 20000u

static int pico_write(i2c_bus_t *bus, uint8_t addr, const uint8_t *src, size_t len, bool nostop)
{
    /* TODO(1): i2c_write_timeout_us(bus->ctx, ...). Map PICO_ERROR_GENERIC → I2C_ERR_NACK,
     * PICO_ERROR_TIMEOUT → I2C_ERR_TIMEOUT. len == 0 is not supported by the hardware: return I2C_ERR_NACK. */
    (void)bus; (void)addr; (void)src; (void)len; (void)nostop;
    return I2C_ERR_NACK;
}

static int pico_read(i2c_bus_t *bus, uint8_t addr, uint8_t *dst, size_t len, bool nostop)
{
    /* TODO(1) */
    (void)bus; (void)addr; (void)dst; (void)len; (void)nostop;
    return I2C_ERR_NACK;
}

static void pico_sleep(i2c_bus_t *bus, uint32_t us)
{
    (void)bus;
    sleep_us(us);
}

void i2c_bus_pico_init(i2c_bus_t *bus, i2c_inst_t *i2c, unsigned sda, unsigned scl, uint32_t baud)
{
    i2c_init(i2c, baud);
    gpio_set_function(sda, GPIO_FUNC_I2C);
    gpio_set_function(scl, GPIO_FUNC_I2C);
    gpio_pull_up(sda);
    gpio_pull_up(scl);
    bus->write = pico_write;
    bus->read = pico_read;
    bus->sleep_us = pico_sleep;
    bus->ctx = i2c;
}
