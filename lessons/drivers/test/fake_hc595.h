/* A pin-level model of a chain of 74HC595s. (Given.) */
#ifndef FAKE_HC595_H
#define FAKE_HC595_H
#include "hc595.h"

#define FAKE_HC595_MAX 4

typedef struct {
    unsigned n;
    bool     pin[3];
    uint8_t  shift[FAKE_HC595_MAX];   /* internal shift registers */
    uint8_t  out[FAKE_HC595_MAX];     /* storage registers = what the LEDs show */
    unsigned srclk_edges, rclk_edges;
    unsigned out_changes;             /* how often the visible outputs changed */
} fake_hc595_t;

void fake_hc595_attach(fake_hc595_t *f, hc595_t *h, unsigned n_chips);

#endif
