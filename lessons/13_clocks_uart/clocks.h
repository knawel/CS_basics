#ifndef CLOCKS_H
#define CLOCKS_H
#include <stdint.h>

#define XOSC_HZ 12000000u

/* Start the 12 MHz crystal oscillator and run clk_ref, clk_sys and clk_peri from it.
 * Afterwards: clk_sys = clk_peri = 12 MHz, exactly (well, ±30 ppm). */
void clocks_init(void);

/* The current clk_sys frequency in Hz (as configured by this module). */
uint32_t clocks_sys_hz(void);

#endif
