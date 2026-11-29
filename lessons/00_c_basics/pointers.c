/*
 * pointers.c: names, values, and addresses.
 *
 * Python: `a = b` makes two names for ONE object. Calling f(x) hands f a
 * reference to the same object.
 * C: every variable is its own box of bytes at its own address. `a = b` copies
 * the bytes. Calling f(x) copies x into f's own box. If you want f to change
 * YOUR box, you have to give it the box's address: a pointer.
 *
 *   make run P=pointers
 */
#include <stdio.h>
#include <stddef.h>

/* Gets a COPY of the caller's ints. */
static void broken_swap(int a, int b)
{
    int tmp = a;
    a = b;
    b = tmp;
    printf("  inside broken_swap: a=%d b=%d (a lives at %p)\n", a, b, (void *)&a);
}

/* Gets the ADDRESSES of the caller's ints. */
static void swap(int *a, int *b)
{
    /* TODO(3): swap the two ints that a and b point to. Three lines. */
    (void)a; (void)b;
}

/* Looks like it takes an array. It doesn't. See Question 6. */
static void how_big(int xs[])
{
    printf("  inside how_big: sizeof xs = %zu\n", sizeof xs);
}

int main(void)
{
    printf("== a variable has a value AND an address\n");
    int x = 102;
    int *p = &x;                 /* p holds the address of x */
    printf("  x = %d, &x = %p\n", x, (void *)&x);
    printf("  p = %p, *p = %d\n", (void *)p, *p);
    *p = 2001;                   /* write through the pointer */
    printf("  after *p = 2001: x = %d\n", x);

    printf("== passing by value vs passing an address\n");
    int a = 1, b = 2;
    printf("  before: a=%d b=%d (a lives at %p)\n", a, b, (void *)&a);
    broken_swap(a, b);
    printf("  after broken_swap: a=%d b=%d\n", a, b);
    swap(&a, &b);
    printf("  after swap:        a=%d b=%d\n", a, b);

    printf("== arrays: contiguous boxes, no length, no bounds check\n");
    int xs[4] = {10, 20, 30, 40};
    printf("  sizeof xs = %zu, number of elements = %zu\n",
           sizeof xs, sizeof xs / sizeof xs[0]);
    for (size_t i = 0; i < 4; i++) {
        printf("  xs[%zu] = %d at %p\n", i, xs[i], (void *)&xs[i]);
    }
    printf("  *(xs + 2) = %d   (same thing as xs[2])\n", *(xs + 2));
    how_big(xs);

    printf("== a string is a char array that ends with '\\0'\n");
    char word[] = "pico";
    printf("  sizeof word = %zu\n", sizeof word);
    for (size_t i = 0; i < sizeof word; i++) {
        printf("  word[%zu] = '%c' = %d\n", i, word[i], word[i]);
    }
    word[0] = 'P';               /* C strings are mutable (when they live in an array) */
    printf("  word = %s\n", word);

    return 0;
}
