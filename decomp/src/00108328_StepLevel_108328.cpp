// 0x108328 StepLevel_108328(fader, f12 dt): the level +0x28 drops by the rate +0x2C * dt; below the mark +0x38
// the weight +0x20 is 1 - 0.5 * (level - +0x3C) / (+0x38 - +0x3C), above it 1 + 0.5 * (level - +0x38) / (+0x40 -
// +0x38),
// else 1; both models (+0x18, +0x1C) get it at +0x1C0, and the second gets func_102020 (0x102020)(.., func_102530
// (0x102530)(first)). At or past +0x40 their method +0x34/+0x1B0 runs and func_1B2A78 (0x1B2A78)(*0x339168, 1); at or
// below +0x3C their method +0x34/+0x1B8 and func_1B2A78(.., 0). Returns 1 then, else 0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x108328, StepLevel_108328, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fader = arg(ctx, 0);
    const float dt = ctx->f[12];
    auto divide = [&](float a, float b) {
        if (b == 0.0f)
            ctx->fcr31 |= 0x100000u; // the DZ flag, as PS2Recomp's div.s sets it
        return FPU_DIV_S(a, b);
    };
    ctx->f[0] = FPU_MUL_S(g.ldf(fader + 0x2C), dt);
    ctx->f[1] = g.ldf(fader + 0x28);
    ctx->f[4] = g.ldf(fader + 0x38);
    ctx->f[0] = FPU_SUB_S(ctx->f[1], ctx->f[0]);
    g.stf(fader + 0x28, ctx->f[0]);
    if (setCC(ctx, FPU_C_OLT_S(ctx->f[0], ctx->f[4])))
    {
        ctx->f[1] = g.ldf(fader + 0x3C);
        ctx->f[3] = 0.5f;
        ctx->f[0] = FPU_SUB_S(ctx->f[0], ctx->f[1]);
        ctx->f[2] = 1.0f;
        ctx->f[1] = FPU_SUB_S(ctx->f[4], ctx->f[1]);
        ctx->f[0] = divide(ctx->f[0], ctx->f[1]);
        ctx->f[0] = FPU_MUL_S(ctx->f[0], ctx->f[3]);
        ctx->f[2] = FPU_SUB_S(ctx->f[2], ctx->f[0]);
        g.stf(fader + 0x20, ctx->f[2]);
    }
    else
    {
        if (setCC(ctx, FPU_C_OLT_S(ctx->f[4], ctx->f[0])))
        {
            ctx->f[1] = g.ldf(fader + 0x40);
            ctx->f[0] = FPU_SUB_S(ctx->f[0], ctx->f[4]);
            ctx->f[3] = 0.5f;
            ctx->f[1] = FPU_SUB_S(ctx->f[1], ctx->f[4]);
            ctx->f[2] = 1.0f;
            ctx->f[0] = divide(ctx->f[0], ctx->f[1]);
            ctx->f[0] = FPU_MUL_S(ctx->f[0], ctx->f[3]);
            ctx->f[0] = FPU_ADD_S(ctx->f[0], ctx->f[2]);
        }
        else
            ctx->f[0] = 1.0f;
        g.stf(fader + 0x20, ctx->f[0]);
    }
    g.stf(g.ld32(fader + 0x18) + 0x1C0, g.ldf(fader + 0x20));
    g.stf(g.ld32(fader + 0x1C) + 0x1C0, g.ldf(fader + 0x20));
    call(rdram, ctx, runtime, 0x102530u, {g.ld32(fader + 0x18)});
    ctx->f[12] = ctx->f[0];
    call(rdram, ctx, runtime, 0x102020u, {g.ld32(fader + 0x1C)});
    ctx->f[1] = g.ldf(fader + 0x28);
    ctx->f[0] = g.ldf(fader + 0x40);
    uint32_t mode;
    if (setCC(ctx, FPU_C_OLE_S(ctx->f[0], ctx->f[1])))
        mode = 1;
    else
    {
        ctx->f[0] = g.ldf(fader + 0x3C);
        if (!setCC(ctx, FPU_C_OLE_S(ctx->f[1], ctx->f[0])))
        {
            ret(ctx, 0);
            return;
        }
        mode = 0;
    }
    const uint32_t slot = mode ? 0x1B0u : 0x1B8u;
    for (const uint32_t at : {0x18u, 0x1Cu})
    {
        const uint32_t model = g.ld32(fader + at);
        const uint32_t vtable = g.ld32(model + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + slot));
        const uint32_t method = g.ld32(vtable + slot + 4);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        call(rdram, ctx, runtime, method, {model + delta, model});
    }
    call(rdram, ctx, runtime, 0x1B2A78u, {g.ld32(0x339168u), mode});
    ret(ctx, 1);
}
