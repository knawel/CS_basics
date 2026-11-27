#include "ringbuf.h"

/* TODO: implement every function. Start with init/count/put/get, run the
 * tests, then do the rest. Keep each function small; most are 1-5 lines. */

bool rb_init(ringbuf_t *rb, uint8_t *storage, uint32_t size)
{
    (void)rb; (void)storage; (void)size;
    return false;
}

uint32_t rb_capacity(const ringbuf_t *rb) { (void)rb; return 0; }
uint32_t rb_count(const ringbuf_t *rb)    { (void)rb; return 0; }
uint32_t rb_free(const ringbuf_t *rb)     { (void)rb; return 0; }
bool     rb_is_empty(const ringbuf_t *rb) { (void)rb; return true; }
bool     rb_is_full(const ringbuf_t *rb)  { (void)rb; return false; }

bool rb_put(ringbuf_t *rb, uint8_t byte)
{
    /* Order matters: write the byte into the buffer FIRST, then publish it by
     * advancing head. What could the consumer see if you did it the other way round? */
    (void)rb; (void)byte;
    return false;
}

bool rb_get(ringbuf_t *rb, uint8_t *out)  { (void)rb; (void)out; return false; }
bool rb_peek(const ringbuf_t *rb, uint8_t *out) { (void)rb; (void)out; return false; }

uint32_t rb_write(ringbuf_t *rb, const uint8_t *src, uint32_t n) { (void)rb; (void)src; (void)n; return 0; }
uint32_t rb_read(ringbuf_t *rb, uint8_t *dst, uint32_t n)        { (void)rb; (void)dst; (void)n; return 0; }
