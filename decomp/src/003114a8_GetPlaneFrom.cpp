// 0x3114A8 GetPlaneFrom (unused, src, out): out.xyz = src's vector at +0x20 (or {0, 0, 1} when src is 0), out->+0x10 = src->+0x38 (or 0),
// out->+0xC = the float at 0x6B3DF8; returns 1, f0 = that float
#include "decomp_d.h"

PS2X_DECOMP(0x3114A8, GetPlaneFrom, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t src = arg(ctx, 1), out = arg(ctx, 2);
    const bool none = reg64(ctx, 5) == 0;
    if (none)
    {
        g.st32(out + 0, 0);
        g.stf(out + 8, 1.0f);
        g.st32(out + 4, 0);
        g.st32(out + 0x10, 0);
    }
    else
    {
        const uint64_t xy = g.ldu64(src + 0x20);
        const uint32_t z = g.ld32(src + 0x28);
        g.stu64(out, xy);
        g.st32(out + 8, z);
        g.stf(out + 0x10, g.ldf(src + 0x38));
    }
    ctx->f[0] = g.ldf(0x6B3DF8u);
    g.stf(out + 0xC, ctx->f[0]);
    ret(ctx, 1);
}
