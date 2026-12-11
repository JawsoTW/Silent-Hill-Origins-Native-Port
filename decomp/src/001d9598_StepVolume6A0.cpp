// 0x1D9598 StepVolume6A0(target in f12, step in f13): the level v = (int at +0x6A0 of the object at 0x6F8A64) /
// 65535 moves toward target by step without passing it; it is stored back as (int)(v * 65535). Returns 1 once it is
// at target, else 0; f0 = v * 65535.
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1D9598, StepVolume6A0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const float target = ctx->f[12], step = ctx->f[13];
    const float scale = fbits(0x477FFF00u);
    float v = div_s(cvtsw(static_cast<int32_t>(g.ld32(g.ld32(0x6F8A64u) + 0x6A0u))), scale);
    if (lt_s(target, v))
    {
        v = sub_s(v, step);
        if (lt_s(v, target))
            v = target;
    }
    if (lt_s(v, target))
    {
        v = add_s(v, step);
        if (le_s(target, v))
            v = target;
    }
    const bool atTarget = eq_s(v, target);
    const float scaled = mul_s(v, scale);
    g.st32(g.ld32(0x6F8A64u) + 0x6A0u, static_cast<uint32_t>(cvtws(scaled)));
    ctx->f[0] = scaled;
    ret(ctx, atTarget ? 1u : 0u);
}
