// 0x11DAD0 UpdateTweens_11DAD0(cam, f12 dt): func_11E0F0 (0x11E0F0)(cam, cam + 0xE0); then the three tweens
// +0x8C, +0xA4 and +0xBC (+4 from, +8 to, +0xC now, +0x10 length, +0x14 time) step by dt: a tween with no length or
// past
// its end lands on its target, otherwise now = from + (to - from) * time / length. When the last one (the field of
// view)
// moved, func_111B18 (0x111B18)(cam, now) sets it. Then func_11E618 (0x11E618)(cam).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x11DAD0, UpdateTweens_11DAD0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cam = arg(ctx, 0);
    const float dt = ctx->f[12];
    call(rdram, ctx, runtime, 0x11E0F0u, {cam, cam + 0xE0});
    // one tween step; false when it was already at its target
    auto step = [&](uint32_t t, float zero) {
        ctx->f[1] = g.ldf(t + 8);
        ctx->f[0] = g.ldf(t + 0xC);
        if (setCC(ctx, FPU_C_EQ_S(ctx->f[0], ctx->f[1])))
            return false;
        ctx->f[3] = g.ldf(t + 0x10);
        if (!setCC(ctx, FPU_C_OLT_S(zero, ctx->f[3])))
        {
            g.stf(t + 0xC, ctx->f[1]);
            return true;
        }
        ctx->f[0] = FPU_ADD_S(g.ldf(t + 0x14), dt);
        g.stf(t + 0x14, ctx->f[0]);
        if (setCC(ctx, FPU_C_OLT_S(ctx->f[3], ctx->f[0])))
        {
            g.stf(t + 0xC, ctx->f[1]);
            g.stf(t + 0x14, ctx->f[3]);
            return true;
        }
        ctx->f[3] = FPU_SUB_S(ctx->f[3], zero);
        ctx->f[2] = g.ldf(t + 4);
        ctx->f[0] = FPU_SUB_S(ctx->f[0], zero);
        ctx->f[1] = FPU_SUB_S(ctx->f[1], ctx->f[2]);
        ctx->f[0] = FPU_DIV_S(ctx->f[0], ctx->f[3]);
        ctx->f[1] = FPU_MUL_S(ctx->f[1], ctx->f[0]);
        ctx->f[2] = FPU_ADD_S(ctx->f[2], ctx->f[1]);
        g.stf(t + 0xC, ctx->f[2]);
        return true;
    };
    step(cam + 0x8C, 0.0f);
    step(cam + 0xA4, 0.0f);
    const uint32_t fov = cam + 0xBC;
    ctx->f[1] = g.ldf(fov + 8);
    ctx->f[0] = g.ldf(fov + 0xC);
    if (!setCC(ctx, FPU_C_EQ_S(ctx->f[0], ctx->f[1])))
    {
        ctx->f[12] = 0.0f; // the game uses f12 as its zero here
        step(fov, ctx->f[12]);
        ctx->f[12] = g.ldf(fov + 0xC);
        call(rdram, ctx, runtime, 0x111B18u, {cam});
    }
    call(rdram, ctx, runtime, 0x11E618u, {cam});
    retVoid(ctx);
}
