/*
 * hc595.h: a chain of 74HC595 shift registers, bit-banged through 3 pins. (API given.)
 *
 *   MCU ── SER → [chip 0] QH' → SER [chip 1] QH' → ...      SRCLK and RCLK go to all chips
 *
 * Convention: data[i] appears on the outputs of chip i (chip 0 = nearest the MCU),
 * and bit 0 of each byte is QA, bit 7 is QH.
 */
#ifndef HC595_H
#define HC595_H

#include <stdbool.h>
#include <stdint.h>

typedef enum { HC595_SER, HC595_SRCLK, HC595_RCLK } hc595_pin_t;

typedef struct {
    void   (*set_pin)(void *ctx, hc595_pin_t pin, bool high);   /* platform glue */
    void    *ctx;
    unsigned n_chips;
} hc595_t;

/* Shift out n_chips bytes, then pulse RCLK once so ALL outputs change at the same moment. */
void hc595_write(hc595_t *h, const uint8_t *data);

#endif
