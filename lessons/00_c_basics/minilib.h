/*
 * minilib.h: a few small, everyday helpers, written from scratch in C.
 *
 * A header is the "interface": declarations only, no function bodies.
 * minilib.c holds the bodies; test_minilib.c only sees this file.
 * The #ifndef/#define/#endif lines are an "include guard" (Question 6).
 */
#ifndef MINILIB_H
#define MINILIB_H

#include <stdbool.h>   /* bool, true, false */
#include <stddef.h>    /* size_t: the unsigned type for sizes and indexes */

/* Sum of xs[0..n-1]. An array doesn't know its length, so the caller passes n. */
int mini_sum(const int *xs, size_t n);

/* Index of the FIRST largest element. n must be > 0. */
size_t mini_argmax(const int *xs, size_t n);

/* Reverses xs in place. n may be 0. */
void mini_reverse(int *xs, size_t n);

/* Length of a '\0'-terminated string. Don't use strlen: write it. */
size_t mini_len(const char *s);

/* How many times c occurs in s. */
size_t mini_count(const char *s, char c);

/*
 * Floor division: q = a / b rounded DOWN (towards minus infinity), and
 * r = a - q*b, which has b's sign. (Same as Python's divmod; not the same as C's / and %.)
 * C can't return a tuple, so the results go out through pointers.
 * b must not be 0.
 */
void mini_divmod(int a, int b, int *q, int *r);

/*
 * Parses a non-negative decimal string like "42".
 * Returns true and stores the value in *out on success.
 * Returns false (and leaves *out alone) for "", "4x2", "-1", " 7".
 * C has no exceptions: the return value IS the error handling.
 */
bool mini_parse_uint(const char *s, unsigned int *out);

#endif /* MINILIB_H */
