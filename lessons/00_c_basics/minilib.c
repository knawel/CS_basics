/*
 * minilib.c: implement the functions declared in minilib.h.
 *
 *   make test
 *
 * Rules: no <string.h>, no <stdlib.h>. Loops, indexes and pointers only.
 * The (void)x; lines silence "unused parameter" warnings. Delete them as you go.
 */
#include "minilib.h"
#include <stdio.h>

int mini_sum(const int *xs, size_t n)
{
    /* TODO(4a) */
    int sum = 0;
    for (size_t i=0; i<n; i++ ){
        sum+=xs[i];
    }
    return sum;
}

size_t mini_argmax(const int *xs, size_t n)
{
    /* TODO(4b) */
    size_t max_indx = 0;
        for (size_t i=0; i<n; i++ ){
        if (xs[i]>xs[max_indx]){
            max_indx = i;
        }
    }
    return max_indx;
}

void mini_reverse(int *xs, size_t n)
{
    /* TODO(4c): two indexes walking towards each other.
     * Careful: size_t can't go below 0. What is n - 1 when n == 0? */
     if (n>0){
        for (size_t i=0; i<n/2; i++ ){
            int x = xs[n-i-1];
            xs[n-i-1] = xs[i];
            xs[i] =x;
        }
     }
}

size_t mini_len(const char *s)
{
    /* TODO(4d) */
    size_t i = 0;
    while (s[i++]){}
        return i-1;
}


size_t mini_count(const char *s, char c)
{
    /* TODO(4e) */
    size_t n = 0;
    size_t i = 0;
    while (s[i]){
        if (s[i]==c){
            n++;
        }
        i++;
    }

    return n;
}

void mini_divmod(int a, int b, int *q, int *r)
{
    /* TODO(4f): start from C's a / b and a % b (you saw them in types.c),
     * then correct them when they differ from floor division. When do they differ? */
    *q = a / b;
    if (((a<0)&&(b>0) || (a>0)&&(b<0)) && (a % b != 0)) {
        (*q)--;
    }
    *r = a - (*q)*b;
}

bool mini_parse_uint(const char *s, unsigned int *out)
{
    /* TODO(4g): you saw the trick in types.c ('7' - '0').
     * Build the value in a local variable; only write *out when you know s is valid. */

    size_t i = 0;
    unsigned int value = 0;

    while (s[i]){
        if (s[i] - '0' <0 || s[i] - '0' > 9){
            return false;
        }
        value = value*10 + (s[i] - '0');
        i++;
    }
    if (i==0) {
        return false;
    }

    *out = value;
    return true;
}
