/*
 * clocks.c: switch the chip from its inaccurate internal ring oscillator (ROSC)
 * to the 12 MHz crystal (XOSC) on the Pico 2 board.
 *
 * Datasheet: "Clocks" chapter (read the overview diagram first!) and "Crystal Oscillator (XOSC)".
 *
 *   XOSC (12 MHz) ──► clk_ref ──► clk_sys ──► CPU, bus, SysTick
 *                                     └─────► clk_peri ──► UART, SPI
 */
#include "clocks.h"
#include "rp2350.h"

/* TODO(1): add the XOSC and CLOCKS base addresses and register offsets to
 * ../common/rp2350/rp2350.h (XOSC_BASE, XOSC_CTRL, XOSC_STATUS, XOSC_STARTUP,
 * CLOCKS_BASE, CLK_REF_CTRL, CLK_REF_SELECTED, CLK_SYS_CTRL, CLK_SYS_SELECTED,
 * CLK_PERI_CTRL). */

static uint32_t sys_hz;

static void xosc_start(void)
{
    /* TODO(2):
     *  a) CTRL.FREQ_RANGE = the 1-15 MHz value
     *  b) STARTUP.DELAY = how many 256-cycle periods to wait (~1 ms at 12 MHz)
     *  c) CTRL.ENABLE = the magic "enable" value (why a magic value and not a single bit?)
     *  d) wait until STATUS.STABLE */
}

void clocks_init(void)
{
    xosc_start();

    /* TODO(3): clk_ref source = XOSC. Wait until CLK_REF_SELECTED confirms it.
     *          (SELECTED is one-hot: bit n set means source n is selected.) */

    /* TODO(4): clk_sys source = clk_ref (the glitchless mux). Wait for CLK_SYS_SELECTED. */

    /* TODO(5): clk_peri: AUXSRC = clk_sys, and ENABLE. (It's OFF after reset; the UART won't work without it.) */

    sys_hz = XOSC_HZ;
}

uint32_t clocks_sys_hz(void) { return sys_hz; }
