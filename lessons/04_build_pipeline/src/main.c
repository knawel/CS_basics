#include <stdio.h>
#include "mathx.h"

extern const uint8_t sine_table[8];
uint32_t next_boot(void);
void delay_volatile(uint32_t n);

int main(void)
{
    printf("mathx v%d\n", MATHX_VERSION);
    printf("clamp(300, 0, 255) = %d\n", clamp(300, 0, 255));
    printf("square(-7)         = %d\n", square(-7));
    printf("checksum(sine)     = 0x%08x\n", checksum(sine_table, sizeof sine_table));
    printf("next_boot()        = %u\n", next_boot());
    delay_volatile(1000);
    printf("mathx_calls        = %u\n", mathx_calls);
    return 0;
}
