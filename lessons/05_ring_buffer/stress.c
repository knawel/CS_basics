/*
 * stress.c: one producer thread, one consumer thread, 50 million bytes.
 * The consumer checks that bytes arrive in order with none lost or repeated.
 *
 *   make && ./build/stress          (run it several times)
 *   make tsan && ./build/tsan/stress
 *
 * Two threads on two CPU cores is much harsher than "interrupt + main loop"
 * on one core. The RP2350 has two cores, though...
 */
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include "ringbuf.h"

#define N 50000000u

static ringbuf_t rb;
static uint8_t storage[256];

static void *producer(void *arg)
{
    (void)arg;
    for (uint32_t i = 0; i < N;) {
        if (rb_put(&rb, (uint8_t)i))
            i++;
    }
    return NULL;
}

static void *consumer(void *arg)
{
    (void)arg;
    uint32_t errors = 0;
    uint8_t b;
    for (uint32_t i = 0; i < N;) {
        if (rb_get(&rb, &b)) {
            if (b != (uint8_t)i && errors++ < 5)
                fprintf(stderr, "  byte %u: expected %u got %u\n", i, (uint8_t)i, b);
            i++;
        }
    }
    printf("%s: %u errors in %u bytes\n", errors ? "FAIL" : "OK", errors, N);
    return (void *)(uintptr_t)errors;
}

int main(void)
{
    if (!rb_init(&rb, storage, sizeof storage)) {
        puts("rb_init failed: implement ringbuf.c first");
        return 1;
    }
    pthread_t p, c;
    void *errors;
    pthread_create(&p, NULL, producer, NULL);
    pthread_create(&c, NULL, consumer, NULL);
    pthread_join(p, NULL);
    pthread_join(c, &errors);
    return errors != NULL;
}
