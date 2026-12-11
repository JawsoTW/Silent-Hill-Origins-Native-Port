// 0x2F0560 CopyRows2x2Of4x4 (out, m): out = {m[0][0], m[0][1], m[1][0], m[1][1], m[3][0], m[3][1]} (floats, 16-byte rows), each read
// just before its store; returns out, f0 = the last value
#include "decomp_d.h"

PS2X_DECOMP(0x2F0560, CopyRows2x2Of4x4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), m = arg(ctx, 1);
    static const uint32_t kFrom[6] = {0x0, 0x4, 0x10, 0x14, 0x30, 0x34};
    for (uint32_t i = 0; i < 6; ++i)
    {
        ctx->f[0] = g.ldf(m + kFrom[i]);
        g.stf(out + i * 4, ctx->f[0]);
    }
    ret(ctx, out);
}
