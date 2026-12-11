// 0x107380 ResetModel_107380(obj): +0x14 = 2, +0 = +4 = +0xC = +0x18 = 0, func_1ED5C0 (0x1ED5C0)(+0x30) when set;
// the start time t = the skin's first key time (+0x1C -> +0x20 -> +0 -> +0xC, 0 when missing) minus 0.01 goes to
// +0x28;
// with a model +0x20: the skin is posed at t (func_276498 (0x276498), func_250BC8 (0x250BC8)), the clump is bound
// (func_1DEDE0 (0x1DEDE0)(model->+4, func_1D8030 (0x1D8030)->+0xC->+4)), func_1DB920 (0x1DB920) unless +4,
// func_1DBA18 (0x1DBA18) unless +0, func_1ED958 (0x1ED958)(+0x30) when set (all at t); returns func_1DE5A0
// (0x1DE5A0)(+0x20).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x107380, ResetModel_107380, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x14, 2);
    g.st32(obj + 0x4, 0);
    g.st32(obj + 0x0, 0);
    g.st32(obj + 0xC, 0);
    g.st32(obj + 0x18, 0);
    if (g.ld32(obj + 0x30) != 0)
        call(rdram, ctx, runtime, 0x1ED5C0u, {g.ld32(obj + 0x30)});
    ctx->f[12] = 0.0f;
    const uint32_t skin = g.ld32(obj + 0x1C);
    if (skin != 0 && g.ld32(skin + 0x20) != 0 && g.ld32(g.ld32(skin + 0x20)) != 0)
        ctx->f[12] = g.ldf(g.ld32(g.ld32(skin + 0x20)) + 0xC);
    ctx->f[0] = asFloat(0x3C23D70Au); // 0.01
    const float t = FPU_SUB_S(ctx->f[12], ctx->f[0]);
    g.stf(obj + 0x28, t);
    if (g.ld32(obj + 0x20) != 0)
    {
        if (g.ld32(obj + 0x1C) != 0)
        {
            ctx->f[12] = t;
            call(rdram, ctx, runtime, 0x276498u, {g.ld32(g.ld32(obj + 0x1C) + 0x20)});
            call(rdram, ctx, runtime, 0x250BC8u, {g.ld32(obj + 0x1C)});
        }
        const uint32_t clump = call(rdram, ctx, runtime, 0x1D8030u);
        const uint32_t bind = g.ld32(g.ld32(clump + 0xC) + 4);
        call(rdram, ctx, runtime, 0x1DEDE0u, {g.ld32(g.ld32(obj + 0x20) + 4), bind});
        if (g.ld32(obj + 0x4) == 0)
        {
            ctx->f[12] = t;
            call(rdram, ctx, runtime, 0x1DB920u, {g.ld32(obj + 0x20)});
        }
        if (g.ld32(obj + 0x0) == 0)
        {
            ctx->f[12] = t;
            call(rdram, ctx, runtime, 0x1DBA18u, {g.ld32(obj + 0x20)});
        }
        if (g.ld32(obj + 0x30) != 0)
        {
            ctx->f[12] = t;
            call(rdram, ctx, runtime, 0x1ED958u, {g.ld32(obj + 0x30)});
        }
    }
    (static_cast<void>(call(rdram, ctx, runtime, 0x1DE5A0u, {g.ld32(obj + 0x20)})), retVoid(ctx));
}
