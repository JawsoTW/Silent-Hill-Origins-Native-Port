// 0x276498 StepTowards(obj, target in f12): d = target - obj->value (+4, a float); if d < 0, 0x275740(obj, -d),
// otherwise 0x275930(obj, d). Returns 1.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x276498, StepTowards, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const float value = g.ldf(arg(ctx, 0) + 4u);
    const float d = sub_s(ctx->f[12], value);
    ctx->f[0] = value;
    ctx->f[1] = 0.0f;
    if (lt_s(d, 0.0f))
    {
        ctx->f[12] = neg_s(d);
        call(rdram, ctx, runtime, 0x275740u);
    }
    else
    {
        ctx->f[12] = d;
        call(rdram, ctx, runtime, 0x275930u);
    }
    ret(ctx, 1);
}
