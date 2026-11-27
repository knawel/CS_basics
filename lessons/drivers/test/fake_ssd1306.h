/* A software SSD1306: parses commands, keeps its own GDDRAM. (Given.) */
#ifndef FAKE_SSD1306_H
#define FAKE_SSD1306_H
#include "i2c_bus.h"

typedef struct {
    uint8_t addr;
    uint8_t gddram[1024];
    bool    display_on;
    bool    charge_pump;
    int     addr_mode;            /* 0 horizontal, 1 vertical, 2 page (reset default) */
    int     col_start, col_end, page_start, page_end;
    int     col, page;
    unsigned data_bytes, transfers;
    uint8_t cmd_log[64];          /* first 64 command bytes, for inspection */
    unsigned cmd_count;
} fake_oled_t;

void fake_oled_attach(fake_oled_t *f, i2c_bus_t *bus, uint8_t addr);

#endif
