// 0x31A350 itoa16 (v, buf, base): itoa (0x317828) for 16-bit chars: digits from the 16-bit table at 0x687070, the same
// negative handling (only base 10 negates, '-' for any negative v), a 0 end, reversed by 0x31A2D8 (its result returned)
#include "decomp_d.h"

PS2X_DECOMP(0x31A350, itoa16, ps2x_decomp::Calls)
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
    uint32_t n = 0, p = buf;
    do
    {
        divuLo(ctx, v, base);
        if (base == 0)
            divZeroBreak(rdram, ctx, runtime);
        ++n;
        const uint32_t rem = static_cast<uint32_t>(ctx->hi);
        v = static_cast<uint32_t>(ctx->lo);
        g.st16(p, g.ld16((rem << 1) + 0x687070u));
        if (base == 0)
            divZeroBreak(rdram, ctx, runtime);
        p += 2;
    } while (v != 0);
    if (neg)
        g.st16((n++ << 1) + buf, '-');
    g.st16((n << 1) + buf, 0);
    jal(rdram, ctx, runtime, 0x31A2D8u, {buf});
    retVoid(ctx);
}
