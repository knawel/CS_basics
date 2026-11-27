/* This one links WITHOUT any error. Why is that dangerous?
 * Add it to the build, call bad_call() from main, and see what prints. */
#include <stdio.h>
float clamp(float v);                 /* a wrong prototype for the real clamp() */
void bad_call(void) { printf("clamp(1.5f) = %f\n", (double)clamp(1.5f)); }
