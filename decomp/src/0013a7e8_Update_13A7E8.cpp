// 0x13A7E8 Update_13A7E8(obj): func_128FE8 (0x128FE8)(obj); the two bones +0x2D9C / +0x2D98 are found once
// (func_276380 (0x276380)(+0x12C->+4, +0x12C->+0x20->+0x20)); the message *0x6B45F8 (1) is sent (func_1FF460
// (0x1FF460));
// then +0x285C = the smaller of itself and max(0, rand() * 2^-31 * 0 + 0.5) (func_316030 (0x316030)), as the game
// does.
// Returns the address the code leaves in v0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x13A7E8, Update_13A7E8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    const uint32_t msg = frame.at(0), zero = frame.at(0x10), value = frame.at(0x14);
    call(rdram, ctx, runtime, 0x128FE8u, {obj});
    for (const uint32_t slot : {0x2D9Cu, 0x2D98u})
    {
        if (g.ld32(obj + slot) != 0)
            continue;
        const uint32_t model = g.ld32(obj + 0x12C);
        const uint32_t root = g.ld32(g.ld32(model + 0x20) + 0x20);
        g.st32(obj + slot, call(rdram, ctx, runtime, 0x276380u, {g.ld32(model + 4), root}));
    }
    const uint32_t to = g.ld32(0x6B45F8u);
    g.st32(msg + 4, 1);
    g.st32(msg, to);
    if (to != g.ld32(0x701A70u) && g.ld32(to) != 0)
        call(rdram, ctx, runtime, 0x1FF460u, {msg, to});
    const uint32_t r = call(rdram, ctx, runtime, 0x316030u);
    ctx->f[0] = FPU_CVT_S_W(static_cast<int32_t>(r));
    ctx->f[2] = asFloat(0x30000000u); // 2^-31
    ctx->f[1] = 0.0f;
    ctx->f[3] = 0.5f;
    ctx->f[0] = FPU_MUL_S(ctx->f[0], ctx->f[2]);
    g.stf(zero, ctx->f[1]);
    ctx->f[0] = FPU_MUL_S(ctx->f[0], ctx->f[1]);
    ctx->f[0] = FPU_ADD_S(ctx->f[0], ctx->f[3]);
    const bool above = setCC(ctx, FPU_C_OLT_S(ctx->f[1], ctx->f[0]));
    g.stf(value, ctx->f[0]);
    uint32_t pick = above ? value : zero;
    ctx->f[1] = g.ldf(pick);
    ctx->f[0] = g.ldf(obj + 0x285C);
    pick = obj + 0x285C;
    const bool less = setCC(ctx, FPU_C_OLT_S(ctx->f[0], ctx->f[1]));
    g.stf(value, ctx->f[1]);
    if (less)
        pick = value;
    ctx->f[0] = g.ldf(pick);
    g.stf(obj + 0x285C, ctx->f[0]);
    ret(ctx, pick);
}
