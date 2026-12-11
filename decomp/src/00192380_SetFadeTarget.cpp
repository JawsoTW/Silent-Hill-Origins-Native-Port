// 0x192380 SetFadeTarget(t, x f12, y f13, len f14): nothing when Global338988_17F638 (0x17F638) returns 0
// (all 64 bits) and x is not 0; else t->+0 = x clamped to 0 .. 1, t->+0x10 = 0, t->+8 = y, and when 0 < len: t->+0xC
// = (t->+0 - t->+4) / len, else t->+0xC = 0 and t->+4 = t->+0; returns what Global338988_17F638 returned
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x192380, SetFadeTarget, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t t = arg(ctx, 0);
    const float x = farg(ctx, 0), y = farg(ctx, 1), len = farg(ctx, 2);
    call(rdram, ctx, runtime, 0x17F638u);
    if (reg64(ctx, 2) == 0 && !setCC(ctx, FPU_C_EQ_S(x, 0.0f)))
    {
        ctx->f[0] = 0.0f;
        retVoid(ctx);
        return;
    }
    if (setCC(ctx, FPU_C_LT_S(x, 0.0f)))
        g.stf(t, 0.0f);
    else if (setCC(ctx, FPU_C_LT_S(1.0f, x)))
        g.stf(t, 1.0f);
    else if (!setCC(ctx, FPU_C_LT_S(x, 0.0f)))
        g.stf(t, x);
    g.st32(t + 0x10, 0);
    g.stf(t + 8, y);
    const float zero = g.ldf(t + 0x10);
    const float target = g.ldf(t + 0);
    if (setCC(ctx, FPU_C_LT_S(zero, len)))
    {
        const float step = FPU_DIV_S(FPU_SUB_S(target, g.ldf(t + 4)), len);
        g.stf(t + 0xC, step);
        ctx->f[0] = step;
    }
    else
    {
        g.stf(t + 0xC, zero);
        g.stf(t + 4, target);
        ctx->f[0] = target;
    }
    retVoid(ctx);
}
