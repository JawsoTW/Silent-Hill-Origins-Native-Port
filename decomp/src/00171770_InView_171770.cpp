// 0x171770 InView_171770(obj, a1): copies the 0x60-byte matrix template 0x6955F0 to the stack, lets ModuleHookC
// (0x24EBE8)(&box, a1, 2, obj+0x90) turn it into six planes {n.x, n.y, n.z, d} and the box obj+0x90 into two corner
// points at sp+0x60, then tests both points against each plane (n . p + d <= 0 counts as inside). v0 = 0 when both
// points are outside one plane, else 1.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: float compares follow host IEEE rules (NaN, Inf, denormals), as PS2Recomp's c.cond.s does; the
// real EE FPU has no NaN/Inf/denormals, so odd inputs can compare differently (see RECOMP_QUIRKS.md).

PS2X_DECOMP(0x171770, InView_171770, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x90);
    const uint32_t planes = frame.at(0), points = frame.at(0x60);
    constexpr uint32_t kTemplate = 0x6955F0u;
    for (uint32_t k = 0; k < 0x60; k += 8)
        g.stu64(planes + k, g.ldu64(kTemplate + k));
    for (int r = 0; r < 4; ++r) // the last copied doublewords are still in t0-t3
        setReg64(ctx, 8 + r, g.ldu64(kTemplate + 0x40 + r * 8));
    setReg(ctx, 4, points);
    setReg(ctx, 6, 2);
    setReg(ctx, 7, obj + 0x90);
    call(rdram, ctx, runtime, 0x24EBE8u);
    // the game keeps the two points in f13 f12 f11 / f10 f9 f8, the plane in f4 f5 f3 f6 and 0 in f7
    float *f = ctx->f;
    f[13] = g.ldf(points);
    f[12] = g.ldf(points + 4);
    f[11] = g.ldf(points + 8);
    f[7] = 0.0f;
    f[10] = g.ldf(points + 0xC);
    f[9] = g.ldf(points + 0x10);
    f[8] = g.ldf(points + 0x14);
    for (uint32_t i = 0; i < 6; ++i)
    {
        const uint32_t plane = planes + i * 0x10;
        f[4] = g.ldf(plane);
        f[5] = g.ldf(plane + 4);
        f[3] = g.ldf(plane + 8);
        f[6] = g.ldf(plane + 0xC);
        f[0] = mul_s(f[13], f[4]);
        f[2] = mul_s(f[12], f[5]);
        f[1] = mul_s(f[11], f[3]);
        f[0] = add_s(add_s(add_s(f[0], f[2]), f[1]), f[6]);
        const bool firstInside = setCC(ctx, le_s(f[0], f[7]));
        f[0] = mul_s(f[10], f[4]);
        f[1] = mul_s(f[9], f[5]);
        f[2] = mul_s(f[8], f[3]);
        f[0] = add_s(add_s(add_s(f[0], f[1]), f[2]), f[6]);
        const bool secondInside = setCC(ctx, le_s(f[0], f[7]));
        if (!firstInside && !secondInside)
            return ret(ctx, 0u);
    }
    ret(ctx, 1u);
}
