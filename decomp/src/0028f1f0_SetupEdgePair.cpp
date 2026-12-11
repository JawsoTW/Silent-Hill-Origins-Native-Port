// 0x28F1F0 SetupEdgePair(obj, p, q, r, s): copies s (two floats, unaligned 8-byte copy) to +0x10 and r - s to +0x28,
// p to +0x40 and q - p to +0x58; bit 1 of the word at +0x64 is set when any of the four differences is not 0, else
// cleared. Returns obj; f0 = the +0x28 float (the +0x2C one when +0x28 is 0).
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x28F1F0, SetupEdgePair, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1), q = arg(ctx, 2), r = arg(ctx, 3), s = arg(ctx, 4);
    g.stu64(obj + 0x10, g.ldu64(s));
    g.stf(obj + 0x28, sub_s(g.ldf(r), g.ldf(s)));
    g.stf(obj + 0x2C, sub_s(g.ldf(r + 4), g.ldf(s + 4)));
    g.stu64(obj + 0x40, g.ldu64(p));
    const float dx = sub_s(g.ldf(q), g.ldf(p));
    g.stf(obj + 0x58, dx);
    const float dy = sub_s(g.ldf(q + 4), g.ldf(p + 4));
    g.stf(obj + 0x5C, dy);
    float f0 = g.ldf(obj + 0x28);
    bool allZero = eq_s(f0, 0.0f);
    if (allZero)
    {
        f0 = g.ldf(obj + 0x2C);
        allZero = eq_s(f0, 0.0f) && eq_s(dx, 0.0f) && eq_s(dy, 0.0f);
    }
    const uint32_t flags = g.ld32(obj + 0x64);
    g.st32(obj + 0x64, allZero ? flags & ~2u : flags | 2u);
    ctx->f[0] = f0;
    ret(ctx, obj);
}
