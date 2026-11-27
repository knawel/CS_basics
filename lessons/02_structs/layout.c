/*
 * layout.c: how does the compiler lay structs out in memory?
 *
 * Before you run it: write your PREDICTION for every sizeof/offsetof in the
 * comment next to each struct. Then run:  make run P=layout
 */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

typedef struct {        /* predicted sizeof: ?? */
    char name;          /* offset ?? */
    int raw;            /* offset ?? */
    float calibrated;   /* offset ?? */
} SensorReading;

typedef struct {        /* predicted sizeof: ?? */
    char a;             /* offset ?? */
    double d;           /* offset ?? */
    char b;             /* offset ?? */
} Bad;

typedef struct {        /* predicted sizeof: ?? */
    double d;
    char a;
    char b;
} Good;

typedef struct {        /* predicted sizeof: ?? */
    uint8_t  addr;
    uint16_t len;
    uint8_t  flags;
    uint32_t crc;
} Packet;

typedef struct __attribute__((packed)) {   /* predicted sizeof: ?? */
    uint8_t  addr;
    uint16_t len;
    uint8_t  flags;
    uint32_t crc;
} PackedPacket;

/*
 * TODO(1): write a macro so that
 *     SHOW(SensorReading, raw);
 * prints:
 *     SensorReading.raw              offset  4  size  4
 * Hints: offsetof(type, member); sizeof(((type *)0)->member);
 *        #type and #member turn the argument into a string literal, and
 *        adjacent string literals are joined: "a" "." "b" == "a.b"
 */
#define SHOW(type, member) /* TODO */

#define SHOW_SIZE(type) printf("sizeof(%-14s) = %2zu   alignof = %zu\n\n", #type, sizeof(type), _Alignof(type))

int main(void)
{
    SHOW(SensorReading, name);
    SHOW(SensorReading, raw);
    SHOW(SensorReading, calibrated);
    SHOW_SIZE(SensorReading);

    /* TODO(2): SHOW every member of Bad, Good, Packet and PackedPacket, then SHOW_SIZE each. */

    return 0;
}
