#include "hc595_spi.h"
#include "hardware/gpio.h"
#include "hardware/spi.h"

#define PIN_SCK  18
#define PIN_TX   19
#define PIN_RCLK 17

static unsigned chips;

void hc595_spi_init(unsigned n_chips, uint32_t baud)
{
    chips = n_chips;
    /* TODO(4): spi_init(spi0, baud); spi_set_format(...): 8 bits, which CPOL/CPHA
     * (mode 0..3) matches "the 595 samples SER on the RISING edge of SRCLK"?  MSB first.
     * gpio_set_function() for SCK and TX; RCLK as a normal output, low. */
    (void)baud;
}

void hc595_spi_write(const uint8_t *data)
{
    /* TODO(5): send the bytes (in which order? same question as hc595.c), wait until
     * the SPI is really done (spi_write_blocking returns when the FIFO is drained,
     * but is the LAST BIT out yet? check spi_is_busy), then pulse RCLK. */
    (void)data;
}
