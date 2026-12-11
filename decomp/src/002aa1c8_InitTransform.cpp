// 0x2AA1C8 InitTransform (xf, owner): a 3x4 matrix at +0 set to identity (1.0 at +0 +0x14 +0x28), everything else 0 (the float
// at gp-0x7F44), +0x50 / +0x54 = that float, counters +0x58 / +0x5A = 0, flags +0xC |= 0x20003, owner at +0x5C. The
// zeros come from re-reading +0x4C right after clearing it, as the game does (f0 = that float, v0 = 0x20003)
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)

PS2X_DECOMP(0x2AA1C8, InitTransform, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t xf = arg(ctx, 0);
    const float base = g.ldf(reg(ctx, 28) - 0x7F44u), one = fbits(0x3F800000u);
    g.st32(xf + 0x4C, 0);
    g.stf(xf + 0x50, base);
    g.stf(xf + 0x54, base);
    g.st16(xf + 0x5A, 0);
    g.st16(xf + 0x58, 0);
    const uint32_t flags = g.ld32(xf + 0xC) | 0x20003u;
    const float zero = g.ldf(xf + 0x4C);
    g.stf(xf + 0x00, one);
    g.stf(xf + 0x30, zero);
    g.st32(xf + 0x0C, flags);
    g.stf(xf + 0x28, one);
    g.stf(xf + 0x14, one);
    for (uint32_t off : {0x10u, 0x08u, 0x04u, 0x24u, 0x20u, 0x18u, 0x38u, 0x34u})
        g.stf(xf + off, zero);
    ctx->f[0] = zero;
    g.st32(xf + 0x5C, arg(ctx, 1));
    ret(ctx, 0x20003u); // v0 is left holding the flag bits
}
