// 0x25FE48 CopyCountAndArea(src, dst): dst+0x20 = the count at +0x18 of src's +0x18; when that is 2 or more, also
// dst+0x1C = src's floats +0x58 * +0x5C.
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x25FE48, CopyCountAndArea, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t src = arg(ctx, 0), dst = arg(ctx, 1);
    const uint32_t inner = g.ld32(src + 0x18u);
    const int32_t count = static_cast<int32_t>(g.ld32(inner + 0x18u));
    setReg64(ctx, 6, reg64(ctx, 4));
    setReg(ctx, 2, inner);
    setReg(ctx, 3, static_cast<uint32_t>(count));
    setReg(ctx, 4, count < 2 ? 1u : 0u);
    g.st32(dst + 0x20u, static_cast<uint32_t>(count));
    if (count < 2)
    {
        ctx->pc = reg(ctx, 31);
        return;
    }
    setReg(ctx, 2, src + 0x4Cu);
    ctx->f[1] = g.ldf(src + 0x5Cu);
    ctx->f[0] = mul_s(g.ldf(src + 0x58u), ctx->f[1]);
    g.stf(dst + 0x1Cu, ctx->f[0]);
    ctx->pc = reg(ctx, 31);
}
