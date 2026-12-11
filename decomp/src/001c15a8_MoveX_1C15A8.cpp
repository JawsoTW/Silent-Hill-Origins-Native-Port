// 0x1C15A8 MoveX_1C15A8(obj, d f12): float obj+0 += d, 0x1C0598(obj); if obj+0x2C8 is set: +0x2E4 -= d,
// 0x1C1670(obj), then +0x2EC = +0x2E4.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1C15A8, MoveX_1C15A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t obj = arg(ctx, 0);
    const float d = ctx->f[12];
    const float x = FPU_ADD_S(g.ldf(obj), d);
    ctx->f[0] = x;
    g.stf(obj, x);
    call(rdram, ctx, runtime, 0x1C0598u);
    const uint32_t on = g.ld32(obj + 0x2C8u);
    setReg64(ctx, 4, obj64);
    if (on == 0)
        return ret(ctx, 0);
    const float y = FPU_SUB_S(g.ldf(obj + 0x2E4u), d);
    ctx->f[0] = y;
    g.stf(obj + 0x2E4u, y);
    call(rdram, ctx, runtime, 0x1C1670u);
    const float z = g.ldf(obj + 0x2E4u);
    ctx->f[0] = z;
    g.stf(obj + 0x2ECu, z);
    retVoid(ctx);
}
