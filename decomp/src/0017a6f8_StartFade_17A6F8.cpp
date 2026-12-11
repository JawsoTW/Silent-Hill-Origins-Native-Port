// 0x17A6F8 StartFade_17A6F8(obj, src): unless a fade is already running (HasNonZero10_6B4120 (0x1EF8E0)(), only asked
// when obj->+0x24 is 0; then returns 0), starts the fade of the kind src->+0x14 on the fader at 0x6B4120 at the speed
// 1 / (float)src->+0x18 (f12): kind 0 func_1EFC50 (0x1EFC50)(fader, 1, 1, 1, 0), kind 1 the same with 0, kind 3 with
// 2, kinds 2 and 4 ResetState1C (0x1EFC08)(fader). Returns 1.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x17A6F8, StartFade_17A6F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), src = arg(ctx, 1);
    const Frame frame(ctx, 0x20);
    if (g.ld32(obj + 0x24) == 0)
    {
        call(rdram, ctx, runtime, 0x1EF8E0u);
        if (reg64(ctx, 2) != 0)
            return ret(ctx, 0u);
    }
    ctx->f[0] = cvtsw(static_cast<int32_t>(g.ld32(src + 0x18)));
    const uint32_t kind = g.ld32(src + 0x14);
    ctx->f[1] = 1.0f;
    ctx->f[12] = div_s(1.0f, ctx->f[0]);
    if (kind >= 5)
        return ret(ctx, 1u);
    const uint32_t fader = g.ld32(0x6B4120u);
    if (kind == 2 || kind == 4)
        call(rdram, ctx, runtime, 0x1EFC08u, {fader});
    else
        call(rdram, ctx, runtime, 0x1EFC50u, {fader, kind == 0 ? 1u : kind == 1 ? 0u : 2u, 1, 1, 0});
    ret(ctx, 1u);
}
