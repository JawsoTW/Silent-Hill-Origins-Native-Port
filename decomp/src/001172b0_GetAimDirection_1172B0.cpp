// 0x1172B0 GetAimDirection_1172B0(obj, out): out = the unit direction from +0xEC to +0x1F4 (func_24EA20 (0x24EA20)),
// turned by the matrix +0x150 (func_24EC28 (0x24EC28)). When it is nearer to vertical than +0x264 (its dot with its
// flattened copy is below that; a flat copy at 90 degrees is nudged by 0.01 first), it is replaced by the flat copy
// lifted to the height sin(+0x260) (func_26C680 (0x26C680)), signed like out's y, and normalised. Then it is turned
// by
// the matrix +0x110.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1172B0, GetAimDirection_1172B0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t flat = frame.at(0);
    ctx->f[0] = FPU_SUB_S(g.ldf(obj + 0x1F4), g.ldf(obj + 0xEC));
    g.stf(out + 0, ctx->f[0]);
    ctx->f[0] = g.ldf(obj + 0xF0);
    ctx->f[1] = FPU_SUB_S(g.ldf(obj + 0x1F8), ctx->f[0]);
    g.stf(out + 4, ctx->f[1]);
    ctx->f[0] = FPU_SUB_S(g.ldf(obj + 0x1FC), g.ldf(obj + 0xF4));
    g.stf(out + 8, ctx->f[0]);
    call(rdram, ctx, runtime, 0x24EA20u, {out, out});
    call(rdram, ctx, runtime, 0x24EC28u, {out, out, obj + 0x150});
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(flat + i, g.ld32(out + i));
    g.st32(flat + 4, 0);
    call(rdram, ctx, runtime, 0x24EA20u, {flat, flat});
    auto dot = [&]() {
        ctx->f[2] = FPU_MUL_S(g.ldf(flat + 0), g.ldf(out + 0));
        ctx->f[3] = FPU_MUL_S(g.ldf(flat + 4), g.ldf(out + 4));
        ctx->f[1] = FPU_MUL_S(g.ldf(flat + 8), g.ldf(out + 8));
        ctx->f[2] = FPU_ADD_S(ctx->f[2], ctx->f[3]);
        ctx->f[1] = FPU_ADD_S(ctx->f[2], ctx->f[1]);
        ctx->f[4] = g.ldf(out + 4);
    };
    ctx->f[4] = g.ldf(out + 4);
    ctx->f[5] = g.ldf(flat + 0);
    ctx->f[1] = FPU_MUL_S(ctx->f[5], g.ldf(out + 0));
    ctx->f[2] = FPU_MUL_S(g.ldf(flat + 4), ctx->f[4]);
    ctx->f[3] = g.ldf(out + 8);
    ctx->f[0] = FPU_MUL_S(g.ldf(flat + 8), ctx->f[3]);
    ctx->f[4] = asFloat(0x3727C5ACu); // 1e-5
    ctx->f[1] = FPU_ADD_S(ctx->f[1], ctx->f[2]);
    ctx->f[1] = FPU_ADD_S(ctx->f[1], ctx->f[0]);
    if (setCC(ctx, FPU_C_OLT_S(ctx->f[1], ctx->f[4])))
    {
        ctx->f[0] = FPU_ADD_S(ctx->f[5], asFloat(0x3C23D70Au)); // + 0.01
        g.stf(flat + 0, ctx->f[0]);
        call(rdram, ctx, runtime, 0x24EA20u, {out, flat});
        dot();
    }
    ctx->f[0] = g.ldf(obj + 0x264);
    if (setCC(ctx, FPU_C_OLT_S(ctx->f[1], ctx->f[0])))
    {
        ctx->f[1] = g.ldf(out + 4);
        ctx->f[0] = 0.0f;
        const bool up = setCC(ctx, FPU_C_OLT_S(ctx->f[0], ctx->f[1]));
        ctx->f[12] = g.ldf(obj + 0x260);
        call(rdram, ctx, runtime, 0x26C680u);
        if (!up)
            ctx->f[0] = FPU_NEG_S(ctx->f[0]);
        g.stf(flat + 4, ctx->f[0]);
        call(rdram, ctx, runtime, 0x24EA20u, {out, flat});
    }
    call(rdram, ctx, runtime, 0x24EC28u, {out, out, obj + 0x110});
    retVoid(ctx);
}
