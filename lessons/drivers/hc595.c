/* hc595.c: YOUR driver. Datasheet: timing diagram + function table. Tests: make test */
#include "hc595.h"

void hc595_write(hc595_t *h, const uint8_t *data)
{
    /* TODO: think first. Which byte must go out FIRST so that data[0] ends up in chip 0?
     * Which bit of a byte goes out first so that bit 7 ends up on QH?
     * Data is sampled on the RISING edge of SRCLK: set SER, then SRCLK low → high.
     * Finally RCLK low → high. */
    (void)h; (void)data;
}
