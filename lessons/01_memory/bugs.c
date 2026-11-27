/*
 * bugs.c: five classic memory bugs. Each one "works" sometimes.
 *
 *   make run  P=bugs ARGS=1     plain build: what happens?
 *   make asan P=bugs ARGS=1     sanitizer build: read the WHOLE report
 *
 * For each bug, write in NOTES.md: what the plain run did, the sanitizer's
 * name for the bug, and the line it points to.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void use_after_free(void)
{
    int *p = malloc(4 * sizeof *p);
    p[0] = 123;
    free(p);
    printf("p[0] after free = %d\n", p[0]);
}

static void heap_off_by_one(void)
{
    char *s = malloc(5);
    strcpy(s, "hello");             /* how many bytes does "hello" need? */
    printf("%s\n", s);
    free(s);
}

static void leak(void)
{
    for (int i = 0; i < 10; i++) {
        int *p = malloc(1024);
        p[0] = i;
    }
    puts("leaked 10 KB. On macOS: leaks --atExit -- ./build/bugs 3");
}

static void stack_overflow_write(void)
{
    int guard = 0x11111111;
    int arr[4];
    for (int i = 0; i <= 4; i++)    /* spot it */
        arr[i] = 0x22222222;
    printf("guard = 0x%x\n", guard);
}

static void signed_overflow(void)
{
    int x = 2147483647;
    x = x + 1;                      /* UB, not "wraps to negative" */
    printf("x = %d\n", x);
}

int main(int argc, char **argv)
{
    int which = argc > 1 ? atoi(argv[1]) : 0;
    switch (which) {
    case 1: use_after_free(); break;
    case 2: heap_off_by_one(); break;
    case 3: leak(); break;
    case 4: stack_overflow_write(); break;
    case 5: signed_overflow(); break;
    default: puts("usage: bugs <1..5>"); return 1;
    }
    return 0;
}
