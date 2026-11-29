/*
 * hello.c: your first C program, and your first lesson in listening to the compiler.
 *
 * This file compiles. It also has TWO bugs. Task 1 in the README walks you
 * through finding them. Don't fix them before you've seen the warnings.
 *
 *   cc hello.c -o hello && ./hello                  # no warnings flags
 *   cc -Wall -Wextra hello.c -o hello && ./hello    # now listen
 */
#include <stdio.h>   /* printf. Like `import`, but it pastes the file in (lesson 04). */
#include <string.h>  /* strlen */

/* Every C program starts here. The int you return is the process exit code (echo $?). */
int main(void)
{
    const char *board = "pico2";
    int temperature = -5;           /* degrees C */
    unsigned int threshold = 10;    /* "below this, it's cold" */

    printf("Hello from %s!\n", board);
    printf("'%s' has %d letters\n", board, strlen(board));

    if (temperature < threshold) {
        printf("%d C is cold\n", temperature);
    } else {
        printf("%d C is warm\n", temperature);
    }

    return 0;
}
