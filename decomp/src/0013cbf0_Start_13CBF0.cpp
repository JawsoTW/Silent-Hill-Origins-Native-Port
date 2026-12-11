// 0x13CBF0 Start_13CBF0(obj): once (+0xE8 = 1 after): func_13C8B0 (0x13C8B0); with +0x178 set,
// func_24B9F0 (0x24B9F0)(obj + 0x100, +0xF4->+0x10->+8) and the squared sizes +0x154..+0x15C of either half of
// +0x160..+0x168
// (with +0x17C) or +0x148..+0x150; then the method +0x34/+0x68 (obj, +0xC) and func_1FF260 (0x1FF260)(obj + 0x38,
// 0x6F8880, 0, 0x8000); returns 1 (or +0xE8 when it was already set).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x13CBF0, Start_13CBF0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t started = g.ld32(obj + 0xE8);
    if (started != 0)
    {
        ret(ctx, started);
        return;
    }
    call(rdram, ctx, runtime, 0x13C8B0u);
    if (g.ld32(obj + 0x178) != 0)
    {
        call(rdram, ctx, runtime, 0x24B9F0u, {obj + 0x100, g.ld32(g.ld32(g.ld32(obj + 0xF4) + 0x10) + 8)});
        if (g.ld32(obj + 0x17C) != 0)
        {
            ctx->f[3] = 0.5f;
            ctx->f[0] = FPU_MUL_S(g.ldf(obj + 0x160), ctx->f[3]);
            ctx->f[1] = FPU_MUL_S(g.ldf(obj + 0x164), ctx->f[3]);
            ctx->f[2] = FPU_MUL_S(g.ldf(obj + 0x168), ctx->f[3]);
        }
        else
        {
            ctx->f[0] = g.ldf(obj + 0x148);
            ctx->f[1] = g.ldf(obj + 0x14C);
            ctx->f[2] = g.ldf(obj + 0x150);
        }
        ctx->f[0] = FPU_MUL_S(ctx->f[0], ctx->f[0]);
        ctx->f[1] = FPU_MUL_S(ctx->f[1], ctx->f[1]);
        ctx->f[2] = FPU_MUL_S(ctx->f[2], ctx->f[2]);
        g.stf(obj + 0x154, ctx->f[0]);
        g.stf(obj + 0x158, ctx->f[1]);
        g.stf(obj + 0x15C, ctx->f[2]);
    }
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x68));
    const uint32_t method = g.ld32(vtable + 0x6C);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {obj + delta, g.ld32(obj + 0xC)});
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8880u, 0, 0x8000});
    g.st32(obj + 0xE8, 1);
    ret(ctx, 1);
}
