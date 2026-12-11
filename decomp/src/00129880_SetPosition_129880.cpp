// 0x129880 SetPosition_129880(obj, pos): the old position (func_13C308 (0x13C308)(obj + 0x40, ..)) is kept; the
// current one (func_13C3C0 (0x13C3C0)) is copied to +0x2750 and +0x2770, the collision func_1ACB10
// (0x1ACB10)(+0x2730,
// +0x2740, pos) moves it, pos is stored at +0x2740, and +0x2A74 = 1 when pos differs from the old position (squared
// distance above 0). Returns that flag.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x129880, SetPosition_129880, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), pos = arg(ctx, 1);
    const Frame frame(ctx, 0x90);
    const uint32_t want = frame.at(0), old = frame.at(0x10), arg3 = frame.at(0x20);
    const uint32_t step = frame.at(0x30), diff = frame.at(0x40);
    const uint32_t body = obj + 0x40;
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(want + i, g.ld32(pos + i));
    call(rdram, ctx, runtime, 0x13C308u, {body, old});
    uint32_t at = call(rdram, ctx, runtime, 0x13C3C0u, {body});
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(obj + 0x2750 + i, g.ld32(at + i));
    at = call(rdram, ctx, runtime, 0x13C3C0u, {body});
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(obj + 0x2770 + i, g.ld32(at + i));
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(arg3 + i, g.ld32(pos + i));
    // a3 / t0: left by the 64-bit copy
    setReg64(ctx, 7, static_cast<uint64_t>(g.ld32(pos + 4)) << 32 | g.ld32(pos));
    setReg(ctx, 8, g.ld32(pos + 8));
    call(rdram, ctx, runtime, 0x1ACB10u, {obj + 0x2730, obj + 0x2740, pos});
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(obj + 0x2740 + i, g.ld32(pos + i));
    // a0 / a1: left by the 64-bit copy
    setReg64(ctx, 4, static_cast<uint64_t>(g.ld32(pos + 4)) << 32 | g.ld32(pos));
    setReg(ctx, 5, g.ld32(pos + 8));
    ctx->f[2] = g.ldf(want + 0);
    ctx->f[5] = g.ldf(pos + 8);
    ctx->f[3] = g.ldf(pos + 0);
    ctx->f[4] = g.ldf(pos + 4);
    ctx->f[1] = g.ldf(want + 4);
    ctx->f[2] = FPU_SUB_S(ctx->f[2], ctx->f[3]);
    ctx->f[0] = g.ldf(want + 8);
    ctx->f[1] = FPU_SUB_S(ctx->f[1], ctx->f[4]);
    ctx->f[0] = FPU_SUB_S(ctx->f[0], ctx->f[5]);
    g.stf(diff + 0, ctx->f[2]);
    g.stf(diff + 4, ctx->f[1]);
    g.stf(diff + 8, ctx->f[0]);
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(step + i, g.ld32(diff + i));
    // t0: left by the 64-bit copy
    setReg64(ctx, 8, static_cast<uint64_t>(g.ld32(diff + 4)) << 32 | g.ld32(diff));
    ctx->f[3] = 0.0f;
    ctx->f[0] = FPU_MUL_S(g.ldf(step + 0), g.ldf(step + 0));
    ctx->f[2] = FPU_MUL_S(g.ldf(step + 4), g.ldf(step + 4));
    ctx->f[1] = FPU_MUL_S(g.ldf(step + 8), g.ldf(step + 8));
    ctx->f[0] = FPU_ADD_S(ctx->f[0], ctx->f[2]);
    ctx->f[0] = FPU_ADD_S(ctx->f[0], ctx->f[1]);
    const uint32_t moved = setCC(ctx, FPU_C_OLT_S(ctx->f[3], ctx->f[0])) ? 1 : 0;
    g.st32(obj + 0x2A74, moved);
    ret(ctx, moved);
}
