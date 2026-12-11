// 0x13F230 FitBounds_13F230(obj): the box func_1DE530 (0x1DE530)(+0xC4, &min, &max) gives the centre +0x384..+0x38C
// (half the sum), copied to +0x390 with y = the bottom (+0x394 = min y), +0x39C..+0x3A4 = 0, and to (+0x330)->+0x30;
// with a
// world *0x338BC4 and a shape +0x32C->+0x24 the collision is rebuilt: func_199448 (0x199448), func_199028 (0x199028),
// func_2ABC18 (0x2ABC18)(+0x328, 0), func_1995B0 (0x1995B0)(world, shape, +0x32C, -1, 1) and func_198C60
// (0x198C60)(world,
// +0x32C, obj + 0x44). Returns what the code leaves in v0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x13F230, FitBounds_13F230, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x60);
    const uint32_t lo = frame.at(0), hi = frame.at(0x10);
    const uint32_t world = g.ld32(0x338BC4u);
    call(rdram, ctx, runtime, 0x1DE530u, {g.ld32(obj + 0xC4), lo, hi});
    ctx->f[4] = g.ldf(lo);
    ctx->f[0] = g.ldf(hi);
    ctx->f[5] = g.ldf(lo + 4);
    ctx->f[3] = g.ldf(hi + 4);
    ctx->f[4] = FPU_ADD_S(ctx->f[4], ctx->f[0]);
    ctx->f[1] = g.ldf(lo + 8);
    ctx->f[2] = g.ldf(hi + 8);
    ctx->f[3] = FPU_ADD_S(ctx->f[5], ctx->f[3]);
    ctx->f[1] = FPU_ADD_S(ctx->f[1], ctx->f[2]);
    ctx->f[0] = 0.5f;
    ctx->f[1] = FPU_MUL_S(ctx->f[1], ctx->f[0]);
    ctx->f[4] = FPU_MUL_S(ctx->f[4], ctx->f[0]);
    ctx->f[3] = FPU_MUL_S(ctx->f[3], ctx->f[0]);
    g.stf(obj + 0x38C, ctx->f[1]);
    g.stf(obj + 0x384, ctx->f[4]);
    g.stf(obj + 0x388, ctx->f[3]);
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(obj + 0x390 + i, g.ld32(obj + 0x384 + i));
    const uint32_t node = g.ld32(obj + 0x330);
    g.stf(obj + 0x394, ctx->f[5]);
    g.st32(obj + 0x39C, 0);
    g.st32(obj + 0x3A0, 0);
    g.st32(obj + 0x3A4, 0);
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(node + 0x30 + i, g.ld32(obj + 0x384 + i));
    // a2: left by the 64-bit copy
    setReg64(ctx, 6, static_cast<uint64_t>(g.ld32(obj + 0x384 + 4)) << 32 | g.ld32(obj + 0x384));
    const uint32_t shape = g.ld32(g.ld32(obj + 0x32C) + 0x24);
    if (world == 0 || shape == 0)
    {
        ret(ctx, node);
        return;
    }
    call(rdram, ctx, runtime, 0x199448u, {world, g.ld32(obj + 0x32C)});
    call(rdram, ctx, runtime, 0x199028u, {world, g.ld32(obj + 0x32C)});
    call(rdram, ctx, runtime, 0x2ABC18u, {g.ld32(obj + 0x328), 0});
    call(rdram, ctx, runtime, 0x1995B0u, {world, shape, g.ld32(obj + 0x32C), 0xFFFFFFFFu, 1});
    (static_cast<void>(call(rdram, ctx, runtime, 0x198C60u, {world, g.ld32(obj + 0x32C), obj + 0x44})), retVoid(ctx));
}
