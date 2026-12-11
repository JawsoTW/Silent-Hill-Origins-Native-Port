// 0x313E68 snprintf (str, size, fmt, ...) (newlib snprintf.c, the game's version): a string FILE on the stack (_p = _bf._base = str,
// _w = _bf._size = size, _flags 0x208, _data = _impure_ptr at 0x686CCC) printed into by 0x317F90 with the register
// arguments saved as the va_list; ends the text with 0 only when the result is below size; returns the result, or -1
// when it is above size
#include "decomp_d.h"

PS2X_DECOMP(0x313E68, snprintf, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xF0);
    const uint32_t sp = reg(ctx, 29), str = arg(ctx, 0), fmt = arg(ctx, 2);
    const uint64_t size = reg64(ctx, 5);
    const uint32_t impure = g.ld32(0x686CCCu);
    for (int i = 0; i < 5; i++) // a3, t0-t3: the va_list
        g.st64(sp + 0xC8 + i * 8, reg64(ctx, 7 + i));
    g.stf(sp + 0xB8, ctx->f[12]);
    g.stf(sp + 0xBC, ctx->f[14]);
    g.stf(sp + 0xC0, ctx->f[16]);
    g.stf(sp + 0xC4, ctx->f[18]);
    g.st16(sp + 0xC, 0x208);
    g.st32(sp + 0x10, str);
    g.st32(sp + 0x54, impure);
    g.st32(sp, str);
    g.st32(sp + 8, static_cast<uint32_t>(size));
    g.st32(sp + 0x14, static_cast<uint32_t>(size));
    setReg(ctx, 12, impure); // t4, as the game leaves it
    jal(rdram, ctx, runtime, 0x317F90u, {sp, fmt, sp + 0xC8});
    uint64_t n = reg64(ctx, 2);
    if (n < size)
        g.st8(g.ld32(sp), 0);
    else if (size < n)
        n = ~0ull;
    setReg64(ctx, 2, n);
    retVoid(ctx);
}
