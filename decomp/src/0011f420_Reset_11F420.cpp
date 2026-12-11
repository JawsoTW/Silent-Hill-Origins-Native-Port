// 0x11F420 Reset_11F420(obj): func_12B1C8 (0x12B1C8)(obj), then when the float at +0xC1C is 0:
// func_11F658 (0x11F658)(obj, 1), with m = obj + 0x40 func_13BBC0 (0x13BBC0)(m, m->+0xC4, 0) and func_126EB8
// (0x126EB8)(m, 0), and func_1672B8 (0x1672B8)(obj->+0xEEC, 0) when that is set.
// PS2RECOMP-QUIRK: the compare with 0 follows IEEE rules as PS2Recomp's c.eq.s does (NaN never equal, denormals not
// 0); the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x11F420, Reset_11F420, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x12B1C8u, {obj});
    const float v = g.ldf(obj + 0xC1C);
    ctx->f[1] = v;
    ctx->f[0] = 0.0f;
    if (!FPU_C_EQ_S(v, 0.0f))
    {
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x11F658u, {obj, 1});
    const uint32_t m = obj + 0x40;
    call(rdram, ctx, runtime, 0x13BBC0u, {m, g.ld32(m + 0xC4), 0});
    call(rdram, ctx, runtime, 0x126EB8u, {m, 0});
    if (g.ld32(obj + 0xEEC) != 0)
        call(rdram, ctx, runtime, 0x1672B8u, {g.ld32(obj + 0xEEC), 0});
    retVoid(ctx);
}
