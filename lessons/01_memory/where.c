/*
 * where.c: where does each kind of variable live?
 *
 * Run:   make run P=where
 * Sort:  make run P=where | sort -k2      (sorts by the address column)
 */
#include <stdio.h>
#include <stdlib.h>

int global_init = 42;           /* initialised global      */
int global_zero;                /* uninitialised global    */
static int file_static = 7;     /* static, file scope      */
const int global_const = 99;    /* const global            */

void some_function(void) {}

static void deeper(int depth)
{
    int local = depth;
    printf("%-14s %p\n", "stack-frame", (void *)&local);
    if (depth < 4)
        deeper(depth + 1);
}

int main(void)
{
    int local = 1;
    static int local_static = 2;
    int *heap = malloc(sizeof *heap);
    int *heap2 = malloc(1000);
    const char *literal = "hello";

    /*
     * TODO(1): print the address of EVERY object above, one per line, in the
     * same format as deeper() uses: a label (max 14 chars), then %p.
     *   - global_init, global_zero, file_static, global_const
     *   - local, local_static, heap (the pointer's VALUE, i.e. the heap block),
     *     heap2, &heap (where the pointer itself lives), literal
     *   - some_function and main (functions have addresses too!)
     *
     * Note: ISO C doesn't allow casting a function pointer to (void *).
     * Compilers accept it anyway. Do it, then answer question Q3.
     */

    printf("data:global_init\t%p\n", (void *)&global_init);
    printf("bss:global_zero\t%p\n", (void *)&global_zero);
    printf("data:file_static\t%p\n", (void *)&file_static);
    printf("rodata:global_const\t%p\n", (void *)&global_const);
    printf("stack:local\t%p\n", (void *)&local);
    printf("data:local_static\t%p\n", (void *)&local_static);
    printf("heap:heap\t%p\n", (void *)heap);
    printf("heap:heap2\t%p\n", (void *)heap2);
    printf("stack:&heap\t%p\n", (void *)&heap);
    printf("rodata:literal\t%p\n", (void *)literal);
    printf("text:some_function\t%p\n", (void *)some_function);
    printf("text:main\t%p\n", (void *)main);



    deeper(0);

    free(heap);
    free(heap2);
    return 0;
}
