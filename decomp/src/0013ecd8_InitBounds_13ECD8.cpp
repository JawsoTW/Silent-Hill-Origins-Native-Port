// 0x13ECD8 InitBounds_13ECD8(obj): the box func_1DE530 (0x1DE530)(+0xC4, &min, &max) gives the centre +0x384,
// copied to +0x390 with its y set to (y + y) * 0.2, the axis +0x39C =
// +0x390 - +0x384 normalised (func_24EA20 (0x24EA20)), the half size +0x314 (y * 8), +0x310 -> it, and the identity
// matrix at +0x340 (+0x330 -> it, flags +0xC |= 0x20003) placed at the centre (func_24B650 (0x24B650)); +0x44 = 4.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x13ECD8, InitBounds_13ECD8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    const uint32_t lo = frame.at(0), hi = frame.at(0x10);
    const float half = 0.5f;
    call(rdram, ctx, runtime, 0x1DE530u, {g.ld32(obj + 0xC4), lo, hi});
    ctx->f[3] = FPU_ADD_S(g.ldf(lo + 0), g.ldf(hi + 0));
    ctx->f[2] = FPU_ADD_S(g.ldf(lo + 4), g.ldf(hi + 4));
    ctx->f[1] = FPU_ADD_S(g.ldf(lo + 8), g.ldf(hi + 8));
    ctx->f[3] = FPU_MUL_S(ctx->f[3], half);
    ctx->f[2] = FPU_MUL_S(ctx->f[2], half);
    ctx->f[1] = FPU_MUL_S(ctx->f[1], half);
    g.stf(obj + 0x384, ctx->f[3]);
    g.stf(obj + 0x388, ctx->f[2]);
    g.stf(obj + 0x38C, ctx->f[1]);
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(obj + 0x390 + i, g.ld32(obj + 0x384 + i));
    ctx->f[0] = asFloat(0x3E4CCCCDu); // 0.2
    ctx->f[3] = g.ldf(obj + 0x388);
    ctx->f[1] = FPU_ADD_S(g.ldf(obj + 0x394), ctx->f[3]);
    ctx->f[1] = FPU_MUL_S(ctx->f[1], ctx->f[0]);
    g.stf(obj + 0x394, ctx->f[1]);
    ctx->f[1] = FPU_SUB_S(ctx->f[1], ctx->f[3]);
    ctx->f[2] = FPU_SUB_S(g.ldf(obj + 0x390), g.ldf(obj + 0x384));
    g.stf(obj + 0x3A0, ctx->f[1]);
    ctx->f[3] = g.ldf(obj + 0x38C);
    ctx->f[0] = FPU_SUB_S(g.ldf(obj + 0x398), ctx->f[3]);
    g.stf(obj + 0x39C, ctx->f[2]);
    g.stf(obj + 0x3A4, ctx->f[0]);
    call(rdram, ctx, runtime, 0x24EA20u, {obj + 0x39C, obj + 0x39C});
    ctx->f[1] = FPU_SUB_S(g.ldf(hi + 4), g.ldf(lo + 4));
    ctx->f[2] = FPU_SUB_S(g.ldf(hi + 0), g.ldf(lo + 0));
    ctx->f[1] = FPU_MUL_S(ctx->f[1], half);
    ctx->f[3] = 8.0f;
    ctx->f[0] = FPU_SUB_S(g.ldf(hi + 8), g.ldf(lo + 8));
    g.st32(obj + 0x310, obj + 0x314);
    ctx->f[2] = FPU_MUL_S(ctx->f[2], half);
    g.st32(obj + 0x330, obj + 0x340);
    ctx->f[1] = FPU_MUL_S(ctx->f[1], ctx->f[3]);
    ctx->f[0] = FPU_MUL_S(ctx->f[0], half);
    g.stf(obj + 0x314, ctx->f[2]);
    g.stf(obj + 0x318, ctx->f[1]);
    g.stf(obj + 0x31C, ctx->f[0]);
    ctx->f[1] = 1.0f;
    ctx->f[0] = 0.0f;
    g.stf(obj + 0x340 + 0x14, ctx->f[1]);
    g.stf(obj + 0x340 + 0x28, ctx->f[1]);
    g.stf(obj + 0x340, ctx->f[1]);
    for (const uint32_t at : {0x4u, 0x10u, 0x8u, 0x18u, 0x24u, 0x20u, 0x30u, 0x38u, 0x34u})
        g.stf(g.ld32(obj + 0x330) + at, ctx->f[0]);
    const uint32_t m = g.ld32(obj + 0x330);
    g.st32(m + 0xC, g.ld32(m + 0xC) | 0x20003u);
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(m + 0x30 + i, g.ld32(obj + 0x384 + i));
    // a2: left by the 64-bit copy
    setReg64(ctx, 6, static_cast<uint64_t>(g.ld32(obj + 0x384 + 4)) << 32 | g.ld32(obj + 0x384));
    call(rdram, ctx, runtime, 0x24B650u, {g.ld32(obj + 0x330)});
    setReg(ctx, 3, 4);
    g.st32(obj + 0x44, 4);
    retVoid(ctx);
}
