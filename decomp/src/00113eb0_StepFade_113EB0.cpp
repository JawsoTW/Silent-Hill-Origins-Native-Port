// 0x113EB0 StepFade_113EB0(obj, f12): while +0x2C is set the fade +0x24 runs toward 1 (stops when it is 1 or the
// track +0xD8[+0x30] is missing): func_113718 (0x113718)(obj, +0x30), +0x24 += +0x20 * f12, and at 1 or above +0x24 =
// +0x28 = 1, else +0x28 = func_164F28 (0x164F28)(f12 = +0x24, 0.25, 0.25)'s float. Returns what the code leaves in
// v0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x113EB0, StepFade_113EB0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float step = ctx->f[12];
    const uint32_t on = g.ld32(obj + 0x2C);
    if (on == 0)
    {
        ret(ctx, 0);
        return;
    }
    ctx->f[0] = g.ldf(obj + 0x24);
    const float one = 1.0f;
    if (setCC(ctx, FPU_C_EQ_S(ctx->f[0], one)))
    {
        g.st32(obj + 0x2C, 0);
        ret(ctx, on);
        return;
    }
    const uint32_t track = g.ld32(obj + 0x30);
    ctx->f[12] = step;
    if (g.ld32(obj + 0xD8 + 4 * track) == 0)
    {
        g.st32(obj + 0x2C, 0);
        ret(ctx, obj + 4 * track);
        return;
    }
    uint32_t v0 = call(rdram, ctx, runtime, 0x113718u, {obj, track});
    const uint32_t fade = obj + 0x20;
    ctx->f[0] = g.ldf(obj + 0x20);
    ctx->f[1] = g.ldf(fade + 4);
    ctx->f[0] = FPU_MUL_S(ctx->f[0], step);
    ctx->f[12] = FPU_ADD_S(ctx->f[1], ctx->f[0]);
    const bool done = setCC(ctx, FPU_C_OLE_S(one, ctx->f[12]));
    g.stf(fade + 4, ctx->f[12]);
    if (done)
    {
        g.stf(fade + 8, one);
        g.stf(fade + 4, one);
        ret(ctx, v0);
        return;
    }
    ctx->f[13] = 0.25f;
    ctx->f[14] = ctx->f[13];
    v0 = call(rdram, ctx, runtime, 0x164F28u);
    g.stf(fade + 8, ctx->f[0]);
    ret(ctx, v0);
}
