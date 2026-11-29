/*
 * pyish.h: a few Python built-ins, rewritten in C.
 *
 * A header is the "interface": declarations only, no function bodies.
 * pyish.c holds the bodies; test_pyish.c only sees this file.
 * The #ifndef/#define/#endif lines are an "include guard" (Question 7).
 */
#ifndef PYISH_H
#define PYISH_H

#include <stdbool.h>   /* bool, true, false */
#include <stddef.h>    /* size_t: the unsigned type for sizes and indexes */

/* sum(xs). Python gets the length from the list; C has to be told n. */
int py_sum(const int *xs, size_t n);

/* xs.index(max(xs)): index of the FIRST largest element. n must be > 0. */
size_t py_argmax(const int *xs, size_t n);

/* xs.reverse(): reverses in place. n may be 0. */
void py_reverse(int *xs, size_t n);

/* len(s) for a '\0'-terminated string. Don't use strlen: write it. */
size_t py_len(const char *s);

/* s.count(c) for a single character. */
size_t py_count(const char *s, char c);

/*
 * q, r = divmod(a, b), with Python's rules (floor division, r has b's sign).
 * C can't return a tuple, so the results go out through pointers.
 * b must not be 0.
 */
void py_divmod(int a, int b, int *q, int *r);

/*
 * int(s) for non-negative decimal strings like "42".
 * Returns true and stores the value in *out on success.
 * Returns false (and leaves *out alone) for "", "4x2", "-1", " 7".
 * C has no exceptions: the return value IS the error handling.
 */
bool py_parse_uint(const char *s, unsigned int *out);

#endif /* PYISH_H */
