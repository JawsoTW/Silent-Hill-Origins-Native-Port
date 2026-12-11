// 0x11C8A0 Construct_11C8A0(obj, x): func_111890 (0x111890)(obj, x, 1); type words +0x3C = 0x68B2D0, +0x34 =
// 0x68B2F0; the handles +0xD0..+0xE8 are made (func_1FEF98 (0x1FEF98)); +0xF0 = 5, +0xF4 = 10, +0xF8 = +0xFC = +0x110
// = 0,
// +0x100 = 0.6 and +0x104..+0x10C = the vector 0x68B3B8 times -0.6; returns obj.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x11C8A0, Construct_11C8A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x111890u, {obj, x, 1});
    g.st32(obj + 0x3C, 0x68B2D0u);
    g.st32(obj + 0x34, 0x68B2F0u);
    for (const uint32_t h : {0xD0u, 0xD8u, 0xE0u, 0xE8u})
        call(rdram, ctx, runtime, 0x1FEF98u, {obj + h});
    ctx->f[0] = 5.0f;
    ctx->f[1] = 10.0f;
    ctx->f[3] = asFloat(0x3F19999Au); // 0.6
    g.stf(obj + 0xF0, ctx->f[0]);
    g.stf(obj + 0xF4, ctx->f[1]);
    g.st32(obj + 0xF8, 0);
    g.st32(obj + 0xFC, 0);
    g.stf(obj + 0x100, ctx->f[3]);
    g.st32(obj + 0x110, 0);
    ctx->f[3] = FPU_NEG_S(ctx->f[3]);
    const uint32_t v = 0x68B3B8u;
    ctx->f[0] = FPU_MUL_S(g.ldf(v), ctx->f[3]);
    ctx->f[1] = FPU_MUL_S(g.ldf(v + 8), ctx->f[3]);
    ctx->f[2] = FPU_MUL_S(g.ldf(v + 4), ctx->f[3]);
    g.stf(obj + 0x104, ctx->f[0]);
    g.stf(obj + 0x10C, ctx->f[1]);
    g.stf(obj + 0x108, ctx->f[2]);
    ret(ctx, obj);
}
