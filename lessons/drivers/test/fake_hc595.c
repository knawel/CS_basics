#include "fake_hc595.h"
#include <string.h>

static void set_pin(void *ctx, hc595_pin_t pin, bool high)
{
    fake_hc595_t *f = ctx;
    bool rising = !f->pin[pin] && high;
    f->pin[pin] = high;
    if (!rising)
        return;
    if (pin == HC595_SRCLK) {                 /* shift: QH of chip k feeds QA of chip k+1 */
        f->srclk_edges++;
        for (int k = (int)f->n - 1; k > 0; k--)
            f->shift[k] = (uint8_t)((f->shift[k] << 1) | (f->shift[k - 1] >> 7));
        f->shift[0] = (uint8_t)((f->shift[0] << 1) | (f->pin[HC595_SER] ? 1 : 0));
    } else if (pin == HC595_RCLK) {           /* latch */
        f->rclk_edges++;
        if (memcmp(f->out, f->shift, f->n) != 0)
            f->out_changes++;
        memcpy(f->out, f->shift, f->n);
    }
}

void fake_hc595_attach(fake_hc595_t *f, hc595_t *h, unsigned n_chips)
{
    memset(f, 0, sizeof *f);
    f->n = n_chips;
    h->set_pin = set_pin;
    h->ctx = f;
    h->n_chips = n_chips;
}
