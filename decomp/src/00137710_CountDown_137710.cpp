// 0x137710 CountDown_137710(obj, f12): func_124420 (0x124420)(obj, f12); the float timer *0x338370 += f12, and
// when it passes 600 the handler 0x12C250 is set on +0xC4 (func_255168 (0x255168)(+0xC4, 0x12C250, 0)) and the timer
// goes back to 0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compare follows IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the
// EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x137710, CountDown_137710, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float step = farg(ctx, 0);
    uint32_t v0 = call(rdram, ctx, runtime, 0x124420u, {obj});
    ctx->f[0] = FPU_ADD_S(g.ldf(0x338370u), step);
    ctx->f[1] = 600.0f;
    g.stf(0x338370u, ctx->f[0]);
    if (setCC(ctx, FPU_C_OLT_S(ctx->f[1], ctx->f[0])))
    {
        v0 = call(rdram, ctx, runtime, 0x255168u, {g.ld32(obj + 0xC4), 0x12C250u, 0});
        g.st32(0x338370u, 0);
    }
    ret(ctx, v0);
}
