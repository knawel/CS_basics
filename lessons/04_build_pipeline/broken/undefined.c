#include <stdint.h>
uint32_t crc32(const uint8_t *data, uint32_t len);   /* declared ... never defined */
uint32_t use_crc(void) { static const uint8_t d[] = {1, 2, 3}; return crc32(d, 3); }
