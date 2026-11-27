/*
 * ringbuf.h: single-producer / single-consumer byte ring buffer.
 *
 * Used in lesson 14: the UART receive interrupt is the PRODUCER (rb_put) and
 * the main loop is the CONSUMER (rb_get). No locks, no malloc.
 *
 * Design (you implement it):
 *   - capacity must be a power of two, so `index & mask` replaces `index % size`
 *   - head and tail are FREE-RUNNING uint32_t counters: they only ever increase
 *     (and wrap at 2^32). count = head - tail works even after the wrap. Why?
 *   - this lets the buffer hold all `size` bytes, not size-1 like the classic version
 *   - only the producer writes head; only the consumer writes tail
 */
#ifndef RINGBUF_H
#define RINGBUF_H

#include <stdbool.h>
#include <stdint.h>

typedef struct {
    uint8_t          *buf;
    uint32_t          mask;     /* size - 1 */
    volatile uint32_t head;     /* next write position (producer owns it) */
    volatile uint32_t tail;     /* next read position  (consumer owns it) */
} ringbuf_t;

/* storage must stay alive as long as rb does. Returns false if size is 0 or not a power of two. */
bool     rb_init(ringbuf_t *rb, uint8_t *storage, uint32_t size);

uint32_t rb_capacity(const ringbuf_t *rb);
uint32_t rb_count(const ringbuf_t *rb);     /* bytes waiting to be read */
uint32_t rb_free(const ringbuf_t *rb);
bool     rb_is_empty(const ringbuf_t *rb);
bool     rb_is_full(const ringbuf_t *rb);

bool     rb_put(ringbuf_t *rb, uint8_t byte);      /* false if full (byte dropped) */
bool     rb_get(ringbuf_t *rb, uint8_t *out);      /* false if empty */
bool     rb_peek(const ringbuf_t *rb, uint8_t *out);

/* Bulk versions: transfer as much as fits, return the number of bytes moved. */
uint32_t rb_write(ringbuf_t *rb, const uint8_t *src, uint32_t n);
uint32_t rb_read(ringbuf_t *rb, uint8_t *dst, uint32_t n);

#endif
