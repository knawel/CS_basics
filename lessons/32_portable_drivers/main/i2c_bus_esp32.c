/*
 * i2c_bus_esp32.c: i2c_bus_t on top of ESP-IDF's I2C master driver (driver/i2c_master.h, IDF >= 5.2).
 *
 * The interesting part: the APIs don't match 1:1.
 *   - Our interface: write(addr, ..., nostop = true) then read(addr, ...), with a repeated START.
 *   - ESP-IDF: i2c_master_transmit(), i2c_master_receive(), and
 *     i2c_master_transmit_receive() (write + repeated START + read in one call).
 *     There is no "write without STOP, then return to the caller".
 *   - ESP-IDF addresses DEVICES (i2c_master_bus_add_device → a handle per address),
 *     our interface passes the address on every call.
 *
 * Design decisions for YOU (write them down in NOTES.md):
 *   1. write(..., nostop = true): don't send yet. Keep the bytes in a small pending buffer.
 *      The following read() sends pending + read via i2c_master_transmit_receive().
 *   2. Device handles: keep a small table {addr → handle}, created on first use.
 *   3. Errors: ESP_ERR_TIMEOUT → I2C_ERR_TIMEOUT, other errors → I2C_ERR_NACK.
 *      (A NACK shows up as ESP_FAIL or ESP_ERR_INVALID_STATE depending on the version: check!)
 *   4. ACK polling for the EEPROM: i2c_master_probe() exists. Do you need it, or does write() suffice?
 */
#include "i2c_bus_esp32.h"
#include <string.h>
#include "driver/i2c_master.h"
#include "esp_rom_sys.h"

typedef struct {
    i2c_master_bus_handle_t bus;
    uint32_t                baud;
    struct {
        uint8_t                 addr;
        i2c_master_dev_handle_t dev;
    } devs[4];
    unsigned n_devs;
    uint8_t  pending[8];
    size_t   pending_len;
    uint8_t  pending_addr;
} esp_i2c_ctx_t;

static esp_i2c_ctx_t ctx;

static int esp_write(i2c_bus_t *bus, uint8_t addr, const uint8_t *src, size_t len, bool nostop)
{
    /* TODO(1) */
    (void)bus; (void)addr; (void)src; (void)len; (void)nostop;
    return I2C_ERR_NACK;
}

static int esp_read(i2c_bus_t *bus, uint8_t addr, uint8_t *dst, size_t len, bool nostop)
{
    /* TODO(2) */
    (void)bus; (void)addr; (void)dst; (void)len; (void)nostop;
    return I2C_ERR_NACK;
}

static void esp_sleep(i2c_bus_t *bus, uint32_t us)
{
    (void)bus;
    esp_rom_delay_us(us);   /* busy-wait. Would vTaskDelay be better here? For 100 us? */
}

int i2c_bus_esp32_init(i2c_bus_t *bus, int sda, int scl, uint32_t baud)
{
    i2c_master_bus_config_t cfg = {
        .i2c_port = -1,                      /* auto-select */
        .sda_io_num = sda,
        .scl_io_num = scl,
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .glitch_ignore_cnt = 7,
        .flags.enable_internal_pullup = true,
    };
    memset(&ctx, 0, sizeof ctx);
    ctx.baud = baud;
    if (i2c_new_master_bus(&cfg, &ctx.bus) != ESP_OK)
        return I2C_ERR_NACK;
    bus->write = esp_write;
    bus->read = esp_read;
    bus->sleep_us = esp_sleep;
    bus->ctx = &ctx;
    return I2C_OK;
}
