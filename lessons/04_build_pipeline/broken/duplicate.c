/* Link this together with src/*.c. Which tool complains: the compiler or the linker? */
#include <stdint.h>
int32_t clamp(int32_t v, int32_t lo, int32_t hi) { (void)lo; (void)hi; return v; }
