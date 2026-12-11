// 0x114BF0 Blend_114BF0(obj, outA, outB): with both +0xE0 and +0xE4 set, the two pairs of floats their method
// +0x34/+0x50 gives (from +0xE4 first, then +0xE0) are mixed by the float *0x338318: *outA = a0 + (b0 - a0) * t,
// *outB = a1
// + (b1 - a1) * t; returns 0x340000 (the code leaves it in v0), else +0xE0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x114BF0, Blend_114BF0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), outA = arg(ctx, 1), outB = arg(ctx, 2);
    const Frame frame(ctx, 0x50);
    const uint32_t a = frame.at(0), b = frame.at(8);
    if (g.ld32(obj + 0xE0) == 0 || g.ld32(obj + 0xE4) == 0)
    {
        ret(ctx, g.ld32(obj + 0xE0));
        return;
    }
    {
        const uint32_t from = g.ld32(obj + 0xE4);
        const uint32_t vtable = g.ld32(from + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x50));
        const uint32_t method = g.ld32(vtable + 0x54);
        setReg(ctx, 3, vtable);
        setReg(ctx, 2, method);
        call(rdram, ctx, runtime, method, {from + delta, a, a + 4, from});
    }
    {
        const uint32_t to = g.ld32(obj + 0xE0);
        const uint32_t vtable = g.ld32(to + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x50));
        const uint32_t method = g.ld32(vtable + 0x54);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        call(rdram, ctx, runtime, method, {to + delta, b, b + 4, to});
    }
    ctx->f[4] = g.ldf(a);
    ctx->f[0] = g.ldf(b);
    ctx->f[2] = g.ldf(0x338318u);
    ctx->f[0] = FPU_SUB_S(ctx->f[0], ctx->f[4]);
    ctx->f[3] = g.ldf(a + 4);
    ctx->f[1] = g.ldf(b + 4);
    ctx->f[0] = FPU_MUL_S(ctx->f[0], ctx->f[2]);
    ctx->f[1] = FPU_SUB_S(ctx->f[1], ctx->f[3]);
    ctx->f[0] = FPU_ADD_S(ctx->f[0], ctx->f[4]);
    g.stf(outA, ctx->f[0]);
    ctx->f[2] = g.ldf(0x338318u);
    ctx->f[1] = FPU_MUL_S(ctx->f[1], ctx->f[2]);
    ctx->f[1] = FPU_ADD_S(ctx->f[1], ctx->f[3]);
    g.stf(outB, ctx->f[1]);
    ret(ctx, 0x340000u);
}
