/*
 * fixed.c: three correct ways to "return a string" from a function.
 * Each has a different cost. Embedded code mostly uses (A).
 *
 * make test
 */
#include <stdio.h>
#include <stdlib.h>
#include "test.h"

/*
 * (A) Caller provides the memory.
 * Writes "hello, <name>" into out (at most out_size bytes, including the '\0').
 * Returns the number of characters written, excluding the '\0'.
 * If out is too small the text is cut off, but it's still '\0'-terminated.
 */
size_t greeting_into(char *out, size_t out_size, const char *name)
{
    /* TODO(3a): implement. Hint: snprintf returns what it WOULD have written. */
    (void)out; (void)out_size; (void)name;
    return 0;
}

/*
 * (B) Static buffer: the memory lives for the whole program.
 * Returns a pointer to an internal buffer.
 */
const char *greeting_static(const char *name)
{
    /* TODO(3b): implement with a `static char buf[32]`. */
    (void)name;
    return "";
}

/*
 * (C) Heap: the caller must free() the result. Returns NULL on failure.
 */
char *greeting_heap(const char *name)
{
    /* TODO(3c): implement. Allocate exactly the right size. */
    (void)name;
    return NULL;
}

/* ---------------------------------------------------------------- tests -- */

static void test_into(void)
{
    char buf[32] = "";
    CHECK_EQ(greeting_into(buf, sizeof buf, "pico"), 11);
    CHECK_STR(buf, "hello, pico");

    char tiny[6] = "";
    greeting_into(tiny, sizeof tiny, "pico");
    CHECK_STR(tiny, "hello");              /* cut off but still terminated */
}

static void test_static(void)
{
    const char *a = greeting_static("A");
    CHECK_STR(a, "hello, A");
    const char *b = greeting_static("B");
    CHECK_STR(b, "hello, B");
    /* Q6: what does `a` point to now? Uncomment and predict: */
    /* CHECK_STR(a, "hello, A"); */
}

static void test_heap(void)
{
    char *g = greeting_heap("heap");
    CHECK(g != NULL);
    if (g) {
        CHECK_STR(g, "hello, heap");
        free(g);
    }
}

int main(void)
{
    RUN(test_into);
    RUN(test_static);
    RUN(test_heap);
    return TEST_REPORT();
}
