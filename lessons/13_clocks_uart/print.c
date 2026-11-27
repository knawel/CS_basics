/*
 * print.c: your own printf. Pure C, no hardware: it's tested on the host with `make test`.
 * <stdarg.h> is a FREESTANDING header (it's part of the compiler, not libc), so it's allowed here.
 */
#include "print.h"

int vformat(putc_fn out, void *ctx, const char *fmt, va_list ap)
{
    /* TODO(10): walk fmt. Plain characters → out(). On '%': parse flags ('-', '0'),
     * width (digits), then the conversion character.
     * Suggested helpers (write them as static functions above this one):
     *   emit_str(out, ctx, s, width, left)        → handles padding
     *   utoa(value, base, upper, buf) → digits in REVERSE order, then emit them in the right order
     * %d with INT_MIN is the classic trap: -(-2147483648) overflows. */
    (void)out; (void)ctx; (void)fmt; (void)ap;
    return 0;
}

/* ---- format(): vformat into a buffer ---- */
typedef struct {
    char  *buf;
    size_t size;
    size_t pos;
} buf_ctx_t;

static void buf_putc(char c, void *vctx)
{
    buf_ctx_t *ctx = vctx;
    if (ctx->pos + 1 < ctx->size)
        ctx->buf[ctx->pos] = c;
    ctx->pos++;
}

int format(char *buf, size_t size, const char *fmt, ...)
{
    buf_ctx_t ctx = {buf, size, 0};
    va_list ap;
    va_start(ap, fmt);
    int n = vformat(buf_putc, &ctx, fmt, ap);
    va_end(ap);
    if (size)
        buf[ctx.pos < size ? ctx.pos : size - 1] = '\0';
    return n;
}

/* ---- uprintf(): vformat to the UART ---- */
#ifndef HOST_TEST
#include "uart.h"
static void uart_out(char c, void *ctx)
{
    (void)ctx;
    if (c == '\n')
        uart_putc('\r');
    uart_putc(c);
}

int uprintf(const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    int n = vformat(uart_out, NULL, fmt, ap);
    va_end(ap);
    return n;
}
#endif
