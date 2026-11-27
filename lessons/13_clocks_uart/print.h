#ifndef PRINT_H
#define PRINT_H
#include <stdarg.h>
#include <stddef.h>

/* A callback that receives one output character. ctx is passed through untouched. */
typedef void (*putc_fn)(char c, void *ctx);

/*
 * A tiny printf engine. Supports:
 *   %c %s %d %u %x %X %p %%
 *   width and zero padding for numbers: %8u, %08x, %-6d (left-align)
 *   no floats, no long long (on purpose: say why in NOTES.md)
 * Returns the number of characters produced.
 */
int vformat(putc_fn out, void *ctx, const char *fmt, va_list ap);

/* Format into a buffer (always '\0'-terminated, cut off if too small). Like snprintf. */
int format(char *buf, size_t size, const char *fmt, ...);

/* Format straight to the UART. */
int uprintf(const char *fmt, ...);

#endif
