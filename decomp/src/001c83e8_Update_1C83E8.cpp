// 0x1C83E8 Update_1C83E8(obj, tick): runs 0x1C85C0(obj, tick; f12 = dt at tick+4); while the timer (+0x26C) runs,
// the time (+0x278) grows by dt and once the limit (float at 0x339904) is reached, 0x1AFB78(+0x44's, 1, 1) runs and
// the timer stops.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compare follows IEEE rules as PS2Recomp's c.le.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1C83E8, Update_1C83E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), tick = arg(ctx, 1);
    ctx->f[12] = g.ldf(tick + 0x4u);
    call(rdram, ctx, runtime, 0x1C85C0u, {});
    if (g.ld32(obj + 0x26Cu) == 0)
    {
        ret(ctx, 0x340000u);
        return;
    }
    ctx->f[1] = g.ldf(tick + 0x4u);
    ctx->f[0] = FPU_ADD_S(g.ldf(obj + 0x278u), ctx->f[1]);
    g.stf(obj + 0x278u, ctx->f[0]);
    ctx->f[1] = g.ldf(0x339904u);
    setReg(ctx, 5, 1);
    if (!FPU_C_LE_S(ctx->f[1], ctx->f[0]))
    {
        ret(ctx, 0x340000u);
        return;
    }
    call(rdram, ctx, runtime, 0x1AFB78u, {g.ld32(obj + 0x44u), 1u, 1u});
    g.st32(obj + 0x26Cu, 0);
    retVoid(ctx);
}
