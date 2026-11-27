#ifndef HC595_SPI_H
#define HC595_SPI_H
#include <stdint.h>

/* The same job as hc595_write(), but the SPI peripheral shifts the bits out in hardware.
 * Pins: SPI0 SCK = GP18 → SRCLK, SPI0 TX = GP19 → SER, a plain GPIO = GP17 → RCLK. */
void hc595_spi_init(unsigned n_chips, uint32_t baud);
void hc595_spi_write(const uint8_t *data);

#endif
