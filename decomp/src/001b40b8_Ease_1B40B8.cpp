// 0x1B40B8 Ease_1B40B8(t, out, dt f12, length f13, from f14, to f15): *t += dt, held at length (then the result is
// 0, else 1); with u = *t / length and s = 3u^2 - 2u^3 (u^2 and u^3 by 0x26CFB0), *out = (1 - s) * from + s * to.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1B40B8, Ease_1B40B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t t = arg(ctx, 0), out = arg(ctx, 1);
    const float length = ctx->f[13], from = ctx->f[14], to = ctx->f[15];
    const float now = FPU_ADD_S(g.ldf(t), ctx->f[12]);
    ctx->f[0] = now;
    g.stf(t, now);
    uint32_t running = 1;
    if (FPU_C_OLT_S(length, now))
    {
        g.stf(t, length);
        running = 0;
    }
    ctx->f[0] = g.ldf(t);
    const float u = FPU_DIV_S(g.ldf(t), length);
    ctx->f[12] = u;
    ctx->f[13] = 2.0f;
    call(rdram, ctx, runtime, 0x26CFB0u, {});
    const float sq = ctx->f[0];
    ctx->f[12] = u;
    ctx->f[13] = 3.0f;
    call(rdram, ctx, runtime, 0x26CFB0u, {});
    const float cube = ctx->f[0];
    const float s = FPU_SUB_S(FPU_MUL_S(sq, 3.0f), FPU_ADD_S(cube, cube));
    ctx->f[0] = FPU_MUL_S(s, to);
    ctx->f[1] = FPU_ADD_S(FPU_MUL_S(FPU_SUB_S(1.0f, s), from), ctx->f[0]);
    g.stf(out, ctx->f[1]);
    ret(ctx, running);
}
