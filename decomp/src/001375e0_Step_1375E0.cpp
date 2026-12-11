// 0x1375E0 Step_1375E0(obj, f12): with +0x1B70 set the float +0x1B7C += f12 (returns +0x1B70); else +0xF64 = 0
// when +0x1980 is set, func_1268F8 (0x1268F8)(obj), and func_1269C0 (0x1269C0)(obj) when the float +0xBDC is 0 or
// less.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compare follows IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the
// EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1375E0, Step_1375E0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t on = g.ld32(obj + 0x1B70);
    if (on != 0)
    {
        ctx->f[0] = FPU_ADD_S(g.ldf(obj + 0x1B7C), ctx->f[12]);
        g.stf(obj + 0x1B7C, ctx->f[0]);
        ret(ctx, on);
        return;
    }
    if (g.ld32(obj + 0x1980) != 0)
        g.st32(obj + 0xF64, 0);
    uint32_t v0 = call(rdram, ctx, runtime, 0x1268F8u, {obj});
    ctx->f[1] = g.ldf(obj + 0xBDC);
    ctx->f[0] = 0.0f;
    if (setCC(ctx, FPU_C_OLE_S(ctx->f[1], ctx->f[0])))
        v0 = call(rdram, ctx, runtime, 0x1269C0u, {obj});
    ret(ctx, v0);
}
