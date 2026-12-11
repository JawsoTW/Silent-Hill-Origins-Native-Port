// 0x2B4428 MergeSpheres (out, a, b): the smallest sphere holding spheres a and b (center +0, radius +0xC; center distance from
// 0x24EAA0): b when it already holds a, a when it holds b, else the sphere spanning both
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2B4428, MergeSpheres, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint32_t out = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2);
    const uint32_t d = frame.at(0);
    const float ax = g.ldf(a), bx = g.ldf(b), ay = g.ldf(a + 4);
    const float dx = sub_s(ax, bx);
    const float by = g.ldf(b + 4), az = g.ldf(a + 8), bz = g.ldf(b + 8);
    const float dy = sub_s(ay, by);
    g.stf(d, dx);
    const float dz = sub_s(az, bz);
    g.stf(d + 4, dy);
    g.stf(d + 8, dz);
    setReg(ctx, 4, d);
    jal(rdram, ctx, runtime, 0x24EAA0u);
    const float len = ctx->f[0];
    const float ar = g.ldf(a + 0xC), br = g.ldf(b + 0xC);
    uint32_t copy = 0;
    bool holds = true; // one sphere already holds the other: copy it
    ctx->f[0] = add_s(ar, len);
    if (le_s(ctx->f[0], br))
        copy = b;
    else
    {
        ctx->f[0] = add_s(br, len);
        if (le_s(ctx->f[0], ar))
            copy = a;
        else
            holds = false;
    }
    if (holds)
    {
        const uint64_t lo = g.ldu64(copy), hi = g.ldu64(copy + 8);
        g.stu64(out, lo);
        g.stu64(out + 8, hi);
        setReg64(ctx, 2, lo);
        retVoid(ctx);
        return;
    }
    const float k = div_s(add_s(sub_s(ar, br), len), add_s(len, len));
    const float ex = mul_s(g.ldf(d), k);
    const float cx = g.ldf(b);
    const float ey = mul_s(g.ldf(d + 4), k), ez = mul_s(g.ldf(d + 8), k);
    g.stf(out, add_s(cx, ex));
    g.stf(out + 4, add_s(g.ldf(b + 4), ey));
    g.stf(out + 8, add_s(g.ldf(b + 8), ez));
    const float r1 = g.ldf(a + 0xC), r2 = g.ldf(b + 0xC);
    ctx->f[0] = mul_s(add_s(add_s(r1, r2), len), fbits(0x3F000000u));
    g.stf(out + 0xC, ctx->f[0]);
    retVoid(ctx);
}
