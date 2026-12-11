// 0x147128 OnMessage_147128(obj, msg): for the message *0x6F8888 with a model +0x54: the first frame's position
// (if its +0x10->+4 hierarchy has one) is zeroed (func_3124F4 (0x3124F4) memset), the frame +0x10->+8 takes the
// position of
// +0x5C (+0x20, with y = 0), normalised (func_24EA20 (0x24EA20)), up = (0, 1, 0) and its side = up x position (as the
// game
// works it out), then func_24B650 (0x24B650)(frame) and func_2ABC18 (0x2ABC18)(model, 0).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x147128, OnMessage_147128, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t zero = frame.at(0);
    const uint32_t type = g.ld32(msg);
    if (type != g.ld32(0x6F8888u))
    {
        ret(ctx, 0x700000u);
        return;
    }
    if (g.ld32(obj + 0x54) == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x3124F4u, {zero, 0, 0xC});
    const uint32_t tree = g.ld32(g.ld32(g.ld32(obj + 0x54) + 0x10) + 4);
    if (tree != 0)
    {
        const uint32_t at = (g.ld32(tree + 4) << 5) + g.ld32(g.ld32(g.ld32(tree) + 0x10) + 8);
        for (uint32_t i = 0; i < 0xC; i += 4)
            g.st32(at + 0x10 + i, g.ld32(zero + i));
    }
    const uint32_t from = g.ld32(obj + 0x5C);
    const uint32_t m = g.ld32(g.ld32(g.ld32(obj + 0x54) + 0x10) + 8);
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(m + 0x20 + i, g.ld32(from + 0x20 + i));
    // a3: left by the 64-bit copy
    setReg64(ctx, 7, static_cast<uint64_t>(g.ld32(from + 0x20 + 4)) << 32 | g.ld32(from + 0x20));
    g.st32(m + 0x24, 0);
    call(rdram, ctx, runtime, 0x24EA20u, {m + 0x20, m + 0x20});
    ctx->f[1] = 1.0f;
    g.st32(m + 0x10, 0);
    g.stf(m + 0x14, ctx->f[1]);
    g.st32(m + 0x18, 0);
    ctx->f[5] = g.ldf(m + 0x28);
    ctx->f[1] = g.ldf(m + 0x10);
    ctx->f[3] = g.ldf(m + 0x20);
    ctx->f[0] = g.ldf(m + 0x24);
    ctx->f[4] = FPU_MUL_S(ctx->f[5], ctx->f[1]);
    ctx->f[2] = FPU_MUL_S(ctx->f[3], ctx->f[1]);
    ctx->f[0] = FPU_MUL_S(ctx->f[0], ctx->f[1]);
    ctx->f[2] = FPU_SUB_S(ctx->f[2], ctx->f[4]);
    ctx->f[3] = FPU_SUB_S(ctx->f[0], ctx->f[3]);
    ctx->f[5] = FPU_SUB_S(ctx->f[5], ctx->f[0]);
    g.stf(m + 4, ctx->f[2]);
    g.stf(m + 8, ctx->f[3]);
    g.stf(m + 0, ctx->f[5]);
    call(rdram, ctx, runtime, 0x24B650u, {m});
    (static_cast<void>(call(rdram, ctx, runtime, 0x2ABC18u, {g.ld32(obj + 0x54), 0})), retVoid(ctx));
}
