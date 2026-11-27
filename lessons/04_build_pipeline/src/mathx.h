#ifndef MATHX_H
#define MATHX_H

#include <stdint.h>

#define MATHX_VERSION 3                     /* where does this end up after -E? */

extern uint32_t mathx_calls;                /* DECLARATION: "exists somewhere else" */

int32_t clamp(int32_t v, int32_t lo, int32_t hi);
uint32_t checksum(const uint8_t *data, uint32_t len);

static inline int32_t square(int32_t x) { return x * x; }   /* why static inline in a header? */

#endif
