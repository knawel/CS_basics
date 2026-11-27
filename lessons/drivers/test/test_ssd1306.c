#include <string.h>
#include "fake_ssd1306.h"
#include "font5x7.h"
#include "ssd1306.h"
#include "test.h"

static fake_oled_t oled;
static i2c_bus_t bus;
static ssd1306_t d;

static void setup(void)
{
    fake_oled_attach(&oled, &bus, SSD1306_ADDR);
    CHECK_EQ(ssd1306_init(&d, &bus, SSD1306_ADDR), I2C_OK);
}

static void test_init(void)
{
    setup();
    CHECK(oled.display_on);
    CHECK(oled.charge_pump);
    CHECK_EQ(oled.addr_mode, 0);
}

static void test_pixel_layout(void)
{
    setup();
    gfx_pixel(&d, 0, 0, true);
    CHECK_EQ(d.fb[0], 0x01);
    gfx_pixel(&d, 0, 7, true);
    CHECK_EQ(d.fb[0], 0x81);
    gfx_pixel(&d, 5, 8, true);
    CHECK_EQ(d.fb[128 + 5], 0x01);
    gfx_pixel(&d, 127, 63, true);
    CHECK_EQ(d.fb[1023], 0x80);
    gfx_pixel(&d, 0, 0, false);
    CHECK_EQ(d.fb[0], 0x80);
    CHECK(gfx_get_pixel(&d, 127, 63));
    CHECK(!gfx_get_pixel(&d, 1, 1));
}

static void test_clipping(void)
{
    setup();
    gfx_pixel(&d, -1, 0, true);
    gfx_pixel(&d, 128, 0, true);
    gfx_pixel(&d, 0, 64, true);
    gfx_pixel(&d, 5, -100, true);
    static const uint8_t zero[1024];
    CHECK(memcmp(d.fb, zero, sizeof zero) == 0);
    CHECK(!gfx_get_pixel(&d, -1, -1));
}

static int count_pixels(void)
{
    int n = 0;
    for (int y = 0; y < 64; y++)
        for (int x = 0; x < 128; x++)
            n += gfx_get_pixel(&d, x, y);
    return n;
}

static void test_lines(void)
{
    setup();
    gfx_line(&d, 0, 0, 9, 0);                  /* horizontal: 10 pixels */
    CHECK_EQ(count_pixels(), 10);
    gfx_clear(&d);
    gfx_line(&d, 3, 9, 3, 0);                  /* vertical, drawn upwards */
    CHECK_EQ(count_pixels(), 10);
    gfx_clear(&d);
    gfx_line(&d, 10, 10, 0, 0);                /* diagonal, backwards */
    CHECK_EQ(count_pixels(), 11);
    CHECK(gfx_get_pixel(&d, 5, 5));
    gfx_clear(&d);
    gfx_line(&d, 0, 0, 20, 5);                 /* shallow: one pixel per column */
    CHECK_EQ(count_pixels(), 21);
    CHECK(gfx_get_pixel(&d, 20, 5));
    gfx_clear(&d);
    gfx_line(&d, 2, 30, 4, 0);                 /* steep: one pixel per row */
    CHECK_EQ(count_pixels(), 31);
}

static void test_rect(void)
{
    setup();
    gfx_rect(&d, 10, 10, 5, 4, false);         /* outline: 2*5 + 2*2 */
    CHECK_EQ(count_pixels(), 14);
    gfx_clear(&d);
    gfx_rect(&d, 10, 10, 5, 4, true);
    CHECK_EQ(count_pixels(), 20);
}

static void test_char(void)
{
    setup();
    CHECK_EQ(gfx_char(&d, 0, 0, '0'), 6);
    for (int col = 0; col < 5; col++)
        CHECK_EQ(d.fb[col], font5x7['0' - FONT_FIRST][col]);
    gfx_clear(&d);
    gfx_char(&d, 10, 3, 'A');                  /* not page-aligned: straddles bits of 2 pages */
    for (int col = 0; col < 5; col++)
        for (int row = 0; row < 7; row++)
            CHECK_EQ(gfx_get_pixel(&d, 10 + col, 3 + row), (font5x7['A' - FONT_FIRST][col] >> row) & 1);
}

static void test_flush(void)
{
    setup();
    gfx_text(&d, 0, 0, "10A");
    gfx_line(&d, 0, 63, 127, 0);
    oled.col = 17;                             /* the controller's pointer is somewhere random */
    oled.page = 3;
    CHECK_EQ(ssd1306_flush(&d), I2C_OK);
    CHECK_EQ(oled.data_bytes, 1024);
    CHECK(memcmp(oled.gddram, d.fb, 1024) == 0);
}

int main(void)
{
    RUN(test_init);
    RUN(test_pixel_layout);
    RUN(test_clipping);
    RUN(test_lines);
    RUN(test_rect);
    RUN(test_char);
    RUN(test_flush);
    return TEST_REPORT();
}
