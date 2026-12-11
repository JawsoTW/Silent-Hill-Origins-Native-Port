// 0x1C7B78 Update_1C7B78(obj, tick): runs 0x1C7C50(obj, tick; f12 = dt at tick+4); while the timer (+0x29C) runs,
// the time (+0x2A0) grows by dt and from 2.0 on 0x1AFB78(+0x44's, 1, 1) runs and the timer stops. v0 is what the
// game leaves (the timer word, or that call's result).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compare follows IEEE rules as PS2Recomp's c.le.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1C7B78, Update_1C7B78, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), tick = arg(ctx, 1);
    ctx->f[12] = g.ldf(tick + 0x4u);
    call(rdram, ctx, runtime, 0x1C7C50u, {});
    const uint32_t timer = g.ld32(obj + 0x29Cu);
    if (timer == 0)
    {
        ret(ctx, 0);
        return;
    }
    ctx->f[0] = g.ldf(tick + 0x4u);
    ctx->f[2] = 2.0f;
    ctx->f[1] = FPU_ADD_S(g.ldf(obj + 0x2A0u), ctx->f[0]);
    g.stf(obj + 0x2A0u, ctx->f[1]);
    if (!FPU_C_LE_S(ctx->f[2], ctx->f[1]))
    {
        ret(ctx, timer);
        return;
    }
    call(rdram, ctx, runtime, 0x1AFB78u, {g.ld32(obj + 0x44u), 1u, 1u});
    g.st32(obj + 0x29Cu, 0);
    retVoid(ctx);
}
