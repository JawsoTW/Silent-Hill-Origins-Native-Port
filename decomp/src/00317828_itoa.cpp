// 0x317828 itoa (v, buf, base): newlib-style itoa: for a negative v only base 10 negates it; digits (from the table at 0x687038)
// low first by unsigned division, a '-' after them for any negative v (any base, as the game does), a 0 end, then
// reversed in place by 0x3177B0, whose result it returns (base 0: the game's break 7 and the EE's division results)
#include "decomp_d.h"

PS2X_DECOMP(0x317828, itoa, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint32_t v = arg(ctx, 0);
    const uint32_t buf = arg(ctx, 1), base = arg(ctx, 2);
    const bool neg = (v >> 31) != 0;
    if (neg && base == 10)
        v = 0u - v;
    uint32_t n = 0;
    divuLo(ctx, v, base);
    for (;;)
    {
        if (base == 0)
            divZeroBreak(rdram, ctx, runtime);
        const uint32_t at = buf + n++;
        const uint32_t rem = static_cast<uint32_t>(ctx->hi);
        v = static_cast<uint32_t>(ctx->lo);
        g.st8(at, g.ld8(rem + 0x687038u));
        if (base == 0)
            divZeroBreak(rdram, ctx, runtime);
        if (v == 0)
            break;
        divuLo(ctx, v, base);
    }
    if (neg)
        g.st8(buf + n++, '-');
    g.st8(buf + n, 0);
    jal(rdram, ctx, runtime, 0x3177B0u, {buf});
    retVoid(ctx);
}
