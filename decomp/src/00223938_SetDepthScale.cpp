// 0x223938 SetDepthScale(cam): from the near / far floats of the current record (0x730FC8 +0x18 / +0x1C; the range
// pulled in by 1/10000 of it at each end) and cam's +0x80 / +0x84 (used as they are when cam->+0x14 is 2, as
// 1/value otherwise): cam+0x8C = (far' - near') / (1/+0x84 - 1/+0x80) and cam+0x90 = (far' + near' - that *
// (1/+0x84 + 1/+0x80)) / 2. Returns cam; f0 = +0x90.
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x223938, SetDepthScale, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cam = arg(ctx, 0);
    float farZ = g.ldf(0x730FE4u), nearZ = g.ldf(0x730FE0u);
    float a, b;
    if (g.ld32(cam + 0x14) == 2)
    {
        a = g.ldf(cam + 0x84);
        b = g.ldf(cam + 0x80);
    }
    else
    {
        a = div_s(1.0f, g.ldf(cam + 0x84));
        b = div_s(1.0f, g.ldf(cam + 0x80));
    }
    const float pad = mul_s(sub_s(farZ, nearZ), fbits(0x38D1B717u));
    const float diff = sub_s(a, b), sum = add_s(a, b);
    nearZ = add_s(nearZ, pad);
    farZ = sub_s(farZ, pad);
    const float scale = div_s(sub_s(farZ, nearZ), diff);
    g.stf(cam + 0x8C, scale);
    const float offset = mul_s(sub_s(add_s(farZ, nearZ), mul_s(scale, sum)), 0.5f);
    g.stf(cam + 0x90, offset);
    ctx->f[0] = offset;
    ret(ctx, cam);
}
