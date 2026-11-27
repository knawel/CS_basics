/* Every variable here lands in a different section. Predict which one. */
#include <stdint.h>

const uint8_t  sine_table[8]   = {0, 49, 90, 117, 127, 117, 90, 49};
uint8_t        calibration[16] = {1, 2, 3, 4};
uint8_t        rx_buffer[4096];
static uint32_t boot_count     = 1;
static uint32_t error_count;
const char    *device_name     = "pico2";

uint32_t next_boot(void)
{
    static uint32_t calls;          /* a static local: which section? */
    calls++;
    return ++boot_count + error_count + calls;
}
