// 0x101008 UpdateMotion_101008(obj, f12 dt): when func_203480 (0x203480)(obj) allows it, the two motion steps
// are dt * +0x1C0 * +0x300 and dt * +0x1C4 * +0x300. With the main motion on (+0x1C8 == 1) it advances (func_275930
// (0x275930)(+0x198), func_101200 (0x101200)), and the two blends (+0x1B4 over +0x1B0 between the motions +0x180 /
// +0x184 of the model +0xEC; +0x1BC over +0x1B8 between +0x190 / +0x194 of +0xF0) run down with func_2764E0
// (0x2764E0),
// ending with func_102148 (0x102148) / func_1021E8 (0x1021E8); then func_250BC8 (0x250BC8)(+0xEC). The second motion
// (+0x2A4, +0x1CC) advances the same way (+0x19C, func_250BC8(+0xF0)); with either on, func_102B50 (0x102B50)(obj)
// and
// func_107F58 (0x107F58)(+0x214) when set. Returns what the code leaves in v0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x101008, UpdateMotion_101008, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float dt = ctx->f[12];
    auto divide = [&](float a, float b) {
        if (b == 0.0f)
            ctx->fcr31 |= 0x100000u; // the DZ flag, as PS2Recomp's div.s sets it
        return FPU_DIV_S(a, b);
    };
    if (call(rdram, ctx, runtime, 0x203480u, {obj}) == 0)
    {
        ret(ctx, 0);
        return;
    }
    ctx->f[2] = g.ldf(obj + 0x300);
    ctx->f[0] = FPU_MUL_S(g.ldf(obj + 0x1C0), ctx->f[2]);
    ctx->f[1] = FPU_MUL_S(g.ldf(obj + 0x1C4), ctx->f[2]);
    const float step = FPU_MUL_S(dt, ctx->f[0]);
    const float step2 = FPU_MUL_S(dt, ctx->f[1]);
    const float zero = 0.0f;
    if (g.ld32(obj + 0x1C8) == 1)
    {
        ctx->f[12] = step;
        g.st32(obj + 0x1D8, 0);
        call(rdram, ctx, runtime, 0x275930u, {g.ld32(obj + 0x198)});
        call(rdram, ctx, runtime, 0x101200u, {obj});
        ctx->f[0] = g.ldf(obj + 0x1B4);
        if (setCC(ctx, FPU_C_OLT_S(zero, ctx->f[0])) && g.ld32(obj + 0x1A4) != 0xFFFFFFFFu)
        {
            ctx->f[12] = divide(ctx->f[0], g.ldf(obj + 0x1B0));
            const uint32_t model = g.ld32(obj + 0xEC);
            call(rdram, ctx, runtime, 0x2764E0u,
                 {g.ld32(model + 0x20), g.ld32(g.ld32(obj + 0x180) + 0x28), g.ld32(g.ld32(obj + 0x184) + 0x28)});
            ctx->f[0] = FPU_SUB_S(g.ldf(obj + 0x1B4), step);
            g.stf(obj + 0x1B4, ctx->f[0]);
            if (setCC(ctx, FPU_C_OLE_S(ctx->f[0], zero)))
            {
                const uint32_t was = g.ld32(obj + 0x1A4);
                g.st32(obj + 0x1A4, 0xFFFFFFFFu);
                g.st32(obj + 0x1A0, was);
                call(rdram, ctx, runtime, 0x102148u, {obj});
            }
        }
        ctx->f[0] = g.ldf(obj + 0x1BC);
        if (setCC(ctx, FPU_C_OLT_S(zero, ctx->f[0])) && g.ld32(obj + 0x1AC) != 0xFFFFFFFFu)
        {
            ctx->f[12] = divide(ctx->f[0], g.ldf(obj + 0x1B8));
            const uint32_t model = g.ld32(obj + 0xF0);
            call(rdram, ctx, runtime, 0x2764E0u, {g.ld32(model + 0x20), g.ld32(obj + 0x190), g.ld32(obj + 0x194)});
            ctx->f[0] = FPU_SUB_S(g.ldf(obj + 0x1BC), step);
            g.stf(obj + 0x1BC, ctx->f[0]);
            if (setCC(ctx, FPU_C_OLE_S(ctx->f[0], zero)))
            {
                const uint32_t was = g.ld32(obj + 0x1AC);
                g.st32(obj + 0x1AC, 0xFFFFFFFFu);
                g.st32(obj + 0x1A8, was);
                call(rdram, ctx, runtime, 0x1021E8u, {obj});
            }
        }
        g.st32(obj + 0x2A8, 0);
        call(rdram, ctx, runtime, 0x250BC8u, {g.ld32(obj + 0xEC)});
    }
    if (g.ld32(obj + 0x2A4) != 0)
    {
        ctx->f[12] = step2;
        if (g.ld32(obj + 0x1CC) == 1)
        {
            g.st32(obj + 0x1DC, 0);
            call(rdram, ctx, runtime, 0x275930u, {g.ld32(obj + 0x19C)});
        }
        call(rdram, ctx, runtime, 0x250BC8u, {g.ld32(obj + 0xF0)});
    }
    setReg(ctx, 3, 1);
    if (g.ld32(obj + 0x1C8) != 1)
    {
        const uint32_t second = g.ld32(obj + 0x1CC);
        if (second != 1)
        {
            ret(ctx, second);
            return;
        }
    }
    uint32_t v0 = call(rdram, ctx, runtime, 0x102B50u, {obj});
    const uint32_t extra = g.ld32(obj + 0x214);
    if (extra != 0)
        v0 = call(rdram, ctx, runtime, 0x107F58u, {extra});
    else
        setReg(ctx, 4, 0);
    ret(ctx, v0);
}
