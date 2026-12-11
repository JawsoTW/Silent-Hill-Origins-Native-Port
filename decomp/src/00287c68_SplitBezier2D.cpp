// 0x287C68 SplitBezier2D(curve, left, right): splits a cubic 2D Bezier (4 points of 8 bytes) at t = 1/2 by de
// Casteljau into left and right (4 points each), in the original's order of loads and stores (they may overlap).
// v0 = the last 8 bytes copied; f0 = the last midpoint x.
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x287C68, SplitBezier2D, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t c = arg(ctx, 0), l = arg(ctx, 1), r = arg(ctx, 2);
    const float h = 0.5f;
    auto mid = [&](uint32_t a, uint32_t b, uint32_t out) // out = (a + b) / 2, reads both before writing
    {
        const float x = mul_s(add_s(g.ldf(a), g.ldf(b)), h), y = mul_s(add_s(g.ldf(a + 4), g.ldf(b + 4)), h);
        g.stf(out, x);
        g.stf(out + 4, y);
        return x;
    };
    const float p1x = g.ldf(c + 8), p1y = g.ldf(c + 0xC);
    const float mx = mul_s(add_s(p1x, g.ldf(c + 0x10)), h), my = mul_s(add_s(p1y, g.ldf(c + 0x14)), h); // p12
    const float p01x = mul_s(add_s(g.ldf(c), p1x), h), p01y = mul_s(add_s(g.ldf(c + 4), p1y), h);
    g.stf(l + 8, p01x);
    g.stf(l + 0xC, p01y);
    mid(c + 0x18, c + 0x10, r + 0x10);
    const float lx = mul_s(add_s(g.ldf(l + 8), mx), h), ly = mul_s(add_s(g.ldf(l + 0xC), my), h);
    g.stf(l + 0x10, lx);
    g.stf(l + 0x14, ly);
    const float rx = mul_s(add_s(g.ldf(r + 0x10), mx), h), ry = mul_s(add_s(g.ldf(r + 0x14), my), h);
    g.stf(r + 8, rx);
    g.stf(r + 0xC, ry);
    const float x = mul_s(add_s(g.ldf(l + 0x10), rx), h), y = mul_s(add_s(g.ldf(l + 0x14), ry), h);
    g.stf(l + 0x18, x);
    g.stf(l + 0x1C, y);
    g.stu64(l, g.ldu64(c));
    g.stu64(r, g.ldu64(l + 0x18));
    const uint64_t last = g.ldu64(c + 0x18);
    g.stu64(r + 0x18, last);
    ctx->f[0] = x;
    setReg64(ctx, 2, last);
    ctx->pc = reg(ctx, 31);
}
