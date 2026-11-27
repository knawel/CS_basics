/*
 * passing.c: never run, only compiled to assembly with `make asm`.
 * Compare what the CPU does for each function.
 */
#include "sensor.h"

float avg_by_value(SensorBank bank)
{
    float sum = 0;
    for (size_t i = 0; i < bank.count; i++)
        sum += bank.items[i].calibrated;
    return bank.count ? sum / (float)bank.count : 0.0f;
}

float avg_by_pointer(const SensorBank *bank)
{
    float sum = 0;
    for (size_t i = 0; i < bank->count; i++)
        sum += bank->items[i].calibrated;
    return bank->count ? sum / (float)bank->count : 0.0f;
}

float call_by_value(SensorBank *bank)   { return avg_by_value(*bank); }
float call_by_pointer(SensorBank *bank) { return avg_by_pointer(bank); }

/* Packed vs normal field access: compare the m0 and m33 output. */
typedef struct __attribute__((packed)) { uint8_t tag; uint32_t value; } Packed;
typedef struct { uint8_t tag; uint32_t value; } Normal;
uint32_t read_packed(const Packed *p) { return p->value; }
uint32_t read_normal(const Normal *p) { return p->value; }
