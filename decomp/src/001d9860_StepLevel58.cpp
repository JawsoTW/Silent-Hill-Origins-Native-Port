// 0x1D9860 StepLevel58(obj, target in f12, step in f13): the float at obj+0x58 moves toward target by step without
// passing it and is stored back; if obj+0x48 is set, 0x2D9D48(it, 5, 1, level) with the level in f12. Returns 1 once
// it is at target, else 0.
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1D9860, StepLevel58, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float target = ctx->f[12], step = ctx->f[13];
    float v = g.ldf(obj + 0x58u);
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
    setReg(ctx, 2, obj);
    const uint32_t voice = g.ld32(obj + 0x48u);
    g.stf(obj + 0x58u, v);
    if (voice != 0)
    {
        ctx->f[12] = v;
        call(rdram, ctx, runtime, 0x2D9D48u, {voice, 5u, 1u});
    }
    ret(ctx, eq_s(v, target) ? 1u : 0u);
}
