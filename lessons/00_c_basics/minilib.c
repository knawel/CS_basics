/*
 * minilib.c: implement the functions declared in minilib.h.
 *
 *   make test
 *
 * Rules: no <string.h>, no <stdlib.h>. Loops, indexes and pointers only.
 * The (void)x; lines silence "unused parameter" warnings. Delete them as you go.
 */
#include "minilib.h"

int mini_sum(const int *xs, size_t n)
{
    /* TODO(4a) */
    (void)xs; (void)n;
    return 0;
}

size_t mini_argmax(const int *xs, size_t n)
{
    /* TODO(4b) */
    (void)xs; (void)n;
    return 0;
}

void mini_reverse(int *xs, size_t n)
{
    /* TODO(4c): two indexes walking towards each other.
     * Careful: size_t can't go below 0. What is n - 1 when n == 0? */
    (void)xs; (void)n;
}

size_t mini_len(const char *s)
{
    /* TODO(4d) */
    (void)s;
    return 0;
}

size_t mini_count(const char *s, char c)
{
    /* TODO(4e) */
    (void)s; (void)c;
    return 0;
}

void mini_divmod(int a, int b, int *q, int *r)
{
    /* TODO(4f): start from C's a / b and a % b (you saw them in types.c),
     * then correct them when they differ from floor division. When do they differ? */
    (void)a; (void)b; (void)q; (void)r;
}

bool mini_parse_uint(const char *s, unsigned int *out)
{
    /* TODO(4g): you saw the trick in types.c ('7' - '0').
     * Build the value in a local variable; only write *out when you know s is valid. */
    (void)s; (void)out;
    return false;
}
