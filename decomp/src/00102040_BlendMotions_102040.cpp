// 0x102040 BlendMotions_102040(obj): with the float +0x1B4 above 0 and a motion +0x1A4 (not -1), func_2764E0
// (0x2764E0)(+0xEC->+0x20, +0x180->+0x28, +0x184->+0x28, f12 = +0x1B4 / +0x1B0); then func_250BC8 (0x250BC8)(+0xEC);
// with +0x2A4 set, the same for the second set (+0x1BC / +0x1B8, +0x1AC, +0xF0, +0x190, +0x194); returns the last
// func_250BC8.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x102040, BlendMotions_102040, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    auto divide = [&](float a, float b)
    {
        if (b == 0.0f)
            ctx->fcr31 |= 0x100000u; // the DZ flag, as PS2Recomp's div.s sets it
        return FPU_DIV_S(a, b);
    };
    ctx->f[0] = 0.0f;
    ctx->f[1] = g.ldf(obj + 0x1B4);
    if (setCC(ctx, FPU_C_OLT_S(ctx->f[0], ctx->f[1])) && g.ld32(obj + 0x1A4) != 0xFFFFFFFFu)
    {
        ctx->f[12] = divide(ctx->f[1], g.ldf(obj + 0x1B0));
        call(rdram, ctx, runtime, 0x2764E0u, {g.ld32(g.ld32(obj + 0xEC) + 0x20), g.ld32(g.ld32(obj + 0x180) + 0x28),
                                             g.ld32(g.ld32(obj + 0x184) + 0x28)});
    }
    uint32_t v0 = call(rdram, ctx, runtime, 0x250BC8u, {g.ld32(obj + 0xEC)});
    if (g.ld32(obj + 0x2A4) == 0)
    {
        ret(ctx, v0);
        return;
    }
    ctx->f[1] = g.ldf(obj + 0x1BC);
    ctx->f[0] = 0.0f;
    if (setCC(ctx, FPU_C_OLT_S(ctx->f[0], ctx->f[1])) && g.ld32(obj + 0x1AC) != 0xFFFFFFFFu)
    {
        ctx->f[12] = divide(ctx->f[1], g.ldf(obj + 0x1B8));
        call(rdram, ctx, runtime, 0x2764E0u,
             {g.ld32(g.ld32(obj + 0xF0) + 0x20), g.ld32(obj + 0x190), g.ld32(obj + 0x194)});
    }
    v0 = call(rdram, ctx, runtime, 0x250BC8u, {g.ld32(obj + 0xF0)});
    ret(ctx, v0);
}
